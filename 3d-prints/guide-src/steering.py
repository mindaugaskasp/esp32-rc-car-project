# The steering as printed: leaning screws right through the balls, one-piece links with balls printed in place.
# Its pieces placed on the car, and the group each piece follows when the car steers. In the car's axes.
from math import cos
from math import sin
from math import sqrt

from chassis import as_context
from drawing import ALUMINUM
from drawing import AXLE
from drawing import BALL
from drawing import PRINTED
from drawing import SERVO
from drawing import SERVO_ARM
from drawing import SPACER
from drawing import TALL_SPACER
from drawing import WHEEL
from drawing import part
from geometry import HALF_TURN_ABOUT_Z
from geometry import along
from geometry import axes_with_y_from_to
from geometry import axes_with_z_along
from geometry import distance
from geometry import negated
from geometry import turn_between
from geometry import turned
from spec import BAR_Y
from spec import BAR_Z
from spec import DOWN
from spec import HUB_X
from spec import HUB_Y
from spec import HUB_Z
from spec import LEFT
from spec import POST_OUTER_ARM_END
from spec import POST_X
from spec import POST_Y
from spec import POST_Z
from spec import RIGHT
from spec import SERVO_ARM_LEAN
from spec import SERVO_ARM_X
from spec import SERVO_LINK_AT_ARM
from spec import SERVO_LINK_AT_POST
from spec import SERVO_SHAFT_Y
from spec import SERVO_SHAFT_Z
from spec import TO_LEFT
from spec import TO_RIGHT
from spec import UP
from spec import hub_ball
from spec import hub_screw_axis
from spec import post_ball
from spec import post_screw_axis

# ---- the links, in their own axes: y from ball to ball, lying as they print
LINK_BALLS_APART = 58.3
FLAT_EYE_HEIGHT = 2.5           # a ball in a flat eye, above the link's underside
UPRIGHT_EYE_HEIGHT = 8          # the ball in the servo link's upright eye
SERVO_LINK_RUN = sqrt(LINK_BALLS_APART ** 2 - (UPRIGHT_EYE_HEIGHT - FLAT_EYE_HEIGHT) ** 2)
WHEEL_LINK_BALL_Y = LINK_BALLS_APART / 2
WHEEL_LINK_BALLS = ([0, -WHEEL_LINK_BALL_Y, FLAT_EYE_HEIGHT], [0, WHEEL_LINK_BALL_Y, FLAT_EYE_HEIGHT])
SERVO_LINK_BALLS = ([0, -SERVO_LINK_RUN / 2, FLAT_EYE_HEIGHT], [0, SERVO_LINK_RUN / 2, UPRIGHT_EYE_HEIGHT])
LINK_FITS_WITHIN = .35          # a placed link's ends may be this far from its balls' own spacing

SPACER_FROM_BALL = 4.5          # a spacer's seat, from the middle of the ball it holds
Z_ALONG_X = [[0, 0, 1], [1, 0, 0], [0, 1, 0]]       # bearings are drawn along +z, so they turn to point along +x
Z_ALONG_MINUS_X = [[0, 0, -1], [-1, 0, 0], [0, 1, 0]]
SMALL_BEARING_X = 2.5           # the bearings' places along the axle, from the hub's turning line
BIG_BEARING_X = -1.5
SERVO_LINK_SPACER_Z = 35


# ---- placing

def _spacer(place, narrow_side_toward):
    return part('sx_spacers', SPACER, place, turn=axes_with_z_along(narrow_side_toward))


def _tall_spacer(place, narrow_side_toward):
    """The tall spacer goes on the side of a printed ball that lay on the bed."""
    return part('st_spacer_tall', TALL_SPACER, place, turn=axes_with_z_along(narrow_side_toward))


def _link(mesh, own_balls, own_near, start, end, near):
    """A one-piece link whose own ball middles go to start and end, its own direction own_near lying near `near`."""
    own_start, own_end = own_balls
    assert abs(distance(start, end) - distance(own_start, own_end)) < LINK_FITS_WITHIN, (mesh, start, end)
    turn = turn_between(axes_with_y_from_to(own_start, own_end, own_near), axes_with_y_from_to(start, end, near))
    return [part(mesh, PRINTED, along(start, turned(turn, own_start), -1), turn=turn)]


def _printed_ball(link, place):
    """A ball printed inside its link's eye: it sits as its link does."""
    return [part('st_ball_in', BALL, place, turn=link[0]['r'])]


def _loose_ball(place, hole_along):
    """A loose ball: two halves, wide sides together."""
    return [part('st_half_ball', BALL, place, turn=axes_with_z_along(hole_along)),
            part('st_half_ball', BALL, place, turn=axes_with_z_along(negated(hole_along)))]


