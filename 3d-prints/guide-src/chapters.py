# The drawings of the guide's chapters, in the order the car is built: each chapter's pieces and, for every step,
# the camera, what the picture frames and the hardware that goes in. texts.py has the words, step for step.
import attachments
import geargap
import steering_chapter
from drawing import ANTENNA_BLACK
from drawing import ANTENNA_JACK_BRASS
from drawing import BOARD
from drawing import BOX
from drawing import CABLE_TIE
from drawing import CAR_FRAME
from drawing import CONTEXT
from drawing import ESC_BLACK
from drawing import FOAM
from drawing import LID
from drawing import MOTOR
from drawing import PHONE_BLACK
from drawing import PINION
from drawing import PRINTED
from drawing import around
from drawing import chapter
from drawing import part
from drawing import shown_in
from drawing import step
from geometry import Y_DOWN_Z_TO_FRONT
from geometry import add
from geometry import negated
from spec import ANTENNA
from spec import ANTENNA_JACK
from spec import ANTENNA_NUT
from spec import BATTERY_FRAME_ON_RAIL
from spec import BOARD_IN_BOX
from spec import BOX_ON_BRACE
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
from suspension import FRONT_UPPER_ARMS

BRACE = chapter(
    'brace', 'Top brace',
    at=(0, 0, 0),
    marks=[['Motor end', [0, -4, 6]], ['Steering end', [0, 268, 6]]],
    parts=[part('brace', PRINTED)],
    steps=[
        step((-60, 42), ['br_ins_box', 'br_ins_esc']),
        step((-60, 42), ['br_bolt_m', 'br_bolt_s']),
    ])

RAIL = chapter(
    'rail', 'Battery rail',
    marks=[['Motor end', [-41, -88, 8]], ['Steering end', [-41, 89, 8]]],
    parts=[
        part('rail', PRINTED),
        part('frame', CAR_FRAME, faint=1, steps=[3]),
    ],
    steps=[
        step((172, -38), ['ra_ins_low']),
        step((-140, 38), ['ra_ins_top']),
        step((-112, -20), ['ra_nut', 'ra_post'], fit=around([-41.5, -70, 8], 52)),
        step((172, -22), ['ra_edge', 'ra_floor']),
    ])

COVER = chapter(
    'cover', 'Edge cover',
    marks=[['Motor end', [-78, -68, 0]], ['Steering end', [-78, 69, 0]]],
    parts=[
        part('cover', PRINTED),
        part('rail', CONTEXT, faint=1),
    ],
    steps=[
        step((-155, 22), ['ra_cover']),
    ])

MOTOR_MOUNT = chapter(
    'motor', 'Motor mount',
    at=add(CAR_ORIGIN, MOTOR_MOUNT_ON_CAR),
    marks=[['Gear side', [0, -84, 36]]],
    parts=[
        part('mount', PRINTED),
        part('motor', MOTOR, MOTOR_IN_MOUNT, turn=Y_DOWN_Z_TO_FRONT, steps=[1], apart=(0, 62, 0)),
        part('motor', MOTOR, MOTOR_IN_MOUNT, turn=Y_DOWN_Z_TO_FRONT, steps=[2, 3]),
        part('pinion', PINION, MOTOR_IN_MOUNT, turn=Y_DOWN_Z_TO_FRONT, steps=[3]),
        part('frame', CAR_FRAME, negated(MOTOR_MOUNT_ON_CAR), faint=1, steps=[3]),
    ],
    steps=[
        step((-128, 34), ['mo_nut_rear', 'mo_nut_side', 'mo_nut_low']),
        step((-118, 20), ['mo_face']),
        step((-38, 28), ['mo_clamp']),
        step((-60, -28), ['mo_slot20', 'mo_slot18', 'mo_wash'], fit=around([0, -60, -8], 62)),
    ])

GUARD = chapter(
    'guard', 'Servo-side guard',
    marks=[['Motor end', [66, -75, 8]], ['Steering end', [74, 73, 8]]],
    parts=[
        part('guard', PRINTED, steps=[0, 1, 2]),
        part('guard', PRINTED, faint=1, steps=[3]),
        part('frame', CAR_FRAME, faint=1, steps=[2]),
        *geargap.parts(steps=[3]),
    ],
    steps=[
        step((155, 42), ['gu_nut']),
        step((-55, 34), ['gu_adjnut', 'gu_adj'], fit=around([70, -56, 10], 44)),
        step((-40, -30), ['gu_edge', 'gu_floor']),
        geargap.STEP,
    ])

BOX_ON_THE_BRACE = chapter(
    'box', 'ESP32 box',
    at=BOX_ON_BRACE,
    marks=[['USB end, towards the motor', [0, -56, 3]], ['Steering end', [0, 71, 3]]],
    parts=[
        part('base', BOX),
        part('brace', CONTEXT, negated(BOX_ON_BRACE), faint=1, steps=[1]),
    ],
    steps=[
        step((-50, 38), ['bx_ins']),
        step((-50, 38), ['bx_scr'], fit=around([0, 7, 8], 82)),
    ])

