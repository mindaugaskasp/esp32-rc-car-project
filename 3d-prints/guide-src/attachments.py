# The drawings of the accessories: bumper, V snow shovel and snow plow on the front quick connect, and the spoiler on the
# rear gearbox. The front ones are drawn from their own place, see quick_connect.py. The shovel and the plow take the bumper's place, so the bumper is not drawn in their steps.
from math import cos
from math import radians
from math import sin

from chassis import FRONT_TO_REAR_Y
from chassis import GEARBOX
from chassis import REAR
from chassis import SHOCK_MOUNT
from chassis import as_context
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
from geometry import IDENTITY
from geometry import Y_DOWN_Z_TO_FRONT
from quick_connect import AROUND_THE_SOCKET
from quick_connect import FROM_LOW_AT_THE_SIDE
from quick_connect import ON_ADAPTER
from quick_connect import SLIDES_DOWN_FROM
from quick_connect import adapter
from quick_connect import slid_on
from spec import BUMPER_HOLES_X
from spec import BUMPER_ON_CAR
from spec import PLOW_HINGE
from spec import SPOILER_ON_CAR

HEX_KEY_X = BUMPER_HOLES_X[1]
HEX_KEY_Y = 192.5               # the key's tip, in the head of a bumper screw
HEX_KEY_Z = BUMPER_ON_CAR[2]
KNOB_Y = 191.3
# a knob's z runs along its screw, pocket first
KNOB_ON_ITS_SCREW = Y_DOWN_Z_TO_FRONT


# the steps of the bumper and of the shovel
PRINT, INSERTS, HANG_SCREWS, BOLT, SLIDE_ON = range(5)
# the front accessory that the car around a step wears
WORN_IN_FRONT = ['bumper', 'front_adapter', 'knob']

BUMPER = chapter(
    'bumper', 'Quick Connect: Front Bumper',
    at=ON_ADAPTER,
    hidden=['knob'],
    parts=[
        *adapter([INSERTS]),
        *adapter([BOLT], CONTEXT),
        part('bumper', TPU, BUMPER_ON_CAR, steps=[PRINT, HANG_SCREWS]),
        part('bumper', TPU, BUMPER_ON_CAR, apart=(0, 46, 0), steps=[BOLT]),
        labeled(part('x_key', STEEL, (HEX_KEY_X, HEX_KEY_Y, HEX_KEY_Z), apart=(0, 106, 0), steps=[BOLT]), '3 mm hex key'),
        *slid_on(SLIDE_ON, [part('bumper', TPU, BUMPER_ON_CAR)], 'bumper'),
    ],
    steps=[
        step((150, 40), fit=around([0, 214, 8], 176)),
        step((52, 34), ['bu_ains'], fit=around([0, 176, 15], 50), old=[]),
        step((150, 40), ['bu_wash', 'bu_scr'], fit=around([0, 200, 18], 52), old=[]),
        step((150, 40), fit=around([0, 222, 14], 176), old=[], rides=(['bu_wash', 'bu_scr'], (0, 46, 0))),
        step(FROM_LOW_AT_THE_SIDE, fit=AROUND_THE_SOCKET, old=[], rides=(['bu_wash', 'bu_scr'], SLIDES_DOWN_FROM)),
    ])


def _knob(x, steps, apart=(0, 0, 0)):
    return part('screw_knob', TPU, (x, KNOB_Y, BUMPER_ON_CAR[2]), turn=KNOB_ON_ITS_SCREW, apart=apart, steps=steps)


def _knob_going_in(number):
    """On the head of its screw, all the way in."""
    return dict(_knob(BUMPER_HOLES_X[number], [HANG_SCREWS]), on=['sv_scr', number])


SHOVEL = chapter(
    'shovel', 'Quick Connect: V Snow Shovel',
    at=ON_ADAPTER,
    hidden=WORN_IN_FRONT,
    parts=[
        *adapter([INSERTS]),
        *adapter([BOLT], CONTEXT),
        part('shovel_v', TPU, BUMPER_ON_CAR, steps=[PRINT, HANG_SCREWS]),
        part('shovel_v', TPU, BUMPER_ON_CAR, apart=(0, 70, 0), steps=[BOLT]),
        _knob_going_in(0),
        labeled(_knob_going_in(1), 'knob'),
        _knob(BUMPER_HOLES_X[0], [BOLT], apart=(0, 70, 0)),
        _knob(BUMPER_HOLES_X[1], [BOLT], apart=(0, 70, 0)),
        *slid_on(SLIDE_ON, [part('shovel_v', TPU, BUMPER_ON_CAR), *[_knob(x, None) for x in BUMPER_HOLES_X]], 'shovel'),
    ],
    steps=[
        step((150, 32), fit=around([0, 262, 6], 215)),
        step((52, 34), ['sv_ains'], fit=around([0, 176, 15], 50), old=[]),
        step((125, 56), ['sv_wash', 'sv_scr'], fit=around([0, 208, 24], 74), old=[]),
        step((150, 32), fit=around([0, 240, 6], 200), old=[], rides=(['sv_wash', 'sv_scr'], (0, 70, 0))),
        step(FROM_LOW_AT_THE_SIDE, fit=AROUND_THE_SOCKET, old=[], rides=(['sv_wash', 'sv_scr'], SLIDES_DOWN_FROM)),
    ])