def _wheel_link(side):
    lean_of_both_screws = along(post_screw_axis(side), hub_screw_axis(side))
    return _link('st_wheel_link', WHEEL_LINK_BALLS, [0, 0, 1], post_ball(side), hub_ball(side), lean_of_both_screws)


def _spacer_above(ball, screw_axis):
    """A wheel link's ball sits on its leaning screw between a spacer above and a tall spacer below."""
    return _spacer(along(ball, screw_axis, SPACER_FROM_BALL), negated(screw_axis))


def _spacer_below(ball, screw_axis):
    return _tall_spacer(along(ball, screw_axis, -SPACER_FROM_BALL), screw_axis)


def _hub(side):
    """A front hub with its two bearings and the wheel's axle."""
    on_line = (side * HUB_X, HUB_Y, HUB_Z)
    bearing_turn = Z_ALONG_X if side > 0 else Z_ALONG_MINUS_X
    return [
        part('st_hub_right' if side > 0 else 'st_hub_left', PRINTED, on_line),
        part('sx_small', ALUMINUM, (side * (HUB_X + SMALL_BEARING_X), HUB_Y, HUB_Z), turn=bearing_turn),
        part('sx_big', ALUMINUM, (side * (HUB_X + BIG_BEARING_X), HUB_Y, HUB_Z), turn=bearing_turn),
        part('sx_axle', AXLE, on_line, turn=None if side > 0 else HALF_TURN_ABOUT_Z),
    ]


SIDES = (RIGHT, LEFT)

COVER_PLATE_Z = 35.1        # it lies on the tops of the steering base's pins
STEERING_BASE = part('steering_base', PRINTED, (0, POST_Y, 0))
COVER_PLATE = part('steering_cover', PRINTED, (0, POST_Y, COVER_PLATE_Z))
SERVO_BODY = part('sx_servo', SERVO)
SERVO_ARM_UPRIGHT = [[0, 0, 1],
                     [cos(SERVO_ARM_LEAN), -sin(SERVO_ARM_LEAN), 0],
                     [sin(SERVO_ARM_LEAN), cos(SERVO_ARM_LEAN), 0]]
SERVOS_ARM = part('sx_servo_arm', SERVO_ARM, (SERVO_ARM_X, SERVO_SHAFT_Y, SERVO_SHAFT_Z), turn=SERVO_ARM_UPRIGHT)
# what the posts turn on and what turns them, in gray where a picture is about other pieces
BASE_AND_COVER = as_context([STEERING_BASE, COVER_PLATE])
BASE_AND_SERVO = BASE_AND_COVER + [SERVO_BODY, SERVOS_ARM]

# the printed posts and bar
RIGHT_POST = part('st_post_right', PRINTED, (POST_X, POST_Y, POST_Z))
LEFT_POST = part('st_post_left', PRINTED, (-POST_X, POST_Y, POST_Z))
BAR = part('st_bar', PRINTED, (0, BAR_Y, BAR_Z))
POSTS_AND_BAR = [RIGHT_POST, LEFT_POST, BAR]

# by side: each wheel link with the balls printed in its eyes, and the spacers on its two screws
WHEEL_LINK = {side: _wheel_link(side) for side in SIDES}
BALL_AT_POST = {side: _printed_ball(WHEEL_LINK[side], post_ball(side)) for side in SIDES}
BALL_AT_HUB = {side: _printed_ball(WHEEL_LINK[side], hub_ball(side)) for side in SIDES}
SPACER_ABOVE_POST_BALL = {side: _spacer_above(post_ball(side), post_screw_axis(side)) for side in SIDES}
SPACER_BELOW_POST_BALL = {side: _spacer_below(post_ball(side), post_screw_axis(side)) for side in SIDES}
SPACER_ABOVE_HUB_BALL = {side: _spacer_above(hub_ball(side), hub_screw_axis(side)) for side in SIDES}
SPACER_BELOW_HUB_BALL = {side: _spacer_below(hub_ball(side), hub_screw_axis(side)) for side in SIDES}
POST_SPACERS = {side: [SPACER_ABOVE_POST_BALL[side], SPACER_BELOW_POST_BALL[side]] for side in SIDES}
HUB_SPACERS = {side: [SPACER_BELOW_HUB_BALL[side], SPACER_ABOVE_HUB_BALL[side]] for side in SIDES}
HUB = {side: _hub(side) for side in SIDES}
WHEELS = [part('sx_wheel', WHEEL, (HUB_X, HUB_Y, HUB_Z), faint=1),
          part('sx_wheel', WHEEL, (-HUB_X, HUB_Y, HUB_Z), turn=HALF_TURN_ABOUT_Z, faint=1)]