# the board goes in once the lid's antenna lead is there, so that step belongs to the lid's chapter
LID_AND_BOARD = chapter(
    'lid', 'Box lid and antenna nut',
    at=BOX_ON_BRACE,
    parts=[
        part('lid', LID, steps=[0, 1, 2, 4]),
        part('jack', ANTENNA_JACK_BRASS, ANTENNA_JACK, steps=[0], apart=(0, 0, -34)),
        part('jack', ANTENNA_JACK_BRASS, ANTENNA_JACK, steps=[1, 2, 4]),
        part('nut', LID, ANTENNA_NUT, steps=[1], apart=(0, 0, 18)),
        part('nut', LID, ANTENNA_NUT, steps=[2, 4]),
        part('foam', FOAM, steps=[2], apart=(0, 0, -14)),
        part('foam', FOAM, steps=[4]),
        part('antenna', ANTENNA_BLACK, ANTENNA, steps=[4], apart=(0, 0, 60)),
        part('base', CONTEXT, faint=1, steps=[4]),
        part('base', BOX, steps=[3]),
        part('board', BOARD, BOARD_IN_BOX, steps=[3], apart=(0, 0, 40)),
    ],
    steps=[
        step((-50, -32)),
        step((-50, 35)),
        step((-70, -58)),
        step((-50, 48), fit=around([0, 7, 12], 82)),
        step((-50, 35), ['ld_scr']),
    ])

ESC_HOLDER = chapter(
    'esc', 'ESC holder',
    at=ESC_HOLDER_ON_BRACE,
    marks=[['Motor end', [0, -44, 10]]],
    parts=[
        part('holder', PRINTED),
        part('brace', CONTEXT, negated(ESC_HOLDER_ON_BRACE), faint=1, steps=[0]),
        part('esc', ESC_BLACK, ESC_IN_HOLDER, steps=[1], apart=(0, 0, 34)),
        part('ties', CABLE_TIE, steps=[1, 2]),
        part('esc', ESC_BLACK, ESC_IN_HOLDER, steps=[2]),
    ],
    steps=[
        step((-50, 48), ['es_scr'], fit=around([5, 0, 8], 62)),
        step((-50, 42)),
        step((-50, 42)),
    ])

BATTERY_FRAME = chapter(
    'frame', 'Battery frame',
    at=add(CAR_ORIGIN, BATTERY_FRAME_ON_RAIL),
    marks=[['Motor end', [-41, -54, 6]], ['Steering end', [-41, 60, 6]]],
    parts=[
        part('cap', PRINTED),
        part('rail', CONTEXT, negated(BATTERY_FRAME_ON_RAIL), faint=1),
    ],
    steps=[
        step((-140, 40)),
        step((-140, 40), ['fr_scr']),
        step((-140, 40)),
    ])

GEARBOX_TOP = chapter(
    'gear', 'Front gearbox top',
    parts=[
        part('sx_gearbox', CONTEXT, steps=[0, 1]),
        part('gearbox_top', PRINTED, GEARBOX_TOP_ON_CAR, steps=[0], apart=(0, 0, 34)),
        part('gearbox_top', PRINTED, GEARBOX_TOP_ON_CAR, steps=[1]),
        *shown_in(FRONT_UPPER_ARMS, [1], label='upper arm'),
    ],
    steps=[
        step((-145, 30), fit=around([0, 152, 28], 52)),
        step((-145, 30), ['ge_front', 'ge_rear'], fit=around([0, 152, 34], 66)),
    ])

PHONE_STAND = chapter(
    'phone', 'Phone stand',
    at=PHONE_STAND_ON_BRACE,
    marks=[['Motor end, rear of the car', [0, -16, 6]], ['Films this way, to the front', [0, 75, 70]]],
    parts=[
        part('acc_rail', PRINTED),
        part('brace', CONTEXT, negated(PHONE_STAND_ON_BRACE), faint=1),
        part('phone_base', PRINTED, steps=[2], apart=(64, 0, 0)),
        part('phone_base', PRINTED, steps=[3, 4, 5, 6]),
        part('knob', PRINTED, KNOB_IN_STAND, steps=[3], apart=(0, 0, 26)),
        part('knob', PRINTED, KNOB_IN_STAND, steps=[4, 5, 6]),
        part('phone_holder', PRINTED, PHONE_HINGE, steps=[4, 5, 6]),
        part('phone_jaw', PRINTED, PHONE_JAW_IN_STAND, steps=[4], apart=(0, 30, 0)),
        part('phone_jaw', PRINTED, PHONE_JAW_IN_STAND, steps=[5]),
        part('phone_jaw', PRINTED, PHONE_JAW_IN_STAND, steps=[6], apart=(0, 0, 22)),
        part('phone', PHONE_BLACK, PHONE_IN_STAND, steps=[6], apart=(0, -50, 0)),
    ],
    steps=[
        step((-40, 40), ['ph_ins'], fit=around([6, 3, 8], 46)),
        step((-40, 40), ['ph_base'], fit=around([6, 3, 8], 50)),
        step((-40, 34), fit=around([20, 4, 22], 70),
             marks=[['Motor end, rear of the car', [0, -16, 6]], ['From the car’s right side', [70, 3, 14]]]),
        step((-40, 30), ['ph_knut', 'ph_lock'], fit=around([20, 3, 26], 52)),
        step((150, 22), ['ph_jnut', 'ph_jaw'], fit=around([0, 14, 88], 60)),
        step((-50, 20), ['ph_hin1', 'ph_hin2', 'ph_hnut1', 'ph_hnut2'], fit=around([0, 8, 38], 46)),
        step((130, 20), fit=around([0, 10, 72], 104)),
    ])

CHAPTERS = [
    BRACE,
    RAIL,
    COVER,
    MOTOR_MOUNT,
    GUARD,
    BOX_ON_THE_BRACE,
    LID_AND_BOARD,
    ESC_HOLDER,
    BATTERY_FRAME,
    steering_chapter.CHAPTER,
    GEARBOX_TOP,
    attachments.SHOCK_MOUNTS,
    attachments.BUMPER,
    attachments.SHOVEL,
    attachments.PLOW,
    attachments.SPOILER,
    PHONE_STAND,
]
