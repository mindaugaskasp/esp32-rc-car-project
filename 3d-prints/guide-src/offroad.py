# The drawings of the off-road front bumper: a TPU body, a tube guard and a cable clip, with the LEDs and wires of a light kit.
# Drawn from its own place like the other front accessories, see quick_connect.py.
import car
from attachments import HEX_KEY_X
from attachments import HEX_KEY_Y
from attachments import HEX_KEY_Z
from attachments import WORN_IN_FRONT
from chassis import FRONT
from chassis import GEARBOX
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
from geometry import add
from geometry import negated
from moving import fitted_hardware
from quick_connect import AROUND_THE_SOCKET
from quick_connect import FROM_LOW_AT_THE_SIDE
from quick_connect import ON_ADAPTER
from quick_connect import SLIDES_DOWN_FROM
from quick_connect import adapter
from quick_connect import in_accessory_axes
from quick_connect import slid_on
from screw_ring import hung_from
from screw_ring import ring_parts
from screw_ring import ring_step
from spec import BUMPER_ON_CAR

LED_LENS = '#f6e8a6'
LED_COLLAR = '#eef0ee'
WIRE_RED = '#d6281f'
WIRE_BLACK = '#1b1c1e'

GUARD_ON_BUMPER = (0, 256.75, 43)
CLIP_ON_CAR = (0, 173.25, 50)           # on the front shock mount

# each lamp's collar front, and the turn that points its light forward, 7 degrees out and 4 down. The left lamps mirror the right ones
RIGHT_LAMPS = [(74.093, 240.874, 28.698), (92.016, 234.567, 28.698)]
RIGHT_TURN = [[-0.991706, 0.008966, 0.128215], [0.128528, 0.069178, 0.98929], [0, 0.997564, -0.069756]]
LEFT_TURN = [[-0.991706, -0.008966, -0.128215], [-0.128528, 0.069178, 0.98929], [0, 0.997564, -0.069756]]
LAMPS = [(place, RIGHT_TURN) for place in RIGHT_LAMPS] + [((-x, y, z), LEFT_TURN) for x, y, z in RIGHT_LAMPS]

(PRINT, INSERTS, HANG_SCREWS, RING, BEND, FIT_GUARD, BOLT, LEDS, HOOKS, SLIDE_ON, CLIP, TO_BOX) = range(12)

BODY = part('offroad_bumper', TPU, BUMPER_ON_CAR)
GUARD = part('grille_guard_fitted', PRINTED, GUARD_ON_BUMPER)
FLAT_GUARD = part('grille_guard', PRINTED, GUARD_ON_BUMPER)
BUMPER = [BODY, GUARD]
LIGHTS = [part(mesh, color, place, turn=turn) for place, turn in LAMPS
          for mesh, color in (('led_lens', LED_LENS), ('led_collar', LED_COLLAR))]
WIRES_IN_BUMPER = [part('wires_bumper_' + mesh, color, BUMPER_ON_CAR)
                   for mesh, color in (('red', WIRE_RED), ('black', WIRE_BLACK), ('sleeves', WIRE_BLACK))]
CLIP_PART = in_accessory_axes([part('cable_clip', PRINTED, CLIP_ON_CAR)])
WIRES_ON_CAR = [part('wires_car_red', WIRE_RED, BUMPER_ON_CAR), part('wires_car_black', WIRE_BLACK, BUMPER_ON_CAR)]
JOINT = [part('led_joint', WIRE_BLACK, BUMPER_ON_CAR)]
JOINT_TIE = [part('led_tie', CABLE_TIE, BUMPER_ON_CAR)]
FRONT_OF_CAR = in_accessory_axes(as_context(GEARBOX[FRONT] + [SHOCK_MOUNT[FRONT]]))


def pieces_of_the_car(meshes, chapter_at):
    """Pieces of the finished car, gray, in the axes of a chapter that sits at this place."""
    from_page = negated(chapter_at)
    return [part(piece['m'], CONTEXT, add(piece['t'], from_page), turn=piece['r'])
            for piece in car.every_part() if piece['m'] in meshes]


