# The whole car as the page draws it around a step and when it moves: where every part of the guide sits on the car,
# the car's own parts, and the chapter that fits each one.
from drawing import ANTENNA_BLACK
from drawing import ANTENNA_JACK_BRASS
from drawing import BATTERY
from drawing import BOARD
from drawing import BOX
from drawing import CAR_FRAME
from drawing import CONTEXT
from drawing import ESC_BLACK
from drawing import LID
from drawing import MOTOR
from drawing import PHONE_BLACK
from drawing import PINION
from drawing import PRINTED
from drawing import SPUR
from drawing import TPU
from drawing import on_car
from drawing import part
from drivetrain import PINION_SPEED
from drivetrain import SPUR_SPEED
from geometry import Y_DOWN_Z_TO_FRONT
from geometry import add
from rear import FRONT_SHOCK_MOUNT
from rear import LOWER_ARM_SCREWS
from rear import NEW_SHOCK_MOUNTS
from rear import REAR_ARMS_AND_HUBS
from rear import REAR_GEARBOX
from rear import REAR_SHOCK_MOUNT
from spec import ANTENNA
from spec import ANTENNA_JACK
from spec import ANTENNA_NUT
from spec import BATTERY_FRAME_ON_RAIL
from spec import BATTERY_IN_RAIL
from spec import BOARD_IN_BOX
from spec import BOX_ON_BRACE
from spec import BUMPER_ON_CAR
from spec import CAR_ORIGIN
from spec import ESC_HOLDER_ON_BRACE
from spec import ESC_IN_HOLDER
from spec import GEARBOX_TOP_ON_CAR
from spec import KNOB_IN_STAND
from spec import MOTOR_IN_MOUNT
from spec import MOTOR_MOUNT_ON_CAR
from spec import PHONE_HINGE
from spec import PHONE_IN_STAND
from spec import PHONE_JAW_IN_STAND
from spec import PHONE_STAND_ON_BRACE
from spec import SPOILER_ON_CAR
from spec import SPUR_ON_CAR
from spec import TO_FRONT
import steering
import suspension

MOTOR_MOUNT = add(CAR_ORIGIN, MOTOR_MOUNT_ON_CAR)
MOTOR_AT = add(MOTOR_MOUNT, MOTOR_IN_MOUNT)

# sec is the number of the chapter that fits a part: the page draws the part around the steps of every later chapter.
CARS_OWN = -2           # in place of a chapter's number: drawn from the bare car on
# the meshes that are the car's own, though the list below places them
OWN_MESHES = ('frame', 'sx_base', 'sx_top', 'sx_servo', 'sx_servo_arm', 'spur')
# the chapter that fits each bought part. A printed part names its chapter itself
FITTED_IN = {
    'board': 'lid',
    'jack': 'lid',
    'antenna': 'lid',
    'esc': 'esc',
    'battery': 'frame',
    'motor': 'motor',
    'pinion': 'motor',
    'phone': 'phone',
}


def _spinning(a_part, speed):
    """sp: [a point on the line it spins about, the line's direction, turns for each turn of the motor]."""
    return dict(a_part, sp=[list(a_part['t']), list(TO_FRONT), speed])


def _steering_part(a_part):
    """One of the car's own steering parts, with the group it follows where it moves."""
    chapter = 'steering' if a_part is steering.COVER_PLATE else None
    placed = on_car(a_part, steps=None, ex=[0, 75, 0], id=chapter)
    if a_part is steering.SERVOS_ARM:
        return dict(placed, mv='horn')
    return placed


