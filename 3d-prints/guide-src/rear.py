# The car's own rear end as the moving car draws it, in the car's axes: gearbox, arms, hubs and the lower arms' screws.
# Both shock mounts are here too. Screw holes and hinge spacings are read from the car's own parts.
from math import asin
from math import cos
from math import sin

from drawing import CAR_ARM
from drawing import CONTEXT
from drawing import PRINTED
from drawing import STEEL
from drawing import part
from geometry import HALF_TURN_ABOUT_Z
from geometry import Y_UP_Z_TO_REAR
from spec import ARM_HINGE_X
from spec import HUB_Y
from spec import HUB_Z
from spec import LOWER_ARM_BALL_Z
from spec import LOWER_ARM_HINGE_Z
from spec import REAR_AXLE_Y
from spec import UPPER_ARM_BALL_Z
from spec import UPPER_ARM_HINGE_Z

# The rear gearbox is the front one turned half round:
# a part at y on the front end sits at FRONT_TO_REAR_Y - y on the rear end
FRONT_TO_REAR_Y = 2 * (HUB_Y - 139.8)
SHOCK_MOUNT_Y = 173.25 - 9.5        # the mount's two screws sit on the gearbox top's holes at y 173.25
SHOCK_MOUNT_Z = 70
SHOCK_TOP = (30, SHOCK_MOUNT_Y + 15.1 + 4, 80)      # the right front shock's upper screw
REAR_LOWER_ARM_LENGTH = 79.
REAR_UPPER_ARM_LENGTH = 77.5
HUB_OUTSIDE_ITS_PINS = 4.5
FACING_LEFT_Y_UP_Z_TO_FRONT = [[-1, 0, 0], [0, 0, 1], [0, 1, 0]]
LOWER_ARM_SCREW_HEADS_Y = ((178, None), (-152, HALF_TURN_ABOUT_Z))      # the frame ends' outer faces


def _reach(arm_length, ball_z, hinge_z):
    """How far out from its hinge an arm's ball sits."""
    return arm_length * cos(asin((ball_z - hinge_z) / arm_length))


# the hubs' pins sit midway between the reach of the lower arms and that of the upper arms
HUB_PINS_X = ARM_HINGE_X + (_reach(REAR_LOWER_ARM_LENGTH, LOWER_ARM_BALL_Z, LOWER_ARM_HINGE_Z)
                            + _reach(REAR_UPPER_ARM_LENGTH, UPPER_ARM_BALL_Z, UPPER_ARM_HINGE_Z)) / 2


def _arm(mesh, side, hinge_z, ball_z, length):
    """An arm from its hinge on the gearbox out to its ball. Its mesh lies along its own z, around its middle."""
    angle = asin((ball_z - hinge_z) / length)
    out, rise = side * cos(angle), sin(angle)
    middle = (side * ARM_HINGE_X + length / 2 * out, REAR_AXLE_Y, hinge_z + length / 2 * rise)
    return part(mesh, CAR_ARM, middle, turn=[[0, -rise, out], [1, 0, 0], [0, out, rise]])


def _side(side):
    lower_arm = 'rx_arm_low' if side > 0 else 'rx_arm_low_left'
    hub_turn = Y_UP_Z_TO_REAR if side > 0 else FACING_LEFT_Y_UP_Z_TO_FRONT
    return [
        _arm('rx_arm_up', side, UPPER_ARM_HINGE_Z, UPPER_ARM_BALL_Z, REAR_UPPER_ARM_LENGTH),
        _arm(lower_arm, side, LOWER_ARM_HINGE_Z, LOWER_ARM_BALL_Z, REAR_LOWER_ARM_LENGTH),
        part('rx_hub', CAR_ARM, (side * (HUB_PINS_X + HUB_OUTSIDE_ITS_PINS), REAR_AXLE_Y, HUB_Z), turn=hub_turn),
    ]


REAR_GEARBOX = [
    part('sx_gearbox', CONTEXT, (0, FRONT_TO_REAR_Y, 0), turn=HALF_TURN_ABOUT_Z),
    part('rx_gearbox_top', CONTEXT, (0, FRONT_TO_REAR_Y, 0), turn=HALF_TURN_ABOUT_Z),
]
REAR_ARMS_AND_HUBS = _side(1) + _side(-1)
FRONT_SHOCK_MOUNT = part('rx_shock_mount', CAR_ARM, (0, SHOCK_MOUNT_Y, SHOCK_MOUNT_Z), turn=Y_UP_Z_TO_REAR)
REAR_SHOCK_MOUNT = part('rx_shock_mount', CAR_ARM, (0, FRONT_TO_REAR_Y - SHOCK_MOUNT_Y, SHOCK_MOUNT_Z),
                        turn=FACING_LEFT_Y_UP_Z_TO_FRONT)
# this project's shock mount, in place of the car's own: on its riser, or in one piece with it
GEARBOX_TOP_Z = 50
NEW_MOUNT_SCREWS_Y = 173.25
RISER_MM = 10
FRONT_RISER_AT = (0, NEW_MOUNT_SCREWS_Y, GEARBOX_TOP_Z)
FRONT_MOUNT_AT = (0, NEW_MOUNT_SCREWS_Y, GEARBOX_TOP_Z + RISER_MM)
REAR_RISER_AT = (0, FRONT_TO_REAR_Y - NEW_MOUNT_SCREWS_Y, GEARBOX_TOP_Z)
REAR_MOUNT_AT = (0, FRONT_TO_REAR_Y - NEW_MOUNT_SCREWS_Y, GEARBOX_TOP_Z + RISER_MM)
NEW_SHOCK_MOUNTS = [
    part('shock_mount_one', PRINTED, FRONT_MOUNT_AT),
    part('shock_mount_one', PRINTED, REAR_MOUNT_AT, turn=HALF_TURN_ABOUT_Z),
]
LOWER_ARM_SCREWS = [part('rx_pin', STEEL, (side * ARM_HINGE_X, y, LOWER_ARM_HINGE_Z), turn=turn)
                    for side in (1, -1) for y, turn in LOWER_ARM_SCREW_HEADS_Y]
