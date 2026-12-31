# The drawings of the snow plow on the front quick connect. Drawn from its own place like the other front accessories, see
# quick_connect.py. It takes the bumper's place, so the bumper is not drawn in its steps.
from math import asin
from math import degrees
from math import pi
from math import radians

from attachments import WORN_IN_FRONT
from drawing import CONTEXT
from drawing import PRINTED
from drawing import TPU
from drawing import around
from drawing import chapter
from drawing import labeled
from drawing import part
from drawing import shown_in
from drawing import step
from geometry import add
from geometry import spun_about_z
from geometry import turn_about_z
from moving import fitted_hardware
from moving import played
from picture_aids import SNOW
from picture_aids import named
from quick_connect import AROUND_THE_SOCKET
from quick_connect import FROM_LOW_AT_THE_SIDE
from quick_connect import ON_ADAPTER
from quick_connect import SLIDES_DOWN_FROM
from quick_connect import adapter
from quick_connect import slid_on
from screw_ring import hung_from
from screw_ring import ring_parts
from screw_ring import ring_step
from spec import BUMPER_ON_CAR
from spec import DOWN
from spec import PLOW_HINGE

# The blade turns about an upright line through the middle of its edge
PLOW_PIVOT = (0, 331.6, 0)
BLADE_HALVES = ((-172.5, 331.6, -65.8), (0, 331.6, -65.8))
BLADE_FACES_ASIDE_DEGREES = -25
STRIP_IN_ITS_SLOT = [[1, 0, 0], [0, -0.573576, -0.819152], [0, 0.819152, -0.573576]]
EARS_UP = [[1, 0, 0], [0, -1, 0], [0, 0, -1]]
SWIVEL_ON_THE_BENCH = (0, 233.6, -20)
STRIPS_START_OUT_BY = 150

BLADE_SCREWS = ['pl_ton', 'pl_tonn']
HINGE_SCREWS = ['pl_hin1', 'pl_hin2', 'pl_hnut1', 'pl_hnut2']
MOUNT_SCREWS = ['pl_wash', 'pl_scr']


def _blade(steps, apart=(0, 0, 0), strips_out_by=None):
    """Both blade halves with their edge strips. strips_out_by: the strips start out sideways, each to its own side."""
    halves = [part('plough_blade', PRINTED, place, apart=apart, steps=steps) for place in BLADE_HALVES]
    strips = [part('plough_edge', TPU, place, turn=STRIP_IN_ITS_SLOT,
                   apart=(strips_out_by * side, 0, 0) if strips_out_by else apart, steps=steps)
              for place, side in zip(BLADE_HALVES, (-1, 1))]
    return halves + strips


def _hung_blade(steps, apart=(0, 0, 0)):
    """The swivel, the push frame and the blade, hinged together."""
    return [part('plough_swivel', PRINTED, PLOW_HINGE, apart=apart, steps=steps),
            part('plough_frame', PRINTED, PLOW_HINGE, apart=apart, steps=steps),
            *_blade(steps, apart)]


# the blade's three ways to face, each with the two holes of the mount's shelf that its screws go in, as degrees about the pivot
STRAIGHT, SNOW_TO_RIGHT, SNOW_TO_LEFT = 0, BLADE_FACES_ASIDE_DEGREES, -BLADE_FACES_ASIDE_DEGREES
SWINGS = [[0, STRAIGHT], [2.4, STRAIGHT], [3.4, SNOW_TO_RIGHT], [6, SNOW_TO_RIGHT], [7.6, SNOW_TO_LEFT], [10.4, SNOW_TO_LEFT]]
SHOWN_FACING = {STRAIGHT: [0, 2.2], SNOW_TO_RIGHT: [3.5, 5.8], SNOW_TO_LEFT: [7.7, 10.5]}
FACING_CAPTIONS = [[0, 'Middle two holes: straight ahead'], [2.4, 'Two holes on the car’s left: the snow goes right'],
                   [6, 'Two holes on the car’s right: the snow goes left']]