# Every part with the offset (ex) that the exploded view of the whole car moves it by, in the page's axes: the brace's
PLACED = [
    part('brace', PRINTED, chapter='brace'),
    part('base', BOX, BOX_ON_BRACE, apart=(0, 0, 35), chapter='box'),
    part('board', BOARD, add(BOX_ON_BRACE, BOARD_IN_BOX), apart=(0, 0, 60)),
    part('lid', LID, BOX_ON_BRACE, apart=(0, 0, 95), chapter='lid'),
    part('jack', ANTENNA_JACK_BRASS, add(BOX_ON_BRACE, ANTENNA_JACK), apart=(0, 0, 95)),
    part('nut', LID, add(BOX_ON_BRACE, ANTENNA_NUT), apart=(0, 0, 112), chapter='lid'),
    part('antenna', ANTENNA_BLACK, add(BOX_ON_BRACE, ANTENNA), apart=(0, 0, 150)),
    part('holder', PRINTED, ESC_HOLDER_ON_BRACE, apart=(0, 0, 40), chapter='esc'),
    part('esc', ESC_BLACK, add(ESC_HOLDER_ON_BRACE, ESC_IN_HOLDER), apart=(0, 0, 80)),
    part('rail', PRINTED, CAR_ORIGIN, apart=(-45, 0, 0), chapter='rail'),
    part('battery', BATTERY, add(CAR_ORIGIN, BATTERY_IN_RAIL), apart=(-45, 0, 45)),
    part('cap', PRINTED, add(CAR_ORIGIN, BATTERY_FRAME_ON_RAIL), apart=(-45, 0, 90), chapter='frame'),
    part('cover', PRINTED, CAR_ORIGIN, apart=(-85, 0, 0), chapter='cover'),
    part('guard', PRINTED, CAR_ORIGIN, apart=(70, 0, 0), chapter='guard'),
    part('mount', PRINTED, MOTOR_MOUNT, apart=(35, 0, -25), chapter='motor'),
    part('motor', MOTOR, MOTOR_AT, turn=Y_DOWN_Z_TO_FRONT, apart=(35, 45, -10)),
    _spinning(part('pinion', PINION, MOTOR_AT, turn=Y_DOWN_Z_TO_FRONT, apart=(35, 45, -10)), PINION_SPEED),
    _spinning(part('spur', SPUR, add(CAR_ORIGIN, SPUR_ON_CAR), turn=Y_DOWN_Z_TO_FRONT, apart=(0, -45, 0)), SPUR_SPEED),
    part('acc_rail', PRINTED, PHONE_STAND_ON_BRACE, apart=(0, -60, 8), chapter='phone'),
    part('phone_base', PRINTED, PHONE_STAND_ON_BRACE, apart=(0, -60, 20), chapter='phone'),
    part('knob', PRINTED, add(PHONE_STAND_ON_BRACE, KNOB_IN_STAND), apart=(0, -60, 26), chapter='phone'),
    part('phone_holder', PRINTED, add(PHONE_STAND_ON_BRACE, PHONE_HINGE), apart=(0, -60, 50), chapter='phone'),
    part('phone_jaw', PRINTED, add(PHONE_STAND_ON_BRACE, PHONE_JAW_IN_STAND), apart=(0, -60, 80), chapter='phone'),
    part('phone', PHONE_BLACK, add(PHONE_STAND_ON_BRACE, PHONE_IN_STAND), apart=(0, -110, 50)),
    part('spoiler', PRINTED, add(CAR_ORIGIN, SPOILER_ON_CAR), apart=(0, -70, 0), chapter='spoiler'),
    # own: the car's own frame, drawn as a tinted pane wherever the rest of the car is drawn whole
    dict(part('frame', CAR_FRAME, CAR_ORIGIN, faint=1, apart=(0, 0, -55)), own=1),
    *[_steering_part(a_part) for a_part in steering.CARS_OWN],
    part('gearbox_top', PRINTED, add(CAR_ORIGIN, GEARBOX_TOP_ON_CAR), apart=(0, 75, 45), chapter='gear'),
    part('bumper', TPU, add(CAR_ORIGIN, BUMPER_ON_CAR), apart=(0, 130, 0), chapter='bumper'),
]

# the car's own suspension and rear end, in the car's axes
SUSPENSION_AND_REAR = (
    suspension.following_suspension(suspension.FRONT_ARMS, suspension.FRONT_ARM_GROUPS)
    + REAR_GEARBOX
    + suspension.following_suspension(REAR_ARMS_AND_HUBS, suspension.REAR_GROUPS)
    + LOWER_ARM_SCREWS
    + suspension.SHOCKS)


def _fitted_by(a_part, chapter_ids):
    if a_part['m'] in OWN_MESHES:
        return CARS_OWN
    return chapter_ids.index(a_part['id'] or FITTED_IN[a_part['m']])


def whole_car(chapter_ids):
    """Every part of the finished car, each with the number of the chapter that fits it (sec)."""
    car = [dict(a_part, sec=_fitted_by(a_part, chapter_ids)) for a_part in PLACED]
    car += [on_car(a_part, sec=CARS_OWN) for a_part in SUSPENSION_AND_REAR]
    car.append(dict(part('sx_gearbox', CONTEXT, CAR_ORIGIN), sec=CARS_OWN))
    # the car's own gearbox top stays until the chapter that swaps it
    car.append(dict(part('gearbox_top', CONTEXT, add(CAR_ORIGIN, GEARBOX_TOP_ON_CAR)), sec=CARS_OWN,
                    until=chapter_ids.index('gear')))
    # so do its own shock mounts
    shock_mounts = chapter_ids.index('shocks')
    car += [on_car(a_part, sec=CARS_OWN, until=shock_mounts) for a_part in (FRONT_SHOCK_MOUNT, REAR_SHOCK_MOUNT)]
    car += [on_car(a_part, sec=shock_mounts) for a_part in NEW_SHOCK_MOUNTS]
    car += [on_car(a_part, sec=chapter_ids.index('steering')) for a_part in steering.ON_CAR]
    return car
