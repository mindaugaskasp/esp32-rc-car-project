# The drawings of the guide's chapters, in the order the car is built: each chapter's pieces and, for every step,
# the camera, what the picture frames and the hardware that goes in. texts.py has the words, step for step.
from math import radians

import attachments
import board_wiring
import chassis_chapters
import geargap
import metal_links
import motor_mount
import offroad
import phone
import plow
import quick_connect
import side_guards
import steering_chapter
import tail
from chassis import BOTTOM_PLATE
from chassis import FRONT
from chassis import GEARBOX
from chassis import REAR
from chassis import as_context
from chassis import faint_bottom_plate
from drawing import ANTENNA_BLACK
from drawing import ANTENNA_JACK_BRASS
from drawing import BATTERY
from drawing import BOARD
from drawing import BOX
from drawing import CABLE_TIE
from drawing import CONTEXT
from drawing import ESC_BLACK
from drawing import FOAM
from drawing import LID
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
from geometry import turn_about_x
from moving import played
from picture_aids import measure
from picture_aids import named
from shaftline import COUPLER_LENGTH_MM
from shaftline import ROD_LENGTH_MM
from shaftline import ROD_REAR_END_Y
from shaftline import SHAFT_HEIGHT_MM
from spec import ANTENNA
from spec import ANTENNA_JACK
from spec import ANTENNA_NUT
from spec import BATTERY_FRAME_ON_RAIL
from spec import BATTERY_IN_RAIL
from spec import BOARD_IN_BOX
from spec import BOX_ON_BRACE
from spec import CAR_ORIGIN
from spec import ESC_HOLDER_ON_BRACE
from spec import ESC_IN_HOLDER
from spec import HUB_Y
from spec import KNOB_IN_STAND
from spec import LEFT
from spec import PHONE_HINGE
from spec import PHONE_IN_STAND
from spec import PHONE_JAW_IN_STAND
from spec import PHONE_STAND_ON_BRACE
from spec import REAR_AXLE_Y
from spec import RIGHT
from spec import SPUR_ON_CAR
from steering import BOTH_HUBS
from steering import STEERING_BASE


# from the big gear on the rear gearbox's shaft to the front gearbox's, over the floor of the steering base
# the couplers wait on the rod, clear of its ends, until it lies between the shafts
ROD_DROPS, ROD_LIES, COUPLERS_SLIDE, COUPLERS_ON, SHAFT_STEP_ENDS = .8, 2.4, 2.9, 4.4, 5.6
ROD_COMES_DOWN = [[0, [0, 0, 40]], [ROD_DROPS, [0, 0, 40]], [ROD_LIES, [0, 0, 0]]]


def _coupler_slides_out(toward_middle):
    back = toward_middle * (COUPLER_LENGTH_MM / 2 + 2)
    return [[0, [0, back, 40]], [ROD_DROPS, [0, back, 40]], [ROD_LIES, [0, back, 0]], [COUPLERS_SLIDE, [0, back, 0]],
            [COUPLERS_ON, [0, 0, 0]]]


# the rod is as long as the gap between the shafts, because each coupler sits half on its shaft
ROD_SHOWN, ROD_TRIED, ROD_IN_THE_GAP, ROD_CUT_ENDS = 3, 5.4, 6.8, 8.4
MEASURED_ABOVE_SHAFT = 16


def _rod_is_cut(number):
    start, end = [(0, y, SHAFT_HEIGHT_MM + MEASURED_ABOVE_SHAFT) for y in (ROD_REAR_END_Y, ROD_REAR_END_Y + ROD_LENGTH_MM)]
    waits = [0, 0, 2 * MEASURED_ABOVE_SHAFT]
    return [measure('line_rod', start, end, '176 mm here', [number]),
            played(labeled(dict(CENTER_ROD, steps=[number]), 'rod, 5 mm'), on=[[ROD_SHOWN, ROD_CUT_ENDS + 1]],
                   d=[[ROD_SHOWN, waits], [ROD_TRIED, waits], [ROD_IN_THE_GAP, [0, 0, 0]]])]


