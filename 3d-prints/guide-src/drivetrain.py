# The drive train, shown when the car moves: center shaft with its sleeves, both differentials, drive shafts, wheels.
# In the car's axes. Each piece spins about its own line, at its own share of the motor's speed.
import shaftline
from chassis import on_rear_hub
from chassis import rear_hub_turn
from drawing import SHAFT_STEEL
from drawing import on_car
from drawing import part
from geometry import HALF_TURN_ABOUT_Z
from geometry import add
from geometry import axes_with_x_along
from geometry import from_to
from geometry import rounded
from geometry import unit
from spec import AXLE_PIN_X
from spec import CAR_ORIGIN
from spec import HUB_X
from spec import HUB_Y
from spec import HUB_Z
from spec import REAR_AXLE_Y
from spec import RIGHT_AND_LEFT
from spec import TO_FRONT
from spec import TO_LEFT
from spec import UP
from spec import WHEEL_AXLE_ON_REAR_HUB_X
from spec import drive_shaft_ends

CENTER_SHAFT = '#4dabf7'
COUPLER = '#dfe3e8'
DIFFERENTIAL = '#ffa94d'
TIRE = '#2b2d31'
RIM = '#e9ecef'
PIN = '#ffa94d'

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


# Each differential with its drive gear. The rear gearbox is the front one turned half round, gears included:
# so both axles turn the same way. As drawn, the big gear is on its mesh's left and the drive gear's shaft points to the front
FRONT_GEARS_MIDDLE = (0, HUB_Y, DIFFERENTIAL_Z)
REAR_GEARS_MIDDLE = (0, REAR_AXLE_Y, DIFFERENTIAL_Z)
FRONT_DIFFERENTIAL = [part('dr_diff', DIFFERENTIAL, FRONT_GEARS_MIDDLE),
                      part('dr_gear', DIFFERENTIAL, FRONT_GEARS_MIDDLE, turn=HALF_TURN_ABOUT_Z)]
REAR_DIFFERENTIAL = [part('dr_diff', DIFFERENTIAL, REAR_GEARS_MIDDLE, turn=HALF_TURN_ABOUT_Z),
                     part('dr_gear', DIFFERENTIAL, REAR_GEARS_MIDDLE)]
FRONT_INPUT_SHAFT = part('dr_input', SHAFT_STEEL, (0, shaftline.FRONT_INPUT_SHAFT_Y, shaftline.SHAFT_HEIGHT_MM),
                         turn=HALF_TURN_ABOUT_Z)
REAR_INPUT_SHAFT = part('dr_input', SHAFT_STEEL, (0, shaftline.REAR_INPUT_SHAFT_Y, shaftline.SHAFT_HEIGHT_MM))
CENTER_ROD = part('dr_shaft', CENTER_SHAFT, (0, shaftline.ROD_REAR_END_Y, shaftline.SHAFT_HEIGHT_MM))
COUPLERS = [part('coupler', COUPLER, (0, y, shaftline.SHAFT_HEIGHT_MM))
            for y in (shaftline.REAR_COUPLER_Y, shaftline.FRONT_COUPLER_Y)]


def drive_shaft(side, axle_y):
    """A dog bone from the differential to the cup of the wheel's axle."""
    inner, outer = drive_shaft_ends(side, axle_y)
    return part('dr_bone', SHAFT_STEEL, inner, turn=axes_with_x_along(unit(from_to(inner, outer)), UP))


def wheel(side, axle_y):
    """A tire on its rim, the hex adapter that the rim sits on, and the nut that locks it."""
    middle = (side * HUB_X, axle_y, HUB_Z)
    turn = None if side > 0 else HALF_TURN_ABOUT_Z
    return [part(mesh, color, middle, turn=turn, faint=faint)
            for mesh, color, faint in (('dr_tire', TIRE, TIRE_FAINT), ('dr_rim', RIM, 0), ('dr_hex', COUPLER, 0),
                                       ('wheel_nut', PIN, 0))]


def axle_pin(side, axle_y):
    """The pin through a wheel axle's cross hole, just outside the hub. It lies level, so it stays in before the adapter is on."""
    if axle_y == HUB_Y:
        return part('axle_pin', PIN, (side * (HUB_X + AXLE_PIN_X), HUB_Y, HUB_Z))
    return part('axle_pin', PIN, on_rear_hub(side, WHEEL_AXLE_ON_REAR_HUB_X + AXLE_PIN_X), turn=rear_hub_turn(side))


def _axle(axle_y, gears, shaft_group, wheel_group):
    """A differential with both its drive shafts and wheels, turning. The groups' names get each side's letter."""
    ring_gear, drive_gear = gears
    pieces = [spinning(ring_gear, ring_gear['t'], TO_LEFT, WHEEL_SPEED),
              spinning(drive_gear, drive_gear['t'], TO_FRONT, SHAFT_SPEED)]
    for side, letter in RIGHT_AND_LEFT:
        inner, outer = drive_shaft_ends(side, axle_y)
        toward_middle = [-coordinate * side for coordinate in unit(from_to(inner, outer))]
        pieces.append(spinning(drive_shaft(side, axle_y), inner, toward_middle, WHEEL_SPEED, shaft_group + letter))
        pieces += [spinning(piece, piece['t'], TO_LEFT, WHEEL_SPEED, wheel_group + letter)
                   for piece in [axle_pin(side, axle_y)] + wheel(side, axle_y)]
    return pieces


DRIVE_TRAIN = [
    *[spinning(piece, piece['t'], TO_FRONT, SHAFT_SPEED)
      for piece in [CENTER_ROD] + COUPLERS + [REAR_INPUT_SHAFT, FRONT_INPUT_SHAFT]],
    *_axle(HUB_Y, FRONT_DIFFERENTIAL, 'bone', 'hub'),
    *_axle(REAR_AXLE_Y, REAR_DIFFERENTIAL, 'rbone', 'rhub'),
]
assert sum(1 for piece in DRIVE_TRAIN if (piece['mv'] or '')[:2] in ('rh', 'rb')) == 12, \
    'both rear tires, rims, adapters, nuts, pins and drive shafts must follow the suspension'


def on_page():
    """The drive train as the page places it: in the brace's axes."""
    return [on_car(piece, sp=[rounded(add(piece['sp'][0], CAR_ORIGIN), 3), *piece['sp'][1:]]) for piece in DRIVE_TRAIN]