def _swung(point, facing):
    """A point of the straight blade, once the blade is turned about the pivot."""
    return spun_about_z(point, PLOW_PIVOT, radians(facing))


def _facings(number):
    """The blade swings from one pair of holes to the next, with its two screws and the way the snow goes."""
    steps = [number]
    swinging = _hung_blade(steps) + fitted_hardware(BLADE_SCREWS + HINGE_SCREWS + ['pl_hnut', 'pl_hscr'], steps)
    pieces = [played(piece, a=SWINGS, ax=[list(PLOW_PIVOT), [0, 0, 1]]) for piece in swinging]
    for facing, span in SHOWN_FACING.items():
        for screw in fitted_hardware(['pl_ang'], steps):
            pieces.append(played(dict(screw, t=_swung(screw['t'], facing)), on=[span], hot=[span]))
    for facing, x in ((SNOW_TO_RIGHT, 92), (SNOW_TO_LEFT, -92)):
        arrow = part('snow_arrow', SNOW, (x, 398, -40), turn=turn_about_z(0 if x > 0 else pi), steps=steps)
        pieces.append(played(labeled(arrow, 'snow'), on=[SHOWN_FACING[facing]]))
    return pieces


# turning the height screw in pulls the push frame up about its hinge
TURNS_IN = 4
EDGE_UP_MM_PER_TURN = 3.5
EDGE_FROM_HINGE_MM = BLADE_HALVES[0][1] - PLOW_HINGE[1]
EDGE_UP_DEGREES = degrees(asin(TURNS_IN * EDGE_UP_MM_PER_TURN / EDGE_FROM_HINGE_MM))
RISES_FROM, RISES_TO, HEIGHT_STEP_ENDS = 2, 7, 9


def _height(number):
    steps = [number]
    rises = dict(a=[[RISES_FROM, 0], [RISES_TO, EDGE_UP_DEGREES]], ax=[list(PLOW_HINGE), [1, 0, 0]])
    frame = [piece for piece in _hung_blade(steps) if piece['m'] != 'plough_swivel']
    riding = fitted_hardware(BLADE_SCREWS + ['pl_hnut'], steps)
    screw, = fitted_hardware(['pl_hscr'], steps)
    turning = played(labeled(screw, 'height screw'), a=[[RISES_FROM, 0], [RISES_TO, 360 * TURNS_IN]],
                     ax=[screw['t'], list(DOWN)], hot=[[RISES_FROM, RISES_TO]])
    return ([part('plough_swivel', PRINTED, PLOW_HINGE, steps=steps), turning] + fitted_hardware(HINGE_SCREWS, steps)
            + [played(piece, **rises) for piece in frame + riding])


# the steps of the plow
(PLOW_PRINT, SWIVEL_INSERTS, STRIPS, BLADE_ON, HINGE, HEIGHT_SCREW, PLOW_INSERTS, PLOW_RING, PLOW_BOLT, PLOW_SLIDE_ON,
 HANG_BLADE, FACING, HEIGHT) = range(13)
SWIVEL_FROM_ABOVE = 30

