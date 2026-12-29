# How the car moves on the page: the pose of every moving group at each steering angle and each wheel travel,
# worked out from the real pivots and link lengths. In the car's axes.
from math import cos
from math import degrees
from math import radians
from math import sin

from geometry import IDENTITY
from geometry import axes_with_y_from_to
from geometry import distance
from geometry import from_to
from geometry import pose
from geometry import posed
from geometry import root
from geometry import spun_about_z
from geometry import then
from geometry import turn_about_x
from geometry import turn_about_z
from geometry import turn_between
from spec import BAR_Y
from spec import BAR_Z
from spec import HUB_X
from spec import HUB_Y
from spec import HUB_Z
from spec import POST_X
from spec import POST_Y
from spec import REAR_AXLE_Y
from spec import RIGHT
from spec import RIGHT_AND_LEFT
from spec import SERVO_ARM_LEAN
from spec import SERVO_ARM_LENGTH
from spec import SERVO_LINK_AT_ARM
from spec import SERVO_LINK_AT_POST
from spec import SERVO_SHAFT_Y
from spec import SERVO_SHAFT_Z
from spec import TO_RIGHT
from spec import UP
from spec import drive_shaft_ends
from spec import hub_ball
from spec import post_ball
from suspension import SHOCK_PIECES
from suspension import check_shocks_cover
from suspension import front_corner
from suspension import rear_corner

# the posts' angle in degrees, counterclockwise from above. The hubs' arms point back, so the wheels then turn
# clockwise: to the right
STEERING_ANGLES = list(range(-20, 21, 2))
# Wheel travel in mm, up is positive. The arms then span about -25 to 0 degrees. Below -15 the shocks' stand-in would be
# longer than drawn; above +20 the wheel links tilt past 20 degrees on their balls and their eyes meet the cone spacers
TRAVEL = list(range(-15, 21, 5))
AT_REST = TRAVEL.index(0)

# how far to each side of the first guess an angle is looked for, in radians
HUB_TURN_SEARCH = .35
HUB_TURN_SEARCH_WITH_TRAVEL = .6
SERVO_ARM_SEARCH = 1.0
LINK_KEEPS_ITS_LENGTH = 1e-6
NO_TURN = 1e-9

WHEEL_LINK_LENGTH = {side: distance(post_ball(side), hub_ball(side)) for side, _ in RIGHT_AND_LEFT}
SERVO_LINK_LENGTH = distance(SERVO_LINK_AT_POST, SERVO_LINK_AT_ARM)
SERVO_ARM_TIP_X = SERVO_LINK_AT_ARM[0]
SERVO_SHAFT = [SERVO_ARM_TIP_X, SERVO_SHAFT_Y, SERVO_SHAFT_Z]
RIGHT_POST = [POST_X, POST_Y, 0]
BAR_ON_RIGHT_POST = [POST_X, BAR_Y, BAR_Z]


def _post(side):
    return [side * POST_X, POST_Y, 0]


def _hub_line(side):
    """A point on the upright line a front hub turns about."""
    return [side * HUB_X, HUB_Y, HUB_Z]


def _servo_arm_tip(lean_forward):
    return [SERVO_ARM_TIP_X, SERVO_SHAFT_Y + SERVO_ARM_LENGTH * sin(lean_forward),
            SERVO_SHAFT_Z + SERVO_ARM_LENGTH * cos(lean_forward)]


def _link_pose(rest_start, rest_end, start, end, near_z):
    """A link that lay from rest_start to rest_end, lying from start to end."""
    turn = turn_between(axes_with_y_from_to(rest_start, rest_end, near_z), axes_with_y_from_to(start, end, near_z))
    return pose(turn, rest_start, start)


def _drive_shaft_pose(inner, outer_at_rest, outer):
    """A drive shaft swings about its joint at the differential to follow the wheel's axle."""
    turn = turn_between(axes_with_y_from_to(inner, outer_at_rest, UP), axes_with_y_from_to(inner, outer, UP))
    return pose(turn, inner, inner)


# ---- steering alone, the wheels at rest

