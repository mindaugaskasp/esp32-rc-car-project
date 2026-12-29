# The suspension: the front arms as drawn, the shocks, and where a wheel's arms, hub and shock stand at each travel,
# worked out from the arms' hinges and lengths and the shocks' screw holes. In the car's axes.
from math import asin
from math import atan2
from math import cos
from math import degrees
from math import radians
from math import sin

from drawing import ARM_BALL
from drawing import CAR_ARM
from drawing import SHAFT_STEEL
from drawing import part
from geometry import along
from geometry import columns
from geometry import cross
from geometry import distance
from geometry import from_to
from geometry import pose
from geometry import posed
from geometry import root
from geometry import tilt_x_toward_z
from geometry import times
from geometry import transposed
from geometry import turn_between
from geometry import unit
from rear import FRONT_TO_REAR_Y
from rear import REAR_LOWER_ARM_LENGTH
from rear import REAR_UPPER_ARM_LENGTH
from rear import SHOCK_TOP
from shock import EYE_TO_EYE_FREE_MM
from shock import LOWER_EYE_TO_SEAT_MM
from shock import SPRING_FREE_MM
from shock import UPPER_EYE_TO_SEAT_MM
from spec import ARM_HINGE_X
from spec import FRONT_LOWER_ARM_LENGTH
from spec import FRONT_UPPER_ARM_LENGTH
from spec import HUB_X
from spec import HUB_Y
from spec import HUB_Z
from spec import LOWER_ARM_BALL_Z
from spec import LOWER_ARM_HINGE_Z
from spec import REAR_AXLE_Y
from spec import RIGHT_AND_LEFT
from spec import UPPER_ARM_BALL_Z
from spec import UPPER_ARM_HINGE_Z

SHOCK_BODY = '#c92a2a'
SHOCK_SPRING = '#2b2d31'

# the drawn spring's coils touch at 14.3 mm (shock.py), and the shortest shock keeps this much more
SPRING_SOLID_MM = 14.3
SPRING_SPARE_MM = 2
FREE_LENGTH_SLACK_MM = .01

FRONT_LOWER_ARM_OFFSET_Y = 2.5
SHOCK_FOOT_FROM_AXLE_Y = 21.5
FRONT_SHOCK_FOOT_ON_ARM = 45.5      # from the lower arm's hinge to the shock's lower screw
REAR_SHOCK_FOOT_ON_ARM = 45.
UPPER_ARM_SEARCH = .3               # radians each way from the first guess
LOWER_ARM_SEARCH = .7
ON_THE_SPOT = 1e-6

SHOCK_PIECES = ('rod', 'body', 'spring')
# the groups that follow the suspension, by mesh. Each name gets its side's letter
FRONT_ARM_GROUPS = {'arm_up': 'fup', 'arm_low': 'flow', 'arm_ball': 'hub'}
REAR_GROUPS = {'rx_arm_up': 'rup', 'rx_arm_low': 'rlow', 'rx_arm_low_left': 'rlow', 'rx_hub': 'rhub'}


# ---- the front arms, at rest

def _front_arm(mesh, side, hinge_z, ball_z, length):
    # through degrees and back: the page's last digit of the lower arms' turn depends on it
    angle = radians(degrees(asin((ball_z - hinge_z) / length)))
    offset_y = FRONT_LOWER_ARM_OFFSET_Y * side if mesh == 'arm_low' else 0
    turn = [[side * cos(angle), 0, -side * sin(angle)], [0, side, 0], [sin(angle), 0, cos(angle)]]
    return [
        part(mesh, CAR_ARM, (side * ARM_HINGE_X, HUB_Y - offset_y, hinge_z), turn=turn),
        part('arm_ball', ARM_BALL, (side * HUB_X, HUB_Y, ball_z)),
    ]


def _front_arms(side):
    return (_front_arm('arm_up', side, UPPER_ARM_HINGE_Z, UPPER_ARM_BALL_Z, FRONT_UPPER_ARM_LENGTH)
            + _front_arm('arm_low', side, LOWER_ARM_HINGE_Z, LOWER_ARM_BALL_Z, FRONT_LOWER_ARM_LENGTH))


# each side: upper arm, its ball, lower arm, its ball. The right side first
FRONT_ARMS = _front_arms(1) + _front_arms(-1)
FRONT_UPPER_ARMS = [arm for arm in FRONT_ARMS if arm['m'] == 'arm_up']


