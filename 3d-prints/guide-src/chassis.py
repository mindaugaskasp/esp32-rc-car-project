# The car's printed structure in its place, in the car's axes: bottom plate, motor clamps, gearbox housings, shock mounts,
# suspension arms and rear hubs. One gearbox housing fits both ends: the rear one is the front one turned half round.
from collections import namedtuple
from math import asin
from math import atan2
from math import cos
from math import radians
from math import sin
from math import sqrt

from drawing import ARM_BALL
from drawing import CONTEXT
from drawing import PRINTED
from drawing import part
from geometry import HALF_TURN_ABOUT_Z
from geometry import add
from geometry import negated
from geometry import times
from geometry import turn_about_z
from geometry import turned
from spec import ARM_HINGE_X
from spec import FRONT_LOWER_ARM_LENGTH
from spec import FRONT_UPPER_ARM_LENGTH
from spec import GEARBOX_ON_CAR
from spec import HUB_Z
from spec import LEFT
from spec import LOWER_ARM_BALL_Z
from spec import LOWER_ARM_HINGE_Z
from spec import MOTOR_SHAFT_X
from spec import RIGHT
from spec import UPPER_ARM_BALL_Z
from spec import UPPER_ARM_HINGE_Z

FRONT, REAR = 'front', 'rear'
UPPER, LOWER = 'upper', 'lower'
SIDES = (RIGHT, LEFT)

# a part at y on the front end has its twin at FRONT_TO_REAR_Y - y on the rear end
FRONT_TO_REAR_Y = 26
ARMS_Y = {FRONT: GEARBOX_ON_CAR[1], REAR: FRONT_TO_REAR_Y - GEARBOX_ON_CAR[1]}


def at_end(end, place):
    """A place given for the front end, at either end of the car."""
    x, y, z = place
    return place if end == FRONT else (-x, FRONT_TO_REAR_Y - y, z)


def on_end(end, mesh, front_place, color=PRINTED):
    return part(mesh, color, at_end(end, front_place), turn=None if end == FRONT else HALF_TURN_ABOUT_Z)


def as_context(parts):
    """The same pieces in gray, for the pictures of another chapter."""
    return [dict(a_part, c=CONTEXT) for a_part in parts]


# ---- the bottom plate and the motor's clamps under it
BOTTOM_PLATE = [part('floor_front', PRINTED), part('floor_rear', PRINTED)]
CLAMP_BAR_MIDDLE_FROM_SHAFT = -4.6      # midway between the mount's inner and outer screws
CLAMP_BARS_TOP_Z = -3.5                 # the ceiling of the pockets the bars lie in
CLAMP_BAR_MM = 2.6
CLAMP_BAR_RECESS_MM = 1.4               # for the washer under the motor
OUTER_FACE_DOWN = [[1, 0, 0], [0, -1, 0], [0, 0, -1]]
CLAMP_BARS = [part(mesh, PRINTED, (MOTOR_SHAFT_X + CLAMP_BAR_MIDDLE_FROM_SHAFT, y, CLAMP_BARS_TOP_Z), turn=OUTER_FACE_DOWN)
              for mesh, y in (('clamp_bar_front', -43.5), ('clamp_bar_rear', -78.5))]
MOTOR_STOP_ON_CAR = (-1.75, -60.5, 0)
MOTOR_STOP_TURN = [[.139, .99, 0], [-.99, .139, 0], [0, 0, 1]]      # until it touches the motor mount as drawn
MOTOR_STOP = part('motor_stop', PRINTED, MOTOR_STOP_ON_CAR, turn=MOTOR_STOP_TURN)


def faint_bottom_plate(steps, seen_from=(0, 0, 0)):
    """The bottom plate as a pale piece of a chapter whose own axes sit at seen_from."""
    return [dict(half, t=list(negated(seen_from)), g=1, steps=steps) for half in BOTTOM_PLATE]


# ---- the gearbox housings
GEARBOX_BOTTOM = {end: on_end(end, 'gearbox_bottom', GEARBOX_ON_CAR) for end in (FRONT, REAR)}
GEARBOX_TOP = {FRONT: on_end(FRONT, 'gearbox_top', GEARBOX_ON_CAR),
               REAR: on_end(REAR, 'gearbox_top_rear', GEARBOX_ON_CAR)}
GEARBOX = {end: [GEARBOX_BOTTOM[end], GEARBOX_TOP[end]] for end in (FRONT, REAR)}

# side by side in front of the car, end faces forward, while their inserts go in
GEARBOX_BOTTOMS_ON_THE_BENCH = ((-34, 230, 40), (34, 230, 40))

# ---- the shock mounts: in one piece, or a mount on its riser
GEARBOX_TOP_Z = 50
RISER_MM = 10
SHOCK_MOUNT_SCREWS_Y = 173.25
RISER_AT = (0, SHOCK_MOUNT_SCREWS_Y, GEARBOX_TOP_Z)
SHOCK_MOUNT_AT = (0, SHOCK_MOUNT_SCREWS_Y, GEARBOX_TOP_Z + RISER_MM)
SHOCK_MOUNT = {end: on_end(end, 'shock_mount_one', SHOCK_MOUNT_AT) for end in (FRONT, REAR)}
SHOCK_TOP = (30, 182.85, 80)            # the right front shock's upper screw, in the middle of the shock's eye