def _hub_turn_at_rest(side, post_angle):
    """The angle a front hub turns to when its post turns: the wheel link keeps its length."""
    link_at_post = spun_about_z(post_ball(side), _post(side), post_angle)
    return root(
        lambda angle: (distance(link_at_post, spun_about_z(hub_ball(side), _hub_line(side), angle))
                       - WHEEL_LINK_LENGTH[side]),
        -post_angle - HUB_TURN_SEARCH, -post_angle + HUB_TURN_SEARCH)


def _servo_side(post_angle):
    """The poses of the servo's arm and of the servo link, and the arm's lean, for one angle of the posts."""
    link_at_post = spun_about_z(list(SERVO_LINK_AT_POST), RIGHT_POST, post_angle)
    rest_lean = -SERVO_ARM_LEAN
    lean = root(
        lambda angle: distance(link_at_post, _servo_arm_tip(angle)) - SERVO_LINK_LENGTH,
        rest_lean - SERVO_ARM_SEARCH, rest_lean + SERVO_ARM_SEARCH)
    arm = pose(turn_about_x(rest_lean - lean), SERVO_SHAFT, SERVO_SHAFT)
    link = _link_pose(SERVO_LINK_AT_POST, SERVO_LINK_AT_ARM, link_at_post, _servo_arm_tip(lean), TO_RIGHT)
    return arm, link, lean - rest_lean


def _steering_alone():
    """Returns the poses of the groups that only steer, a list for each over the steering angles,
    and for each angle (posts, servo arm, [right wheel, left wheel]) in degrees."""
    poses = {group: [] for group in ('postR', 'postL', 'bar', 'linkS', 'horn')}
    turns = []
    for post_degrees in STEERING_ANGLES:
        post_angle = radians(post_degrees)
        wheel_degrees = []
        for side, letter in RIGHT_AND_LEFT:
            poses['post' + letter].append(pose(turn_about_z(post_angle), _post(side), _post(side)))
            wheel_degrees.append(degrees(_hub_turn_at_rest(side, post_angle)))
        bar_end = spun_about_z(BAR_ON_RIGHT_POST, RIGHT_POST, post_angle)
        poses['bar'].append([IDENTITY, from_to(BAR_ON_RIGHT_POST, bar_end)])
        arm, link, arm_turn = _servo_side(post_angle)
        poses['horn'].append(arm)
        poses['linkS'].append(link)
        turns.append((post_degrees, round(degrees(arm_turn), 1), [round(turn, 1) for turn in wheel_degrees]))
    return poses, turns


# ---- steering with the wheels travelled

def _front_wheel(side, hub_travelled, travel):
    """A front wheel's hub, wheel link and drive shaft over the steering angles, with its suspension travelled.

    The wheel link keeps its length, so the hub turns on its pins until the link fits again.
    Also returns the angle the link turns the wheel to with the steering straight.
    """
    hub_line = _hub_line(side)
    shaft_inner, shaft_outer = drive_shaft_ends(side, HUB_Y)

    def link_at_hub(hub_angle):
        return posed(hub_travelled, spun_about_z(hub_ball(side), hub_line, hub_angle))

    rows = dict(hub=[], link=[], bone=[])
    turn_when_straight = None
    for post_degrees in STEERING_ANGLES:
        post_angle = radians(post_degrees)
        link_at_post = spun_about_z(post_ball(side), _post(side), post_angle)
        hub_angle = root(
            lambda angle: distance(link_at_post, link_at_hub(angle)) - WHEEL_LINK_LENGTH[side],
            -post_angle - HUB_TURN_SEARCH_WITH_TRAVEL, -post_angle + HUB_TURN_SEARCH_WITH_TRAVEL)
        assert (abs(distance(link_at_post, link_at_hub(hub_angle)) - WHEEL_LINK_LENGTH[side])
                < LINK_KEEPS_ITS_LENGTH), (travel, post_degrees)
        rows['hub'].append(then(hub_travelled, pose(turn_about_z(hub_angle), hub_line, hub_line)))
        rows['link'].append(_link_pose(post_ball(side), hub_ball(side), link_at_post, link_at_hub(hub_angle), UP))
        shaft_at_wheel = posed(hub_travelled, spun_about_z(shaft_outer, hub_line, hub_angle))
        rows['bone'].append(_drive_shaft_pose(shaft_inner, shaft_outer, shaft_at_wheel))
        if post_degrees == 0:
            turn_when_straight = hub_angle
    return rows, turn_when_straight


