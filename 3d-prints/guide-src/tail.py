# The drawings of the rear quick connect, with the step bumper and the spoiler on it, and the red LEDs of the light kit.
# In the car's axes. The socket stays on the rear gearbox. One adapter carries both, and a knob from below locks it.
from chassis import GEARBOX
from chassis import REAR
from chassis import SHOCK_MOUNT
from chassis import as_context
from drawing import CABLE_TIE
from drawing import CONTEXT
from drawing import PRINTED
from drawing import STEEL
from drawing import TPU
from drawing import around
from drawing import chapter
from drawing import labeled
from drawing import part
from drawing import shown_in
from drawing import step
from geometry import HALF_TURN_ABOUT_Z
from offroad import LED_COLLAR
from offroad import WIRE_BLACK
from offroad import WIRE_RED
from offroad import pieces_of_the_car
from spec import CAR_ORIGIN

LED_RED = '#ff3b30'
ON_REAR_FACE = (0, -157, 15)            # the mirror of the front accessories' place
KNOB_AT = (0, -166, -10)
SPOILER_ON_ADAPTER = (0, -176.35, 50)
KEY_AT = (40, -217.5, 21)               # its tip, in the head of a bumper screw
LAMPS_X = (-75, -57, 57, 75)
LIGHT_TO_REAR = [[1, 0, 0], [0, 0, -1], [0, 1, 0]]
FROM_ABOVE = (0, 0, 62)
FROM_BELOW = (0, 0, -45)

(PRINT, INSERTS, HAND_SCREW, SOCKET_ON, SPOILER_ON, LEDS, HOOKS, BUMPER_ON, SLIDE_ON, LOCK, TO_FRONT_OF_CAR) = range(11)


def _at_the_rear(mesh, color, place=ON_REAR_FACE):
    return part(mesh, color, place, turn=HALF_TURN_ABOUT_Z)


SOCKET = _at_the_rear('rear_socket', PRINTED)
ADAPTER = _at_the_rear('rear_adapter', PRINTED)
BUMPER = _at_the_rear('rear_bumper', TPU)
KNOB = _at_the_rear('rear_knob', PRINTED, KNOB_AT)
SPOILER = part('spoiler', PRINTED, SPOILER_ON_ADAPTER)
LIGHTS = [part(mesh, color, (x, -213.5, 21), turn=LIGHT_TO_REAR) for x in LAMPS_X
          for mesh, color in (('led_lens', LED_RED), ('led_collar', LED_COLLAR))]
WIRES_IN_BUMPER = [_at_the_rear('rear_wires_bumper_' + mesh, color)
                   for mesh, color in (('red', WIRE_RED), ('black', WIRE_BLACK), ('sleeves', WIRE_BLACK))]
WIRES_ON_CAR = [_at_the_rear('rear_wires_car_red', WIRE_RED), _at_the_rear('rear_wires_car_black', WIRE_BLACK)]
TIES = [_at_the_rear('rear_tie_1', CABLE_TIE), _at_the_rear('rear_tie_2', CABLE_TIE)]
LAID_OUT = [_at_the_rear('rear_adapter', PRINTED, (-34, -157, 80)), _at_the_rear('rear_socket', PRINTED, (62, -157, 78)),
            _at_the_rear('rear_knob', PRINTED, (62, -166, 100))]
TAIL_OF_CAR = as_context(GEARBOX[REAR] + [SHOCK_MOUNT[REAR]])
ON_THE_ADAPTER = [ADAPTER, SPOILER, BUMPER] + LIGHTS


def _gray(a_part):
    return dict(a_part, c=CONTEXT)


SCREWS_IN_ADAPTER = ['tl_spw', 'tl_sps', 'tl_buw', 'tl_bus']