# ---- the suspension arms. An arm's own zero is on its hinge, x runs out along it, y to the car's front, z up.
# ball: the middle of its outer joint in those axes, the front arms' ball or the rear arms' screw
# mirrored: the left arm has a mesh of its own. Else the same part goes on the left side, turned half round
Arm = namedtuple('Arm', 'meshes hinge_z ball_z length ball mirrored')
REAR_LOWER_ARM_LENGTH = 79.
REAR_UPPER_ARM_LENGTH = 77.5
ARMS = {
    (FRONT, UPPER): Arm(('arm_front_up', 'arm_front_up'), UPPER_ARM_HINGE_Z, UPPER_ARM_BALL_Z,
                        FRONT_UPPER_ARM_LENGTH, (82.99, 1.2), False),
    (FRONT, LOWER): Arm(('arm_front_low_right', 'arm_front_low_left'), LOWER_ARM_HINGE_Z, LOWER_ARM_BALL_Z,
                        FRONT_LOWER_ARM_LENGTH, (84.97, -2.5), True),
    (REAR, UPPER): Arm(('arm_rear_up', 'arm_rear_up'), UPPER_ARM_HINGE_Z, UPPER_ARM_BALL_Z,
                       REAR_UPPER_ARM_LENGTH, (77.5, 0), False),
    (REAR, LOWER): Arm(('arm_rear_low_right', 'arm_rear_low_left'), LOWER_ARM_HINGE_Z, LOWER_ARM_BALL_Z,
                       REAR_LOWER_ARM_LENGTH, (78.97, -2.5), True),
}


def _arm_turn(arm, side):
    """The arm at rest: its outer joint lies ball_z high."""
    slope = asin((arm.ball_z - arm.hinge_z) / arm.length) - atan2(arm.ball[1], arm.ball[0])
    cosine, sine = cos(slope), sin(slope)
    if side == RIGHT:
        return [[cosine, 0, -sine], [0, 1, 0], [sine, 0, cosine]]
    if arm.mirrored:
        return [[cosine, 0, sine], [0, 1, 0], [-sine, 0, cosine]]
    return [[-cosine, 0, sine], [0, -1, 0], [sine, 0, cosine]]


def _arm_hinge(end, arm, side):
    return (side * ARM_HINGE_X, ARMS_Y[end], arm.hinge_z)


def on_arm(end, level, side, point):
    """A point given in the right arm's own axes, on the car, on the arm of either side."""
    arm = ARMS[end, level]
    x, y, z = point
    own_point = (-x, y, z) if side == LEFT and arm.mirrored else (x, y, z)
    return add(_arm_hinge(end, arm, side), turned(_arm_turn(arm, side), own_point))


def _placed_arm(end, level, side):
    arm = ARMS[end, level]
    return part(arm.meshes[0 if side == RIGHT else 1], PRINTED, _arm_hinge(end, arm, side), turn=_arm_turn(arm, side))


def _arm_ball(level, side):
    x, z = ARMS[FRONT, level].ball
    return part('arm_ball', ARM_BALL, on_arm(FRONT, level, side, (x, 0, z)))


FRONT_ARM = {(level, side): _placed_arm(FRONT, level, side) for level in (UPPER, LOWER) for side in SIDES}
REAR_ARM = {(level, side): _placed_arm(REAR, level, side) for level in (UPPER, LOWER) for side in SIDES}
ARM_BALL_OF = {(level, side): _arm_ball(level, side) for level in (UPPER, LOWER) for side in SIDES}
# each side: upper arm, its ball, lower arm, its ball. The right side first
FRONT_ARMS = [piece for side in SIDES for level in (UPPER, LOWER)
              for piece in (FRONT_ARM[level, side], ARM_BALL_OF[level, side])]
REAR_ARMS = [REAR_ARM[level, side] for side in SIDES for level in (UPPER, LOWER)]


# ---- the rear hubs: the same part on both sides, its arrows to the front

def _reach(arm):
    """How far out from its hinge an arm's outer joint sits."""
    return sqrt(arm.length ** 2 - (arm.ball_z - arm.hinge_z) ** 2)


# the hubs' screws sit midway between the reach of the lower arms and that of the upper arms
REAR_HUB_SCREWS_X = ARM_HINGE_X + (_reach(ARMS[REAR, UPPER]) + _reach(ARMS[REAR, LOWER])) / 2
HUB_OUTSIDE_ITS_SCREWS = 4.5
TOE_IN = radians(1.5)
HALF_TURN_ABOUT_Y = [[-1, 0, 0], [0, 1, 0], [0, 0, -1]]


def rear_hub_turn(side):
    """The toe-in turns the hub about its screws, which stay along the car."""
    toe = turn_about_z(TOE_IN)
    return toe if side == RIGHT else times(HALF_TURN_ABOUT_Y, toe)


def on_rear_hub(side, x):
    """The point x outward on a rear hub's axis."""
    out = turned(rear_hub_turn(side), (x + HUB_OUTSIDE_ITS_SCREWS, 0, 0))
    return add((side * REAR_HUB_SCREWS_X, ARMS_Y[REAR], HUB_Z), out)


REAR_HUB = {side: part('rear_hub', PRINTED, on_rear_hub(side, 0), turn=rear_hub_turn(side)) for side in SIDES}
