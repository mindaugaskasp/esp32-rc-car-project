# The drawings of the guide's chapters, in the order the car is built: each chapter's pieces and, for every step,
# the camera, what the picture frames and the hardware that goes in. texts.py has the words, step for step.
import attachments
import chassis_chapters
import geargap
import metal_links
import offroad
import phone
import quick_connect
import steering_chapter
import tail
from chassis import BOTTOM_PLATE
from chassis import CLAMP_BARS
from chassis import FRONT
from chassis import GEARBOX
from chassis import REAR
from chassis import as_context
from drawing import ANTENNA_BLACK
from drawing import ANTENNA_JACK_BRASS
from drawing import BOARD
from drawing import BOX
from drawing import CABLE_TIE
from drawing import CONTEXT
from drawing import ESC_BLACK
from drawing import FOAM
from drawing import LID
from drawing import MOTOR
from drawing import PINION
from drawing import PRINTED
from drawing import SPUR
from drawing import around
from drawing import chapter
from drawing import labeled
from drawing import part
from drawing import shown_in
from drawing import step
from drivetrain import CENTER_ROD
from drivetrain import COUPLERS
from drivetrain import FRONT_INPUT_SHAFT
from drivetrain import REAR_INPUT_SHAFT
from drivetrain import axle_pin
from drivetrain import wheel
from geometry import Y_DOWN_Z_TO_FRONT
from geometry import add
from geometry import negated
from shaftline import COUPLER_LENGTH_MM
from spec import ANTENNA
from spec import ANTENNA_JACK
from spec import ANTENNA_NUT
from spec import BATTERY_FRAME_ON_RAIL
from spec import BOARD_IN_BOX
from spec import BOX_ON_BRACE
from spec import CAR_ORIGIN
from spec import ESC_HOLDER_ON_BRACE
from spec import ESC_IN_HOLDER
from spec import HUB_Y
from spec import KNOB_IN_STAND
from spec import LEFT
from spec import MOTOR_IN_MOUNT
from spec import MOTOR_MOUNT_ON_CAR
from spec import PHONE_HINGE
from spec import PHONE_IN_STAND
from spec import PHONE_JAW_IN_STAND
from spec import PHONE_STAND_ON_BRACE
from spec import REAR_AXLE_Y
from spec import RIGHT
from spec import SPUR_ON_CAR
from steering import BOTH_HUBS
from steering import STEERING_BASE



def _faint_bottom_plate(steps, seen_from=(0, 0, 0)):
    return [dict(half, t=list(negated(seen_from)), g=1, steps=steps) for half in BOTTOM_PLATE]


# from the big gear on the rear gearbox's shaft to the front gearbox's, over the floor of the steering base
# the couplers wait on the rod, clear of its ends, until it lies between the shafts
ROD_DROPS, ROD_LIES, COUPLERS_SLIDE, COUPLERS_ON, SHAFT_STEP_ENDS = .8, 2.4, 2.9, 4.4, 5.6
ROD_COMES_DOWN = [[0, [0, 0, 40]], [ROD_DROPS, [0, 0, 40]], [ROD_LIES, [0, 0, 0]]]


def _coupler_slides_out(toward_middle):
    back = toward_middle * (COUPLER_LENGTH_MM / 2 + 2)
    return [[0, [0, back, 40]], [ROD_DROPS, [0, back, 40]], [ROD_LIES, [0, back, 0]], [COUPLERS_SLIDE, [0, back, 0]],
            [COUPLERS_ON, [0, 0, 0]]]