CENTER_SHAFT = chapter(
    'shaft', 'Steering base and shaft',
    parts=[
        *shown_in([STEERING_BASE], [0], label='steering base'),
        *shown_in([STEERING_BASE], [1], (0, 0, 40), 'steering base'),
        *shown_in(as_context([STEERING_BASE]), [3, 4]),
        *shown_in(as_context(GEARBOX[REAR]), [2, 3, 4]),
        *shown_in(as_context(GEARBOX[FRONT]), [3, 4]),
        dict(REAR_INPUT_SHAFT, steps=[2, 3, 4]),
        dict(FRONT_INPUT_SHAFT, steps=[3, 4]),
        *_rod_is_cut(3),
        labeled(part('spur', SPUR, SPUR_ON_CAR, turn=Y_DOWN_Z_TO_FRONT, apart=(0, 42, 0), steps=[2]), 'big gear'),
        part('spur', SPUR, SPUR_ON_CAR, turn=Y_DOWN_Z_TO_FRONT, steps=[3, 4]),
        labeled(dict(CENTER_ROD, steps=[4], tk=dict(d=ROD_COMES_DOWN)), 'rod, 5 mm'),
        *[labeled(dict(coupler, steps=[4], tk=dict(d=_coupler_slides_out(toward_middle))), 'coupler')
          for coupler, toward_middle in zip(COUPLERS, (1, -1))],
    ],
    steps=[
        step((-62, -34), ['sb_ins4', 'sb_ins3'], fit=around([0, 98, 8], 66), alone=True),
        step((-48, -26), ['sb_m4', 'sb_m3'], fit=around([0, 98, 10], 74), rides=(['sb_ins4', 'sb_ins3'], (0, 0, 40))),
        step((52, 26), fit=around([0, -92, 26], 62), old=[]),
        step((-20, 26), fit=around([0, 14, 34], 134), play=dict(len=ROD_CUT_ENDS, caps=[
            [0, 'Measure from one shaft’s end to the other'],
            [ROD_SHOWN, 'Cut the rod to that length'],
            [ROD_TRIED, 'It should just fit between the shafts'],
        ])),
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
        *faint_bottom_plate(steps=[3]),
    ],
    steps=[
        step((172, -38), ['ra_ins_low'], alone=True),
        step((-140, 38), ['ra_ins_top'], alone=True),
        step((-112, -20), ['ra_nut', 'ra_post'], fit=around([-41.5, -70, 8], 52), alone=True),
        step((172, -22), ['ra_edge', 'ra_floor']),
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

ANTENNA_LIES_BACK = turn_about_x(radians(90))
ANTENNA_NUT_TURN = [[0, 0, -1], [0, 1, 0], [1, 0, 0]]
WHOLE_ANTENNA = [part('antenna_nut', ANTENNA_BLACK, ANTENNA), part('antenna', ANTENNA_BLACK, ANTENNA)]

# the board goes in once the lid's antenna lead is there, so that step belongs to the lid's chapter
LID_AND_BOARD = chapter(
    'lid', 'Box lid and antenna nut',
    at=BOX_ON_BRACE,
    parts=[
        part('lid', LID, steps=[0, 1, 2, 5, 6]),
        part('jack', ANTENNA_JACK_BRASS, ANTENNA_JACK, steps=[0], apart=(24, 0, -20)),
        part('jack', ANTENNA_JACK_BRASS, ANTENNA_JACK, steps=[1, 2, 5, 6]),
        part('nut', LID, ANTENNA_NUT, turn=ANTENNA_NUT_TURN, steps=[1], apart=(-18, 0, 0)),
        part('nut', LID, ANTENNA_NUT, turn=ANTENNA_NUT_TURN, steps=[2, 5, 6]),
        part('foam', FOAM, steps=[2], apart=(0, 0, -14)),
        part('foam', FOAM, steps=[5, 6]),
        *shown_in(WHOLE_ANTENNA, [5], apart=(-40, 0, 0)),
        part('antenna_nut', ANTENNA_BLACK, ANTENNA, steps=[6]),
        # it starts lying back and swings up. A pale one stays where it lay
        *shown_in(WHOLE_ANTENNA[1:], [6], label='up', swing=[list(ANTENNA), [1, 0, 0], 90]),
        labeled(dict(part('antenna', CONTEXT, ANTENNA, turn=ANTENNA_LIES_BACK, steps=[6]), pane=1), 'lying back'),
        part('base', CONTEXT, faint=1, steps=[5]),
        part('base', BOX, steps=[4, 6]),
        *board_wiring.on_the_table(3),
        labeled(part('board', BOARD, BOARD_IN_BOX, steps=[4], apart=(0, 0, 40)), 'USB ports to the motor'),
    ],
    steps=[
        step((-28, -40), fit=around([0, 20, 34], 60), alone=True),
        step((-150, 30), fit=around([-8, 26, 34], 50), alone=True),
        step((-70, -58), fit=around([0, 7, 34], 62), alone=True),
        step((-176, 26), fit=around([-8, 7, 20], 58), alone=True),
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
        part('cap', PRINTED, steps=[0, 2]),
        part('rail', CONTEXT, negated(BATTERY_FRAME_ON_RAIL), faint=1, steps=[0, 2]),
        labeled(part('cap', PRINTED, steps=[1], apart=(-30, 0, 0)), 'battery frame'),
        named('tab', (-10, 48, 3), [1], apart=(-30, 0, 0)),
        labeled(part('battery', BATTERY, add(BATTERY_IN_RAIL, negated(BATTERY_FRAME_ON_RAIL)), steps=[1]), 'battery'),
        part('rail', CONTEXT, negated(BATTERY_FRAME_ON_RAIL), steps=[1]),
        named('inner post', (-13, 30, 11), [1]),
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
    motor_mount.CHAPTER,
    geargap.CHAPTER,
    RAIL,
    BRACE,
    ESC_HOLDER,
    BOX_ON_THE_BRACE,
    LID_AND_BOARD,
    BATTERY_FRAME,
    WHEELS,
    steering_chapter.SERVO_LINK_CHAPTER,
    side_guards.CHAPTER,
    metal_links.CHAPTER,
    quick_connect.CHAPTER,
    attachments.BUMPER,
    offroad.CHAPTER,
    attachments.SHOVEL,
    plow.CHAPTER,
    attachments.SPOILER,
    tail.CHAPTER,
    PHONE_STAND,
    quick_connect.WALL_CHAPTER,
]