def _rear_drive_shaft(side, hub_travelled):
    shaft_inner, shaft_outer = drive_shaft_ends(side, REAR_AXLE_Y)
    return _drive_shaft_pose(shaft_inner, shaft_outer, posed(hub_travelled, shaft_outer))


def _empty_table(steering_alone):
    """Every group's name, in the order the page has them. A group that only steers has one row for every travel."""
    table = {group: [poses] for group, poses in steering_alone.items()}
    for group in ('hub', 'link', 'bone'):
        for _, letter in RIGHT_AND_LEFT:
            table[group + letter] = []
    for end, more in (('f', ()), ('r', ('hub', 'bone'))):
        for _, letter in RIGHT_AND_LEFT:
            for group in ('up', 'low') + SHOCK_PIECES + more:
                table[end + group + letter] = []
    return table


def _moves():
    """Returns the table of poses, group -> travel -> steering angle (one entry where the steering does not matter),
    the shocks' lengths over the travel, and the lines the build prints."""
    steering_alone, turns = _steering_alone()
    table = _empty_table(steering_alone)
    shock_lengths = dict(f=[], r=[])
    report = []
    for travel in TRAVEL:
        for side, letter in RIGHT_AND_LEFT:
            front, front_shock, front_arm_degrees = front_corner(side).at_travel(travel)
            rear, rear_shock, _ = rear_corner(side).at_travel(travel)
            for group in ('up', 'low') + SHOCK_PIECES:
                table['f' + group + letter].append([front[group]])
                table['r' + group + letter].append([rear[group]])
            table['rhub' + letter].append([rear['hub']])
            table['rbone' + letter].append([_rear_drive_shaft(side, rear['hub'])])
            rows, turn_when_straight = _front_wheel(side, front['hub'], travel)
            for group, row in rows.items():
                table[group + letter].append(row)
            if side == RIGHT:
                shock_lengths['f'].append(front_shock)
                shock_lengths['r'].append(rear_shock)
                report.append(
                    'travel %+3d: arms %.1f and %.1f deg, shocks %.1f front %.1f rear, '
                    'the link turns the wheel %.2f deg'
                    % (travel, *front_arm_degrees, front_shock, rear_shock, degrees(turn_when_straight)))
    return table, shock_lengths, turns, report


def _check_rest(table):
    """With the wheels at rest and the steering straight, no group is turned."""
    for rows in table.values():
        for row in rows[AT_REST:AT_REST + 1]:
            rotation = row[len(row) // 2][0]
            assert all(abs(rotation[i][j] - IDENTITY[i][j]) < NO_TURN for i in range(3) for j in range(3)), \
                'nothing moves at rest'


def _shock_strokes(lengths):
    """How much longer each shock is than at rest, over the travel."""
    return [round(length - lengths[AT_REST], 2) for length in lengths]


MOVES, _SHOCK_LENGTHS, _STEERING_TURNS, _TRAVEL_REPORT = _moves()
check_shocks_cover(_SHOCK_LENGTHS['f'] + _SHOCK_LENGTHS['r'])
_check_rest(MOVES)
# lo, hi: the travel's ends in mm. f, r: how much the front and the rear shocks lengthen at each travel
SUSPENSION = dict(lo=TRAVEL[0], hi=TRAVEL[-1],
                  f=_shock_strokes(_SHOCK_LENGTHS['f']), r=_shock_strokes(_SHOCK_LENGTHS['r']))


def moves_for_page():
    """The table with every rotation flattened to nine numbers, rounded as the page keeps them."""
    return {group: [[[[round(number, 5) for matrix_row in a_pose[0] for number in matrix_row],
                      [round(number, 3) for number in a_pose[1]]]
                     for a_pose in row]
                    for row in rows]
            for group, rows in MOVES.items()}


def print_report():
    print('posts, servo arm, wheels:', _STEERING_TURNS[0], _STEERING_TURNS[5], _STEERING_TURNS[10], _STEERING_TURNS[-1])
    for line in _TRAVEL_REPORT:
        print(line)