CENTER_SHAFT = chapter(
    'shaft', 'Steering base and shaft',
    parts=[
        *shown_in([STEERING_BASE], [0], label='steering base'),
        *shown_in([STEERING_BASE], [1], (0, 0, 40), 'steering base'),
        *shown_in(as_context([STEERING_BASE]), [3]),
        *shown_in(as_context(GEARBOX[REAR]), [2, 3]),
        *shown_in(as_context(GEARBOX[FRONT]), [3]),
        dict(REAR_INPUT_SHAFT, steps=[2, 3]),
        dict(FRONT_INPUT_SHAFT, steps=[3]),
        labeled(part('spur', SPUR, SPUR_ON_CAR, turn=Y_DOWN_Z_TO_FRONT, apart=(0, 42, 0), steps=[2]), 'big gear'),
        part('spur', SPUR, SPUR_ON_CAR, turn=Y_DOWN_Z_TO_FRONT, steps=[3]),
        labeled(dict(CENTER_ROD, steps=[3], tk=dict(d=ROD_COMES_DOWN)), 'rod, 5 mm'),
        *[labeled(dict(coupler, steps=[3], tk=dict(d=_coupler_slides_out(toward_middle))), 'coupler')
          for coupler, toward_middle in zip(COUPLERS, (1, -1))],
    ],
    steps=[
        step((-62, -34), ['sb_ins4', 'sb_ins3'], fit=around([0, 98, 8], 66), alone=True),
        step((-48, -26), ['sb_m4', 'sb_m3'], fit=around([0, 98, 10], 74), rides=(['sb_ins4', 'sb_ins3'], (0, 0, 40))),
        step((52, 26), fit=around([0, -92, 26], 62), old=[]),
        step((-52, 32), fit=around([0, 13, 34], 156), play=dict(len=SHAFT_STEP_ENDS, caps=[
            [0, 'Slide both couplers onto the rod'],
            [ROD_DROPS, 'Hold it between the two gearboxes’ shafts'],
            [COUPLERS_SLIDE, 'Slide each coupler halfway onto its shaft'],
            [COUPLERS_ON, 'Tighten both couplers'],
        ])),
    ])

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
        *_faint_bottom_plate(steps=[3]),
    ],
    steps=[
        step((172, -38), ['ra_ins_low'], alone=True),
        step((-140, 38), ['ra_ins_top'], alone=True),
        step((-112, -20), ['ra_nut', 'ra_post'], fit=around([-41.5, -70, 8], 52), alone=True),
        step((172, -22), ['ra_edge', 'ra_floor']),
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
        *_faint_bottom_plate(steps=[3], seen_from=MOTOR_MOUNT_ON_CAR),
        *[dict(bar, t=list(add(bar['t'], negated(MOTOR_MOUNT_ON_CAR))), steps=[3], ex=[0, 0, -16], lab=label)
          for bar, label in zip(CLAMP_BARS, ('clamp bar with the recess', 'clamp bar with the notch'))],
    ],
    steps=[
        step((-128, 34), ['mo_nut_rear', 'mo_nut_side', 'mo_nut_low'], alone=True),
        step((-118, 20), ['mo_face'], alone=True),
        step((-38, 28), ['mo_clamp'], alone=True),
        step((-60, -30), ['mo_slot16', 'mo_slot12', 'mo_wash'], fit=around([0, -60, -14], 66)),
    ])

