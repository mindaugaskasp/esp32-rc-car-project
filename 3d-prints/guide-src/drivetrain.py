# The drive train, shown when the car moves: center shaft with its sleeves, both differentials, drive shafts, wheels.
# In the car's axes. Each piece spins about its own line, at its own share of the motor's speed.
import shaftline
from drawing import SHAFT_STEEL
from drawing import on_car
from drawing import part
from geometry import HALF_TURN_ABOUT_Z
from geometry import add
from geometry import axes_with_x_along
from geometry import from_to
from geometry import rounded
from geometry import unit
from spec import CAR_ORIGIN
from spec import HUB_X
from spec import HUB_Y
from spec import HUB_Z
from spec import REAR_AXLE_Y
from spec import RIGHT_AND_LEFT
from spec import TO_FRONT
from spec import TO_LEFT
from spec import UP
from spec import drive_shaft_ends

CENTER_SHAFT = '#4dabf7'
COUPLER = '#dfe3e8'
DIFFERENTIAL = '#ffa94d'
TIRE = '#2b2d31'
RIM = '#e9ecef'

SPUR_TEETH = 64
PINION_TEETH = 28           # the small gear as drawn
BEVEL_RATIO = 2.8           # the differentials' gearing as drawn
MOTOR_TURNS_PER_SHAFT_TURN = SPUR_TEETH / PINION_TEETH
SHAFT_SPEED = 1 / MOTOR_TURNS_PER_SHAFT_TURN
WHEEL_SPEED = 1 / MOTOR_TURNS_PER_SHAFT_TURN / BEVEL_RATIO
SPUR_SPEED = PINION_TEETH / SPUR_TEETH
PINION_SPEED = -1.
DIFFERENTIAL_Z = 25
TIRE_FAINT = 2


def spinning(a_part, place, axis, speed, group=None):
    """A drawn piece that spins when the car drives.

    sp  [a point on its line, the line's direction, turns for each turn of the motor]
    mv  the group it follows when the steering or the suspension moves
    """
    spin = [[round(coordinate, 3) for coordinate in place], [round(coordinate, 5) for coordinate in axis], speed]
    return dict(a_part, sp=spin, mv=group)


def _on_center_shaft(mesh, color, y, turn=None):
    place = (0, y, shaftline.SHAFT_HEIGHT_MM)
    return spinning(part(mesh, color, place, turn=turn), place, TO_FRONT, SHAFT_SPEED)


def _axle(axle_y, shaft_group, wheel_group):
    """A differential with both its drive shafts and wheels. The groups' names get each side's letter."""
    middle = (0, axle_y, DIFFERENTIAL_Z)
    pieces = [spinning(part('dr_diff', DIFFERENTIAL, middle), middle, TO_LEFT, WHEEL_SPEED)]
    for side, letter in RIGHT_AND_LEFT:
        inner, outer = drive_shaft_ends(side, axle_y)
        along_shaft = unit(from_to(inner, outer))
        shaft = part('dr_bone', SHAFT_STEEL, inner, turn=axes_with_x_along(along_shaft, UP))
        toward_middle = [-coordinate * side for coordinate in along_shaft]
        pieces.append(spinning(shaft, inner, toward_middle, WHEEL_SPEED, shaft_group + letter))
        wheel_middle = (side * HUB_X, axle_y, HUB_Z)
        turn = None if side > 0 else HALF_TURN_ABOUT_Z
        for mesh, color, faint in (('dr_tire', TIRE, TIRE_FAINT), ('dr_rim', RIM, 0)):
            wheel = part(mesh, color, wheel_middle, turn=turn, faint=faint)
            pieces.append(spinning(wheel, wheel_middle, TO_LEFT, WHEEL_SPEED, wheel_group + letter))
    return pieces


DRIVE_TRAIN = [
    _on_center_shaft('dr_shaft', CENTER_SHAFT, shaftline.ROD_REAR_END_Y),
    _on_center_shaft('coupler', COUPLER, shaftline.REAR_COUPLER_Y),
    _on_center_shaft('coupler', COUPLER, shaftline.FRONT_COUPLER_Y),
    _on_center_shaft('dr_input', SHAFT_STEEL, shaftline.REAR_INPUT_SHAFT_Y),
    _on_center_shaft('dr_input', SHAFT_STEEL, shaftline.FRONT_INPUT_SHAFT_Y, turn=HALF_TURN_ABOUT_Z),
    *_axle(HUB_Y, 'bone', 'hub'),
    *_axle(REAR_AXLE_Y, 'rbone', 'rhub'),
]
assert sum(1 for piece in DRIVE_TRAIN if (piece['mv'] or '')[:2] in ('rh', 'rb')) == 6, \
    'both rear wheels, rims and drive shafts must follow the suspension'


def on_page():
    """The drive train as the page places it: in the brace's axes."""
    return [on_car(piece, sp=[rounded(add(piece['sp'][0], CAR_ORIGIN), 3), *piece['sp'][1:]]) for piece in DRIVE_TRAIN]
