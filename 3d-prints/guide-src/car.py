# The whole car as the page draws it around a step and when it moves: where every part of the guide sits on the car,
# and the chapter that fits each one.
import chassis
import chassis_chapters
import drivetrain
import phone
import steering
import suspension
from drawing import ANTENNA_BLACK
from drawing import ANTENNA_JACK_BRASS
from drawing import BATTERY
from drawing import BOARD
from drawing import BOTTOM_PLATE_PANE
from drawing import BOX
from drawing import CABLE_TIE
from drawing import ESC_BLACK
from drawing import FOAM
from drawing import LID
from drawing import MOTOR
from drawing import PINION
from drawing import PRINTED
from drawing import SPUR
from drawing import STEEL
from drawing import TPU
from drawing import on_car
from drawing import part
from drivetrain import PINION_SPEED
from drivetrain import SPUR_SPEED
from geometry import Y_DOWN_Z_TO_FRONT
from geometry import add
from motor_mount import LOCK_SCREW_TIP
from spec import ACCESSORY_FORWARD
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
from spec import FRONT_KNOB_ON_CAR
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

MOTOR_MOUNT = add(CAR_ORIGIN, MOTOR_MOUNT_ON_CAR)
MOTOR_AT = add(MOTOR_MOUNT, MOTOR_IN_MOUNT)

# The page draws a part around the steps of every chapter after the one that fits it.
# the chapter that fits each bought part of LABELED. A printed part there names its chapter itself
FITTED_IN = {
    'board': 'lid',
    'jack': 'lid',
    'antenna': 'lid',
    'antenna_nut': 'lid',
    'foam': 'lid',
    'esc': 'esc',
    'ties': 'esc',
    'battery': 'frame',
    'motor': 'motor',
    'clamp': 'motor',
    'lock_screw': 'motor',
    'pinion': 'motor',
    'spur': 'shaft',
    **{mesh: 'phone' for mesh in phone.MESHES},
}
# The same for the parts that turn when the car drives. The wheels are missing here on purpose: around the steps of later
# chapters the tires would cover what the step shows
TURNING_FITTED_IN = {
    **dict.fromkeys(('dr_diff', 'dr_gear', 'dr_input'), 'gear'),
    'dr_bone': 'arms',
    **dict.fromkeys(('dr_shaft', 'coupler'), 'shaft'),
}


def _spinning(a_part, speed):
    """sp: [a point on the line it spins about, the line's direction, turns for each turn of the motor]."""
    return dict(a_part, sp=[list(a_part['t']), list(TO_FRONT), speed])