# last, so that nothing it covers has to be reached past it
SIDE_GUARDS = chapter(
    'guard', 'Side guards',
    marks=[['Motor end', [66, -75, 8]], ['Steering end', [74, 73, 8]]],
    parts=[
        part('guard', PRINTED, steps=[0, 1, 2]),
        *_faint_bottom_plate(steps=[2]),
        part('guard', PRINTED, faint=1, steps=[3]),
        part('mount', CONTEXT, MOTOR_MOUNT_ON_CAR, steps=[3]),
        *geargap.adjuster_parts(steps=[3]),
        part('cover', PRINTED, steps=[4]),
        part('rail', CONTEXT, faint=1, steps=[4]),
    ],
    steps=[
        step((165, 68), ['gu_nut']),
        step((-55, 34), ['gu_adjnut', 'gu_adj'], fit=around([70, -56, 10], 44)),
        step((-40, -30), ['gu_edge', 'gu_floor']),
        geargap.ADJUSTER_STEP,
        step((-155, 22), ['ra_cover'], old=[],
             marks=[['Motor end', [-78, -68, 0]], ['Steering end', [-78, 69, 0]]]),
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

ANTENNA_NUT_TURN = [[0, 0, -1], [0, 1, 0], [1, 0, 0]]
WHOLE_ANTENNA = [part('antenna_nut', ANTENNA_BLACK, ANTENNA), part('antenna', ANTENNA_BLACK, ANTENNA)]

# the board goes in once the lid's antenna lead is there, so that step belongs to the lid's chapter
LID_AND_BOARD = chapter(
    'lid', 'Box lid and antenna nut',
    at=BOX_ON_BRACE,
    parts=[
        part('lid', LID, steps=[0, 1, 2, 4, 5]),
        part('jack', ANTENNA_JACK_BRASS, ANTENNA_JACK, steps=[0], apart=(24, 0, -20)),
        part('jack', ANTENNA_JACK_BRASS, ANTENNA_JACK, steps=[1, 2, 4, 5]),
        part('nut', LID, ANTENNA_NUT, turn=ANTENNA_NUT_TURN, steps=[1], apart=(-18, 0, 0)),
        part('nut', LID, ANTENNA_NUT, turn=ANTENNA_NUT_TURN, steps=[2, 4, 5]),
        part('foam', FOAM, steps=[2], apart=(0, 0, -14)),
        part('foam', FOAM, steps=[4, 5]),
        *shown_in(WHOLE_ANTENNA, [4], apart=(-40, 0, 0)),
        part('antenna_nut', ANTENNA_BLACK, ANTENNA, steps=[5]),
        # it starts lying back and swings up
        *shown_in(WHOLE_ANTENNA[1:], [5], swing=[list(ANTENNA), [1, 0, 0], 90]),
        part('base', CONTEXT, faint=1, steps=[4]),
        part('base', BOX, steps=[5]),
        part('base', BOX, steps=[3]),
        part('board', BOARD, BOARD_IN_BOX, steps=[3], apart=(0, 0, 40)),
    ],
    steps=[
        step((-28, -40), fit=around([0, 20, 34], 60), alone=True),
        step((-150, 30), fit=around([-8, 26, 34], 50), alone=True),
        step((-70, -58), fit=around([0, 7, 34], 62), alone=True),
        step((-50, 48), fit=around([0, 7, 12], 82)),
        step((-140, 32), ['ld_scr'], fit=around([-10, 10, 50], 108)),
        step((-140, 26), fit=around([-16, 0, 60], 112)),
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

PHONE_STAND = chapter(
    'phone', 'Phone stand',
    at=PHONE_STAND_ON_BRACE,
    marks=[['Motor end, rear of the car', [0, -16, 6]], ['Films this way, to the front', [0, 75, 70]]],
    parts=[
        part('acc_rail', PRINTED),
        part('brace', CONTEXT, negated(PHONE_STAND_ON_BRACE), faint=1),
        part('phone_base', PRINTED, steps=[2], apart=(64, 0, 0)),
        part('phone_base', PRINTED, steps=[3, 4, 5, 6]),
        part('stand_knob', PRINTED, KNOB_IN_STAND, steps=[3], apart=(0, 0, 26)),
        part('stand_knob', PRINTED, KNOB_IN_STAND, steps=[4, 5, 6]),
        part('phone_holder', PRINTED, PHONE_HINGE, steps=[4, 5, 6]),
        part('phone_jaw', PRINTED, PHONE_JAW_IN_STAND, steps=[4], apart=(0, 30, 0)),
        part('phone_jaw', PRINTED, PHONE_JAW_IN_STAND, steps=[5]),
        part('phone_jaw', PRINTED, PHONE_JAW_IN_STAND, steps=[6], apart=(0, 0, 34)),
        *[labeled(piece, 'screen, facing back' if piece['m'] == phone.SCREEN else None)
          for piece in phone.phone(PHONE_IN_STAND, steps=[6], apart=(0, -50, 17))],
    ],
    steps=[
        step((-40, 40), ['ph_ins'], fit=around([6, 3, 8], 46)),
        step((-40, 40), ['ph_base'], fit=around([6, 3, 8], 50)),
        step((-40, 34), fit=around([20, 4, 22], 70),
             marks=[['Motor end, rear of the car', [0, -16, 6]], ['From the car’s right side', [70, 3, 14]]]),
        step((-40, 30), ['ph_knut', 'ph_lock'], fit=around([20, 3, 26], 52)),
        step((150, 22), ['ph_jnut', 'ph_jaw'], fit=around([0, 14, 88], 60)),
        step((-50, 20), ['ph_hin1', 'ph_hin2', 'ph_hnut1', 'ph_hnut2'], fit=around([0, 8, 38], 46)),
        step((-58, 22), fit=around([0, 0, 72], 108), marks=[['Motor end, rear of the car', [0, -16, 6]]]),
    ])

# ---- the wheels, each on an axle that a pin locks in its hub
ALL_HUBS = BOTH_HUBS + chassis_chapters.REAR_HUB_SET[RIGHT] + chassis_chapters.REAR_HUB_SET[LEFT]
WHEEL_CORNERS = [(side, axle_y) for side in (RIGHT, LEFT) for axle_y in (HUB_Y, REAR_AXLE_Y)]


def _on_every_axle(piece_at, steps, out, label, labeled_corner):
    """The same piece on all four wheel axles. out: how far it stands off, sideways and to the front."""
    sideways, to_front = out
    return [labeled(dict(piece_at(*corner), g=0, steps=steps, ex=[corner[0] * sideways, to_front, 0]),
                    label if corner == labeled_corner else None)
            for corner in WHEEL_CORNERS]


def _of_wheel(number):
    return lambda side, axle_y: wheel(side, axle_y)[number]


TIRE_OF_WHEEL, RIM_OF_WHEEL, HEX_OF_WHEEL, NUT_OF_WHEEL = (_of_wheel(number) for number in range(4))
REAR_RIGHT, FRONT_RIGHT = (RIGHT, REAR_AXLE_Y), (RIGHT, HUB_Y)
AT_REAR_RIGHT_AXLE = around([110, REAR_AXLE_Y, 0], 38)
REAR_RIGHT_AXLE = next(piece for piece in chassis_chapters.REAR_HUB_SET[RIGHT] if piece['m'] == 'sx_axle')
OTHER_HUB_PIECES = [piece for piece in ALL_HUBS if piece is not REAR_RIGHT_AXLE]

WHEELS = chapter(
    'wheels', 'Wheels',
    parts=(shown_in(OTHER_HUB_PIECES, [0, 1, 2, 3])
           + shown_in([REAR_RIGHT_AXLE], [0], None, 'wheel axle') + shown_in([REAR_RIGHT_AXLE], [1, 2, 3])
           + _on_every_axle(axle_pin, [0], (0, 26), 'pin', REAR_RIGHT)
           + _on_every_axle(axle_pin, [1, 2, 3], (0, 0), None, None)
           + _on_every_axle(HEX_OF_WHEEL, [1], (24, 0), 'hex adapter', REAR_RIGHT)
           + _on_every_axle(HEX_OF_WHEEL, [2, 3], (0, 0), None, None)
           + _on_every_axle(TIRE_OF_WHEEL, [2], (90, 0), 'wheel', FRONT_RIGHT)
           + _on_every_axle(RIM_OF_WHEEL, [2], (90, 0), None, None)
           + _on_every_axle(TIRE_OF_WHEEL, [3], (0, 0), None, None)
           + _on_every_axle(RIM_OF_WHEEL, [3], (0, 0), None, None)
           + _on_every_axle(NUT_OF_WHEEL, [3], (30, 0), 'wheel nut', REAR_RIGHT)),
    steps=[
        step((38, 24), fit=AT_REAR_RIGHT_AXLE),
        step((-28, 24), fit=AT_REAR_RIGHT_AXLE),
        step((-42, 26), fit=around([0, 13, 0], 256)),
        step((-52, 24), fit=around([128, REAR_AXLE_Y, 0], 46)),
    ])

# the ones the car needs first: the step list keeps the optional ones in a section of their own
CHAPTERS = [
    chassis_chapters.BOTTOM_PLATE,
    chassis_chapters.GEARBOXES,
    chassis_chapters.ARMS,
    chassis_chapters.SHOCKS,
    CENTER_SHAFT,
    steering_chapter.STEERING,
    MOTOR_MOUNT,
    geargap.CHAPTER,
    RAIL,
    BRACE,
    ESC_HOLDER,
    BOX_ON_THE_BRACE,
    LID_AND_BOARD,
    BATTERY_FRAME,
    WHEELS,
    steering_chapter.SERVO_LINK_CHAPTER,
    SIDE_GUARDS,
    metal_links.CHAPTER,
    quick_connect.CHAPTER,
    attachments.BUMPER,
    offroad.CHAPTER,
    attachments.SHOVEL,
    attachments.PLOW,
    attachments.SPOILER,
    tail.CHAPTER,
    PHONE_STAND,
    quick_connect.WALL_CHAPTER,
]