def following_suspension(parts, group_of_mesh):
    """The parts with the group each follows when the wheels travel. sg: the steering does not move it."""
    return [dict(a_part, mv=group_of_mesh[a_part['m']] + _side_letter(a_part), sg=1)
            if a_part['m'] in group_of_mesh else a_part
            for a_part in parts]


def _side_letter(a_part):
    return 'R' if a_part['t'][0] > 0 else 'L'


# ---- one wheel's suspension

def _rise(start, end):
    """The angle of the line from start to end above the level, seen from behind."""
    return atan2(end[2] - start[2], end[0] - start[0])


class Corner:
    """Two arms hinged on the car, a hub on pins between their outer ends, and a shock up from the lower arm."""

    def __init__(self, side, axle_y, upper_length, lower_length, shock_foot_on_arm, shock_foot_y, shock_top_y):
        self.side = side
        self.axle_y = axle_y
        self.upper_length = upper_length
        self.lower_length = lower_length
        self.shock_foot_on_arm = shock_foot_on_arm
        self.shock_foot_y = shock_foot_y
        self.upper_hinge = [side * ARM_HINGE_X, axle_y, UPPER_ARM_HINGE_Z]
        self.lower_hinge = [side * ARM_HINGE_X, axle_y, LOWER_ARM_HINGE_Z]
        self.upper_rest = asin((UPPER_ARM_BALL_Z - UPPER_ARM_HINGE_Z) / upper_length)
        self.lower_rest = asin((LOWER_ARM_BALL_Z - LOWER_ARM_HINGE_Z) / lower_length)
        self.pin_spacing = distance(self._upper_end(self.upper_rest), self._lower_end(self.lower_rest))
        self.axle = [side * HUB_X, axle_y, HUB_Z]
        self.shock_top = [side * SHOCK_TOP[0], shock_top_y, SHOCK_TOP[2]]

    def _upper_end(self, angle):
        return [self.side * (ARM_HINGE_X + self.upper_length * cos(angle)), self.axle_y,
                UPPER_ARM_HINGE_Z + self.upper_length * sin(angle)]

    def _lower_end(self, angle):
        return [self.side * (ARM_HINGE_X + self.lower_length * cos(angle)), self.axle_y,
                LOWER_ARM_HINGE_Z + self.lower_length * sin(angle)]

    def _shock_foot(self, lower_angle):
        return [self.side * (ARM_HINGE_X + self.shock_foot_on_arm * cos(lower_angle)), self.shock_foot_y,
                LOWER_ARM_HINGE_Z + self.shock_foot_on_arm * sin(lower_angle)]

    def _upper_angle(self, lower_angle):
        """The upper arm's angle at which the hub's two pins keep their spacing."""
        guess = self.upper_rest + lower_angle - self.lower_rest
        return root(
            lambda angle: distance(self._upper_end(angle), self._lower_end(lower_angle)) - self.pin_spacing,
            guess - UPPER_ARM_SEARCH, guess + UPPER_ARM_SEARCH)

    def _hub_pose(self, lower_angle):
        upper_angle = self._upper_angle(lower_angle)
        tilt = (_rise(self._lower_end(lower_angle), self._upper_end(upper_angle))
                - _rise(self._lower_end(self.lower_rest), self._upper_end(self.upper_rest)))
        return pose(tilt_x_toward_z(tilt), self._lower_end(self.lower_rest), self._lower_end(lower_angle))

    def _lower_angle_at(self, travel):
        return root(
            lambda angle: posed(self._hub_pose(angle), self.axle)[2] - HUB_Z - travel,
            self.lower_rest - LOWER_ARM_SEARCH, self.lower_rest + LOWER_ARM_SEARCH)

    def _shock_axes(self, lower_angle):
        """The shock's own z runs from its lower screw to its upper one. Returns its axes and that direction."""
        axis = unit(from_to(self._shock_foot(lower_angle), self.shock_top))
        x_axis = unit(cross([0, 1, 0], axis))
        return columns(x_axis, cross(axis, x_axis), axis), axis

    def _shock_length(self, lower_angle):
        return distance(self.shock_top, self._shock_foot(lower_angle))

    def _spring_stretch(self, lower_angle):
        """The spring's length between its seats, as a share of its free length."""
        return (self._shock_length(lower_angle) - LOWER_EYE_TO_SEAT_MM - UPPER_EYE_TO_SEAT_MM) / SPRING_FREE_MM

    def _spring_seat(self, lower_angle):
        return along(self._shock_foot(lower_angle), self._shock_axes(lower_angle)[1], LOWER_EYE_TO_SEAT_MM)

    def _shock_poses(self, lower_angle):
        rest_axes = self._shock_axes(self.lower_rest)[0]
        axes = self._shock_axes(lower_angle)[0]
        turn = turn_between(rest_axes, axes)
        stretch = self._spring_stretch(lower_angle)
        rest_stretch = self._spring_stretch(self.lower_rest)
        squeezed_axes = [[axes[row][0], axes[row][1], axes[row][2] * stretch / rest_stretch] for row in range(3)]
        return dict(
            rod=pose(turn, self._shock_foot(self.lower_rest), self._shock_foot(lower_angle)),
            body=pose(turn, self.shock_top, self.shock_top),
            spring=pose(times(squeezed_axes, transposed(rest_axes)),
                        self._spring_seat(self.lower_rest), self._spring_seat(lower_angle)),
        )

    def at_travel(self, travel):
        """Every group's pose with the wheel this far up from rest, the shock's length, both arms' angles in degrees."""
        lower_angle = self._lower_angle_at(travel)
        upper_angle = self._upper_angle(lower_angle)
        hub = self._hub_pose(lower_angle)
        pins_apart = distance(self._upper_end(upper_angle), self._lower_end(lower_angle))
        assert (abs(pins_apart - self.pin_spacing) < ON_THE_SPOT
                and abs(posed(hub, self.axle)[2] - HUB_Z - travel) < ON_THE_SPOT)
        upper_turn = (_rise(self.upper_hinge, self._upper_end(upper_angle))
                      - _rise(self.upper_hinge, self._upper_end(self.upper_rest)))
        lower_turn = (_rise(self.lower_hinge, self._lower_end(lower_angle))
                      - _rise(self.lower_hinge, self._lower_end(self.lower_rest)))
        poses = dict(
            hub=hub,
            up=pose(tilt_x_toward_z(upper_turn), self.upper_hinge, self.upper_hinge),
            low=pose(tilt_x_toward_z(lower_turn), self.lower_hinge, self.lower_hinge),
            **self._shock_poses(lower_angle))
        return poses, self._shock_length(lower_angle), (degrees(lower_angle), degrees(upper_angle))

    def shock_at_rest(self):
        """The shock's rod, body and spring. The spring's mesh has its free length, so it is drawn squeezed."""
        axes = self._shock_axes(self.lower_rest)[0]
        stretch = self._spring_stretch(self.lower_rest)
        squeezed_axes = [[axes[row][0], axes[row][1], axes[row][2] * stretch] for row in range(3)]
        return [
            part('sh_rod', SHAFT_STEEL, self._shock_foot(self.lower_rest), turn=axes),
            part('sh_body', SHOCK_BODY, self.shock_top, turn=axes),
            part('sh_spring', SHOCK_SPRING, self._spring_seat(self.lower_rest), turn=squeezed_axes),
        ]