# hardware stays drawn (old) only where the piece it sits in is drawn at rest in the same place
CHAPTER = chapter(
    'plow', 'Quick Connect: Snow Plow',
    at=ON_ADAPTER,
    hidden=WORN_IN_FRONT,
    parts=[
        *adapter([PLOW_PRINT, HANG_BLADE, FACING, HEIGHT], CONTEXT),
        *adapter([PLOW_INSERTS]),
        *adapter([PLOW_BOLT], CONTEXT),
        part('plough_mount', PRINTED, BUMPER_ON_CAR, steps=[PLOW_PRINT, HANG_BLADE, FACING, HEIGHT]),
        part('plough_mount', PRINTED, BUMPER_ON_CAR, apart=(0, 60, 0), steps=[PLOW_BOLT]),
        *ring_parts(PLOW_RING, PRINTED),
        *slid_on(PLOW_SLIDE_ON, [part('plough_mount', PRINTED, BUMPER_ON_CAR)], 'mount'),
        part('plough_swivel', PRINTED, SWIVEL_ON_THE_BENCH, turn=EARS_UP, steps=[SWIVEL_INSERTS]),
        labeled(part('plough_swivel', PRINTED, PLOW_HINGE, apart=(0, 0, SWIVEL_FROM_ABOVE), steps=[HINGE]), 'plain side up'),
        *[named(words, add(PLOW_HINGE, place), [HINGE], apart=(0, 0, SWIVEL_FROM_ABOVE))
          for words, place in (('tab', (0, 21, 14.5)), ('ear', (-32.6, 0, -2)))],
        named('lug', add(PLOW_HINGE, (-36, -6, 5)), [HINGE]),
        *shown_in([part('plough_frame', PRINTED, PLOW_HINGE)], [BLADE_ON, HINGE]),
        *_hung_blade([PLOW_PRINT]),
        *_blade([STRIPS], strips_out_by=STRIPS_START_OUT_BY),
        *_blade([BLADE_ON], apart=(0, 45, 0)),
        *_blade([HINGE]),
        part('plough_swivel', PRINTED, PLOW_HINGE, steps=[HEIGHT_SCREW]),
        part('plough_frame', PRINTED, PLOW_HINGE, steps=[HEIGHT_SCREW]),
        named('small block', add(PLOW_HINGE, (-7, 21.5, -4)), [HEIGHT_SCREW]),
        named('swivel’s tab', add(PLOW_HINGE, (8, 22, 14.5)), [HEIGHT_SCREW]),
        *[dict(piece, g=1) for piece in _blade([HEIGHT_SCREW])],
        *_hung_blade([HANG_BLADE], apart=(0, 70, 0)),
        *_facings(FACING),
        *_height(HEIGHT),
    ],
    steps=[
        step((150, 30), fit=around([0, 285, -20], 215), old=[]),
        step((150, 42), ['pl_ins'], fit=around([0, 238, -22], 58), old=[]),
        step((-55, 26), fit=around([0, 325, -30], 330), old=[]),
        step((-55, 40), BLADE_SCREWS, fit=around([0, 300, -30], 190), old=[]),
        step((-120, 34), HINGE_SCREWS, fit=around([0, 246, -28], 74), old=BLADE_SCREWS),
        step((62, 26), ['pl_hnut', 'pl_hscr'], fit=around([0, 250, -24], 56), old=HINGE_SCREWS),
        step((52, 34), ['pl_ains'], fit=around([0, 176, 15], 50), old=[]),
        ring_step(MOUNT_SCREWS),
        step((150, 34), fit=around([0, 215, -6], 120), old=[], rides=(MOUNT_SCREWS, hung_from(60))),
        step(FROM_LOW_AT_THE_SIDE, fit=AROUND_THE_SOCKET, old=[], rides=(MOUNT_SCREWS, SLIDES_DOWN_FROM)),
        step((150, 44), ['pl_ang'], fit=around([0, 270, -25], 215), old=MOUNT_SCREWS),
        step((-90, 76), fit=around([0, 300, -25], 196), old=MOUNT_SCREWS, play=dict(len=10.5, caps=FACING_CAPTIONS)),
        step((180, 8), fit=around([0, 278, -46], 104), old=MOUNT_SCREWS + ['pl_ang'], play=dict(
            len=HEIGHT_STEP_ENDS,
            read=dict(k=[[RISES_FROM, 0], [RISES_TO, TURNS_IN * EDGE_UP_MM_PER_TURN]], label='Edge lifted by', unit=' mm'),
            caps=[
                [0, 'Head just on the tab: the edge rests on the ground'],
                [RISES_FROM, 'Turn the screw in: the edge rises'],
                [RISES_TO, 'Stop at 4 turns'],
            ])),
    ])