# the servo link: a printed ball in its flat eye at the post, a loose ball in its upright eye at the servo's arm
SERVO_LINK = _link('st_servo_link', SERVO_LINK_BALLS, DOWN, list(SERVO_LINK_AT_POST), list(SERVO_LINK_AT_ARM), UP)
SERVO_LINK_BALL_AT_POST = _printed_ball(SERVO_LINK, list(SERVO_LINK_AT_POST))
SERVO_LINK_BALL_AT_ARM = _loose_ball(list(SERVO_LINK_AT_ARM), TO_RIGHT)
SPACER_ON_POSTS_OUTER_ARM = _spacer((*POST_OUTER_ARM_END, SERVO_LINK_SPACER_Z), UP)
SPACER_AT_SERVOS_ARM = _spacer((SERVO_ARM_X, *SERVO_LINK_AT_ARM[1:]), TO_LEFT)
SERVO_LINK_SPACERS = [SPACER_ON_POSTS_OUTER_ARM, SPACER_AT_SERVOS_ARM]

BOTH_HUBS = HUB[RIGHT] + HUB[LEFT]
BOTH_WHEEL_LINKS = WHEEL_LINK[RIGHT] + WHEEL_LINK[LEFT]
ALL_POST_SPACERS = POST_SPACERS[RIGHT] + POST_SPACERS[LEFT]
ALL_HUB_SPACERS = HUB_SPACERS[RIGHT] + HUB_SPACERS[LEFT]
BALLS_AT_POSTS = BALL_AT_POST[RIGHT] + BALL_AT_POST[LEFT]
BALLS_AT_HUBS = BALL_AT_HUB[RIGHT] + BALL_AT_HUB[LEFT]
ALL_BALLS = BALLS_AT_POSTS + BALLS_AT_HUBS + SERVO_LINK_BALL_AT_POST + SERVO_LINK_BALL_AT_ARM


# ---- the group each placed piece follows when the car steers, found by where the piece sits

FOLLOWS = [
    ('postR', [RIGHT_POST]),
    ('postL', [LEFT_POST]),
    ('bar', [BAR]),
    ('linkR', WHEEL_LINK[RIGHT]),
    ('linkL', WHEEL_LINK[LEFT]),
    ('linkS', SERVO_LINK),
    ('hubR', HUB[RIGHT] + WHEELS[:1] + HUB_SPACERS[RIGHT] + BALL_AT_HUB[RIGHT]),
    ('hubL', HUB[LEFT] + WHEELS[1:] + HUB_SPACERS[LEFT] + BALL_AT_HUB[LEFT]),
    ('postR', POST_SPACERS[RIGHT] + [SPACER_ON_POSTS_OUTER_ARM] + BALL_AT_POST[RIGHT] + SERVO_LINK_BALL_AT_POST),
    ('postL', POST_SPACERS[LEFT] + BALL_AT_POST[LEFT]),
    ('horn', SERVO_LINK_BALL_AT_ARM + [SERVOS_ARM, SPACER_AT_SERVOS_ARM]),
]


def _where(a_part):
    return a_part['m'], tuple(round(coordinate, 1) for coordinate in a_part['t'])


GROUP_AT = {_where(a_part): group for group, parts in FOLLOWS for a_part in parts}


def following_steering(parts):
    """The parts, each with the group it follows (mv) where it follows one."""
    return [dict(a_part, mv=GROUP_AT[_where(a_part)]) if _where(a_part) in GROUP_AT else a_part for a_part in parts]


POST_BEARINGS = [part('post_bearing', ALUMINUM, (side * POST_X, POST_Y, POST_Z)) for side in (RIGHT, LEFT)]

# what each chapter adds to the car, as the finished car draws it
HUBS_ON_CAR = following_steering(BOTH_HUBS)
STEERING_ON_CAR = following_steering(
    [SERVO_BODY] + POSTS_AND_BAR + BOTH_WHEEL_LINKS + ALL_POST_SPACERS + ALL_HUB_SPACERS
    + BALLS_AT_POSTS + BALLS_AT_HUBS) + POST_BEARINGS
SERVO_LINK_ON_CAR = following_steering(
    [SERVOS_ARM] + SERVO_LINK + SERVO_LINK_SPACERS + SERVO_LINK_BALL_AT_POST + SERVO_LINK_BALL_AT_ARM)


def print_report():
    link_turn = SERVO_LINK[0]['r']
    wheel_link_turn = WHEEL_LINK[RIGHT][0]['r']
    print('servo link: its upright eye points along', [round(link_turn[row][0], 2) for row in range(3)],
          ' wheel link top', [round(wheel_link_turn[row][2], 2) for row in range(3)])