def front_corner(side):
    return Corner(side, HUB_Y, FRONT_UPPER_ARM_LENGTH, FRONT_LOWER_ARM_LENGTH, FRONT_SHOCK_FOOT_ON_ARM,
                  HUB_Y + SHOCK_FOOT_FROM_AXLE_Y, SHOCK_TOP[1])


def rear_corner(side):
    return Corner(side, REAR_AXLE_Y, REAR_UPPER_ARM_LENGTH, REAR_LOWER_ARM_LENGTH, REAR_SHOCK_FOOT_ON_ARM,
                  REAR_AXLE_Y - SHOCK_FOOT_FROM_AXLE_Y, FRONT_TO_REAR_Y - SHOCK_TOP[1])


def check_shocks_cover(lengths):
    """Over the whole travel a shock never gets longer than its free length, and its spring keeps clear of solid."""
    shortest_spring = min(lengths) - LOWER_EYE_TO_SEAT_MM - UPPER_EYE_TO_SEAT_MM
    assert (max(lengths) <= EYE_TO_EYE_FREE_MM + FREE_LENGTH_SLACK_MM
            and shortest_spring > SPRING_SOLID_MM + SPRING_SPARE_MM), 'the drawn shock must cover the travel'


def _shocks():
    shocks = []
    for end, corner in (('f', front_corner), ('r', rear_corner)):
        for side, letter in RIGHT_AND_LEFT:
            shocks += [dict(piece, mv=end + name + letter, sg=1)
                       for piece, name in zip(corner(side).shock_at_rest(), SHOCK_PIECES)]
    return shocks


SHOCKS = _shocks()