CHAPTER = chapter(
    'tail', 'Quick Connect: Rear Bumper',
    hidden=['spoiler'],
    parts=[
        *shown_in([BUMPER], [PRINT], apart=(0, -40, 0)),
        *shown_in(LAID_OUT, [PRINT]),
        *shown_in([ADAPTER], [INSERTS]),
        *shown_in([KNOB], [HAND_SCREW]),
        *shown_in(TAIL_OF_CAR, [SOCKET_ON, SLIDE_ON, LOCK, TO_FRONT_OF_CAR]),
        *shown_in([SOCKET], [SOCKET_ON], apart=(0, -40, 0)),
        *shown_in([ADAPTER], [SPOILER_ON]),
        *shown_in([SPOILER], [SPOILER_ON], apart=(0, -60, 0)),
        *shown_in([BUMPER], [LEDS, HOOKS]),
        *shown_in(LIGHTS, [LEDS], apart=(0, 34, 0), label='red LED'),
        *shown_in(LIGHTS, [HOOKS]),
        *shown_in(WIRES_IN_BUMPER, [HOOKS], apart=(0, 26, 0), label='wires'),
        *shown_in([_gray(ADAPTER), _gray(SPOILER)], [BUMPER_ON]),
        *shown_in([BUMPER] + LIGHTS, [BUMPER_ON], apart=(0, -46, 0)),
        labeled(part('x_key', STEEL, KEY_AT, turn=HALF_TURN_ABOUT_Z, apart=(0, -106, 0), steps=[BUMPER_ON]), '3 mm hex key'),
        *shown_in([SOCKET], [SLIDE_ON], None, 'socket on the car'),
        *shown_in([SOCKET], [LOCK, TO_FRONT_OF_CAR]),
        *shown_in(ON_THE_ADAPTER[:1], [SLIDE_ON], FROM_ABOVE, 'adapter'),
        *shown_in(ON_THE_ADAPTER[1:2], [SLIDE_ON], FROM_ABOVE, 'spoiler'),
        *shown_in(ON_THE_ADAPTER[2:], [SLIDE_ON], FROM_ABOVE, 'bumper'),
        *shown_in(ON_THE_ADAPTER, [LOCK]),
        *shown_in([KNOB, part('s_m3x20', STEEL, (0, -166, 15))], [LOCK], FROM_BELOW, 'knob'),
        *shown_in([ADAPTER, BUMPER, KNOB] + LIGHTS + WIRES_IN_BUMPER, [TO_FRONT_OF_CAR]),
        *shown_in(WIRES_ON_CAR, [TO_FRONT_OF_CAR], (0, 0, 30), 'wires'),
        *shown_in(TIES[:1], [TO_FRONT_OF_CAR], (0, 0, 50), 'cable tie, motor end'),
        *shown_in(TIES[1:], [TO_FRONT_OF_CAR], (0, 0, 50), 'cable tie, middle'),
        *shown_in(pieces_of_the_car(['brace'], CAR_ORIGIN), [TO_FRONT_OF_CAR]),
    ],
    steps=[
        step((-32, 24), fit=around([0, -195, 40], 140)),
        step((-32, 34), ['tl_ains', 'tl_anut'], fit=around([0, -185, 18], 66), old=[]),
        step((-32, 22), ['tl_hnut', 'tl_hand'], fit=around([0, -166, 8], 34), old=[]),
        step((-32, 24), ['tl_wash', 'tl_scr'], fit=around([0, -160, 14], 62), old=[]),
        step((-30, 18), ['tl_spw', 'tl_sps'], fit=around([0, -190, 50], 105), old=[]),
        step((148, 28), fit=around([0, -210, 15], 118), old=[]),
        step((148, 28), fit=around([0, -210, 15], 112), old=[]),
        step((-32, 22), ['tl_buw', 'tl_bus'], fit=around([0, -205, 40], 130), old=[]),
        step((-20, -20), fit=around([0, -180, 45], 110), old=[], rides=(SCREWS_IN_ADAPTER, FROM_ABOVE)),
        step((-38, -18), fit=around([0, -180, 10], 115), old=SCREWS_IN_ADAPTER),
        step((-120, 48), fit=around([0, -60, 40], 205), old=[]),
    ])