GUARD_SCREWS = ['or_gwash', 'or_gscr', 'or_gnut']
SCREWS_IN_BUMPER = ['or_wash', 'or_scr'] + GUARD_SCREWS

CHAPTER = chapter(
    'offroad', 'Quick Connect: Off-Road Front Bumper',
    at=ON_ADAPTER,
    hidden=WORN_IN_FRONT,
    parts=[
        part('offroad_bumper', TPU, BUMPER_ON_CAR, steps=[PRINT, HANG_SCREWS]),
        *ring_parts(RING, TPU),
        part('grille_guard', PRINTED, add(GUARD_ON_BUMPER, (0, 0, 45)), steps=[PRINT]),
        *adapter([INSERTS]),
        labeled(dict(FLAT_GUARD, g=1, steps=[BEND]), 'as printed'),
        labeled(dict(GUARD, steps=[BEND]), 'bent back'),
        *shown_in([BODY], [FIT_GUARD]),
        *shown_in([GUARD], [FIT_GUARD], apart=(0, 0, 60)),
        *adapter([BOLT], CONTEXT),
        *shown_in(BUMPER, [BOLT], apart=(0, 46, 0)),
        *fitted_hardware(['or_wash', 'or_scr'], [BOLT], apart=hung_from(46)),
        labeled(part('x_key', STEEL, (HEX_KEY_X, HEX_KEY_Y, HEX_KEY_Z), apart=(0, 106, 0), steps=[BOLT]), '3 mm hex key'),
        *shown_in(BUMPER, [LEDS, HOOKS]),
        *shown_in(LIGHTS, [LEDS], apart=(0, 0, -32), label='LED'),
        *shown_in(LIGHTS, [HOOKS]),
        *shown_in(WIRES_IN_BUMPER[:2], [HOOKS], apart=(0, 0, -24), label='wires'),
        *shown_in(WIRES_IN_BUMPER[2:], [HOOKS], apart=(0, 0, -24), label='black sleeves'),
        *slid_on(SLIDE_ON, BUMPER + LIGHTS, 'bumper'),
        *adapter([CLIP, TO_BOX], CONTEXT),
        *shown_in(BUMPER + LIGHTS + WIRES_IN_BUMPER + FRONT_OF_CAR, [CLIP, TO_BOX]),
        *shown_in(CLIP_PART, [CLIP], apart=(0, 0, 45), label='cable clip'),
        *shown_in(CLIP_PART, [TO_BOX]),
        *shown_in(WIRES_ON_CAR, [CLIP, TO_BOX]),
        *shown_in(JOINT, [TO_BOX], apart=(0, 0, 25), label='joint'),
        *shown_in(JOINT_TIE, [TO_BOX], apart=(0, 0, 45), label='cable tie'),
        *shown_in(pieces_of_the_car(['brace', 'base'], ON_ADAPTER), [TO_BOX]),
    ],
    steps=[
        step((150, 32), fit=around([0, 225, 45], 176)),
        step((52, 34), ['or_ains'], fit=around([0, 176, 15], 50), old=[]),
        step((40, -42), ['or_wash_hung', 'or_scr_hung'], fit=around([0, 200, 12], 62), old=[]),
        ring_step(['or_wash', 'or_scr']),
        step((155, 58), fit=around([0, 240, 60], 160), old=[]),
        step((150, 30), ['or_gwash', 'or_gscr', 'or_gnut'], fit=around([0, 235, 45], 150), old=[]),
        step((150, 26), fit=around([0, 235, 35], 180), old=[], rides=(GUARD_SCREWS, (0, 46, 0))),
        step((32, -48), fit=around([0, 235, 20], 125), old=['or_wash', 'or_scr', 'or_gnut']),
        step((32, -48), fit=around([-30, 225, 20], 110), old=['or_wash', 'or_scr', 'or_gnut']),
        step(FROM_LOW_AT_THE_SIDE, fit=AROUND_THE_SOCKET, old=[], rides=(SCREWS_IN_BUMPER, SLIDES_DOWN_FROM)),
        step((-140, 38), fit=around([0, 165, 60], 80), old=['or_gwash', 'or_gscr']),
        step((-120, 45), fit=around([0, 125, 60], 95), old=['or_gwash', 'or_gscr']),
    ])