# ---- the snow plow. Its blade turns about an upright line through the middle of its edge
PLOW_PIVOT = (0, 331.6, 0)
BLADE_HALVES = ((-172.5, 331.6, -65.8), (0, 331.6, -65.8))
BLADE_FACES_ASIDE_DEGREES = -25
STRIP_IN_ITS_SLOT = [[1, 0, 0], [0, -0.573576, -0.819152], [0, 0.819152, -0.573576]]
EARS_UP = [[1, 0, 0], [0, -1, 0], [0, 0, -1]]
SWIVEL_ON_THE_BENCH = (0, 233.6, -20)
STRIPS_START_OUT_BY = 150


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


def _facing_aside(a_part):
    """A piece of the hung blade, turned about the pivot. It starts the step straight and swings there."""
    angle = radians(BLADE_FACES_ASIDE_DEGREES)
    about_pivot = [[cos(angle), -sin(angle), 0], [sin(angle), cos(angle), 0], [0, 0, 1]]
    own_turn = a_part['r'] or IDENTITY
    from_pivot = [own - pivot for own, pivot in zip(a_part['t'], PLOW_PIVOT)]
    turn = [[round(sum(about_pivot[row][k] * own_turn[k][column] for k in range(3)), 6) for column in range(3)]
            for row in range(3)]
    place = [round(PLOW_PIVOT[row] + sum(about_pivot[row][k] * from_pivot[k] for k in range(3)), 3) for row in range(3)]
    return dict(a_part, r=turn, t=place, sw=[list(PLOW_PIVOT), [0, 0, 1], -BLADE_FACES_ASIDE_DEGREES])


BLADE_SCREWS = ['pl_ton', 'pl_tonn']
HINGE_SCREWS = ['pl_hin1', 'pl_hin2', 'pl_hnut1', 'pl_hnut2']
MOUNT_SCREWS = ['pl_wash', 'pl_scr']

# hardware stays drawn (old) only where the piece it sits in is drawn at rest in the same place
PLOW = chapter(
    'plow', 'Quick Connect: Snow Plow',
    at=ON_ADAPTER,
    hidden=WORN_IN_FRONT,
    parts=[
        *adapter([0, 9, 10], CONTEXT),
        *adapter([6]),
        *adapter([7], CONTEXT),
        part('plough_mount', PRINTED, BUMPER_ON_CAR, steps=[0, 9, 10]),
        part('plough_mount', PRINTED, BUMPER_ON_CAR, apart=(0, 60, 0), steps=[7]),
        *slid_on(8, [part('plough_mount', PRINTED, BUMPER_ON_CAR)], 'mount'),
        part('plough_swivel', PRINTED, SWIVEL_ON_THE_BENCH, turn=EARS_UP, steps=[1]),
        part('plough_swivel', PRINTED, PLOW_HINGE, apart=(0, 0, 30), steps=[4]),
        part('plough_frame', PRINTED, PLOW_HINGE, steps=[3, 4]),
        *_hung_blade([0]),
        *_blade([2], strips_out_by=STRIPS_START_OUT_BY),
        *_blade([3], apart=(0, 45, 0)),
        *_blade([4]),
        *_hung_blade([5]),
        *_hung_blade([9], apart=(0, 70, 0)),
        *[_facing_aside(a_part) for a_part in _hung_blade([10])],
    ],
    steps=[
        step((150, 30), fit=around([0, 285, -20], 215), old=[]),
        step((150, 42), ['pl_ins'], fit=around([0, 238, -22], 58), old=[]),
        step((-55, 26), fit=around([0, 325, -30], 330), old=[]),
        step((-55, 40), BLADE_SCREWS, fit=around([0, 300, -30], 190), old=[]),
        step((-55, 44), HINGE_SCREWS, fit=around([0, 246, -28], 104), old=BLADE_SCREWS),
        step((-62, 40), ['pl_hnut', 'pl_hscr'], fit=around([0, 250, -24], 64), old=BLADE_SCREWS + HINGE_SCREWS),
        step((52, 34), ['pl_ains'], fit=around([0, 176, 15], 50), old=[]),
        step((150, 34), MOUNT_SCREWS, fit=around([0, 215, -6], 120), old=[]),
        step(FROM_LOW_AT_THE_SIDE, fit=AROUND_THE_SOCKET, old=[], rides=(MOUNT_SCREWS, SLIDES_DOWN_FROM)),
        step((150, 44), ['pl_ang'], fit=around([0, 270, -25], 215), old=MOUNT_SCREWS),
        step((180, 62), ['pl_ang_r', 'pl_hscr_r'], fit=around([0, 270, -25], 215), old=MOUNT_SCREWS),
    ])

# the spoiler's post lies on the rear gearbox's rear face, the mirror of the face the front bumper is screwed to
SPOILER = chapter(
    'spoiler', 'Quick Connect: Rear Spoiler',
    parts=[
        *as_context(GEARBOX[REAR] + [SHOCK_MOUNT[REAR]]),
        part('spoiler', PRINTED, SPOILER_ON_CAR, apart=(0, -60, 0), steps=[0]),
        part('spoiler', PRINTED, SPOILER_ON_CAR, steps=[1]),
        labeled(part('x_key', STEEL, (HEX_KEY_X, FRONT_TO_REAR_Y - HEX_KEY_Y, HEX_KEY_Z), turn=HALF_TURN_ABOUT_Z,
                     apart=(0, -60, 0), steps=[1]), '3 mm hex key'),
    ],
    steps=[
        step((-30, 25), fit=around([0, -215, 50], 150)),
        step((-30, 20), ['sp_wash', 'sp_scr'], fit=around([0, -185, 45], 110)),
    ])