# In the page's axes, the brace's. On the finished car, the first part of a chapter named here carries that chapter's label
LABELED = [
    part('brace', PRINTED, chapter='brace'),
    part('base', BOX, BOX_ON_BRACE, chapter='box'),
    part('board', BOARD, add(BOX_ON_BRACE, BOARD_IN_BOX)),
    part('lid', LID, BOX_ON_BRACE, chapter='lid'),
    part('foam', FOAM, BOX_ON_BRACE),
    part('jack', ANTENNA_JACK_BRASS, add(BOX_ON_BRACE, ANTENNA_JACK)),
    part('nut', LID, add(BOX_ON_BRACE, ANTENNA_NUT), turn=[[0, 0, -1], [0, 1, 0], [1, 0, 0]], chapter='lid'),
    part('antenna_nut', ANTENNA_BLACK, add(BOX_ON_BRACE, ANTENNA)),
    part('antenna', ANTENNA_BLACK, add(BOX_ON_BRACE, ANTENNA)),
    part('holder', PRINTED, ESC_HOLDER_ON_BRACE, chapter='esc'),
    part('esc', ESC_BLACK, add(ESC_HOLDER_ON_BRACE, ESC_IN_HOLDER)),
    part('ties', CABLE_TIE, ESC_HOLDER_ON_BRACE),
    part('rail', PRINTED, CAR_ORIGIN, chapter='rail'),
    part('battery', BATTERY, add(CAR_ORIGIN, BATTERY_IN_RAIL)),
    part('cap', PRINTED, add(CAR_ORIGIN, BATTERY_FRAME_ON_RAIL), chapter='frame'),
    part('guard', PRINTED, CAR_ORIGIN, chapter='guard'),
    part('cover', PRINTED, CAR_ORIGIN, chapter='guard'),
    part('mount', PRINTED, MOTOR_MOUNT, chapter='motor'),
    part('motor', MOTOR, MOTOR_AT, turn=Y_DOWN_Z_TO_FRONT),
    part('clamp', CABLE_TIE, MOTOR_MOUNT),
    _spinning(part('pinion', PINION, MOTOR_AT, turn=Y_DOWN_Z_TO_FRONT), PINION_SPEED),
    dict(part('lock_screw', STEEL, add(MOTOR_MOUNT, LOCK_SCREW_TIP)), sp=[list(MOTOR_AT), list(TO_FRONT), PINION_SPEED]),
    _spinning(part('spur', SPUR, add(CAR_ORIGIN, SPUR_ON_CAR), turn=Y_DOWN_Z_TO_FRONT), SPUR_SPEED),
    part('acc_rail', PRINTED, PHONE_STAND_ON_BRACE, chapter='phone'),
    part('phone_base', PRINTED, PHONE_STAND_ON_BRACE, chapter='phone'),
    part('stand_knob', PRINTED, add(PHONE_STAND_ON_BRACE, KNOB_IN_STAND), chapter='phone'),
    part('phone_holder', PRINTED, add(PHONE_STAND_ON_BRACE, PHONE_HINGE), chapter='phone'),
    part('phone_jaw', PRINTED, add(PHONE_STAND_ON_BRACE, PHONE_JAW_IN_STAND), chapter='phone'),
    *phone.phone(add(PHONE_STAND_ON_BRACE, PHONE_IN_STAND)),
    part('spoiler', PRINTED, add(CAR_ORIGIN, SPOILER_ON_CAR), chapter='spoiler'),
    on_car(steering.COVER_PLATE, id='steering'),
    on_car(chassis.GEARBOX_TOP[chassis.FRONT], id='gear'),
    part('front_socket', PRINTED, add(CAR_ORIGIN, BUMPER_ON_CAR), chapter='quick'),
    part('knob', PRINTED, add(CAR_ORIGIN, FRONT_KNOB_ON_CAR), chapter='quick'),
    part('front_adapter', PRINTED, add(CAR_ORIGIN, BUMPER_ON_CAR), chapter='bumper'),
    part('bumper', TPU, add(CAR_ORIGIN, ACCESSORY_FORWARD, BUMPER_ON_CAR), chapter='bumper'),
]

# pane: drawn as a tinted pane wherever the rest of the car is drawn whole, so the parts under it show
BOTTOM_PLATE = [dict(half, c=BOTTOM_PLATE_PANE, g=1, pane=1) for half in chassis.BOTTOM_PLATE]

# In the car's axes, without a label: (the chapter that fits them, parts)
UNLABELED = [
    ('floor', BOTTOM_PLATE),
    ('gear', [*chassis.GEARBOX_BOTTOM.values(), *chassis_chapters.GEARBOX_BEARINGS, chassis.GEARBOX_TOP[chassis.REAR]]),
    ('arms', suspension.following_suspension(chassis.FRONT_ARMS + chassis.REAR_ARMS)),
    ('arms', steering.HUBS_ON_CAR),
    ('arms', suspension.following_rear_hubs(chassis_chapters.REAR_HUB_SET)),
    ('shocks', [*chassis.SHOCK_MOUNT.values(), *suspension.SHOCKS]),
    ('shaft', [steering.STEERING_BASE]),
    ('steering', steering.STEERING_ON_CAR),
    ('motor', chassis.CLAMP_BARS),
    ('gap', [chassis.MOTOR_STOP]),
    ('servo', steering.SERVO_LINK_ON_CAR),
]


def every_part():
    """Every part of the finished car."""
    return LABELED + [on_car(a_part) for _, parts in UNLABELED for a_part in parts]


def whole_car(chapter_ids):
    """Every part of the finished car, each with the number of the chapter that fits it (sec)."""
    number_of = {chapter_id: number for number, chapter_id in enumerate(chapter_ids)}
    car = [dict(a_part, sec=number_of[a_part['id'] or FITTED_IN[a_part['m']]]) for a_part in LABELED]
    for chapter_id, parts in UNLABELED:
        car += [on_car(a_part, sec=number_of[chapter_id]) for a_part in parts]
    return car


def drive_train(chapter_ids):
    """Every part that turns when the car drives. Those drawn around later steps have the number of their chapter (sec)."""
    return [dict(piece, sec=chapter_ids.index(TURNING_FITTED_IN[piece['m']])) if piece['m'] in TURNING_FITTED_IN else piece
            for piece in drivetrain.on_page()]
