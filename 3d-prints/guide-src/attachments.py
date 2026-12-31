# The drawings of the accessories: bumper and V snow shovel on the front quick connect, and the spoiler on the rear gearbox.
# The front ones are drawn from their own place, see quick_connect.py. The shovel takes the bumper's place, so the bumper is not drawn in its steps.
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
from drawing import step
from geometry import HALF_TURN_ABOUT_Z
from geometry import Y_DOWN_Z_TO_FRONT
from geometry import add
from quick_connect import AROUND_THE_SOCKET
from quick_connect import FROM_LOW_AT_THE_SIDE
from quick_connect import ON_ADAPTER
from quick_connect import SLIDES_DOWN_FROM
from quick_connect import adapter
from quick_connect import slid_on
from screw_ring import hung_from
from screw_ring import ring_parts
from screw_ring import ring_step
from spec import BUMPER_HOLES_X
from spec import BUMPER_ON_CAR
from spec import SPOILER_ON_CAR

HEX_KEY_X = BUMPER_HOLES_X[1]
HEX_KEY_Y = 192.5               # the key's tip, in the head of a bumper screw
HEX_KEY_Z = BUMPER_ON_CAR[2]
KNOB_Y = 191.3
# a knob's z runs along its screw, pocket first
KNOB_ON_ITS_SCREW = Y_DOWN_Z_TO_FRONT


# the steps of the bumper and of the shovel
PRINT, INSERTS, HANG_SCREWS, RING, BOLT, SLIDE_ON = range(6)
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
        *ring_parts(RING, TPU),
        part('bumper', TPU, BUMPER_ON_CAR, apart=(0, 46, 0), steps=[BOLT]),
        labeled(part('x_key', STEEL, (HEX_KEY_X, HEX_KEY_Y, HEX_KEY_Z), apart=(0, 106, 0), steps=[BOLT]), '3 mm hex key'),
        *slid_on(SLIDE_ON, [part('bumper', TPU, BUMPER_ON_CAR)], 'bumper'),
    ],
    steps=[
        step((150, 40), fit=around([0, 214, 8], 176)),
        step((52, 34), ['bu_ains'], fit=around([0, 176, 15], 50), old=[]),
        step((150, 40), ['bu_wash_hung', 'bu_scr_hung'], fit=around([0, 200, 18], 52), old=[]),
        ring_step(['bu_wash', 'bu_scr']),
        step((150, 40), fit=around([0, 222, 14], 176), old=[], rides=(['bu_wash', 'bu_scr'], hung_from(46))),
        step(FROM_LOW_AT_THE_SIDE, fit=AROUND_THE_SOCKET, old=[], rides=(['bu_wash', 'bu_scr'], SLIDES_DOWN_FROM)),
    ])


def _knob(x, steps, apart=(0, 0, 0)):
    return part('screw_knob', TPU, (x, KNOB_Y, BUMPER_ON_CAR[2]), turn=KNOB_ON_ITS_SCREW, apart=apart, steps=steps)


def _knob_going_in(number):
    """On the head of its screw, all the way in."""
    knob = _knob(BUMPER_HOLES_X[number], [HANG_SCREWS])
    return dict(knob, t=list(add(knob['t'], hung_from(0))), on=['sv_scr_hung', number])


SHOVEL = chapter(
    'shovel', 'Quick Connect: V Snow Shovel',
    at=ON_ADAPTER,
    hidden=WORN_IN_FRONT,
    parts=[
        *adapter([INSERTS]),
        *adapter([BOLT], CONTEXT),
        part('shovel_v', TPU, BUMPER_ON_CAR, steps=[PRINT, HANG_SCREWS]),
        *ring_parts(RING, TPU, with_key=False),
        part('shovel_v', TPU, BUMPER_ON_CAR, apart=(0, 70, 0), steps=[BOLT]),
        _knob_going_in(0),
        labeled(_knob_going_in(1), 'knob'),
        _knob(BUMPER_HOLES_X[0], [BOLT], apart=hung_from(70)),
        _knob(BUMPER_HOLES_X[1], [BOLT], apart=hung_from(70)),
        *slid_on(SLIDE_ON, [part('shovel_v', TPU, BUMPER_ON_CAR), *[_knob(x, None) for x in BUMPER_HOLES_X]], 'shovel'),
    ],
    steps=[
        step((150, 32), fit=around([0, 262, 6], 215)),
        step((52, 34), ['sv_ains'], fit=around([0, 176, 15], 50), old=[]),
        step((125, 56), ['sv_wash_hung', 'sv_scr_hung'], fit=around([0, 208, 24], 74), old=[]),
        ring_step(['sv_wash', 'sv_scr']),
        step((150, 32), fit=around([0, 240, 6], 200), old=[], rides=(['sv_wash', 'sv_scr'], hung_from(70))),
        step(FROM_LOW_AT_THE_SIDE, fit=AROUND_THE_SOCKET, old=[], rides=(['sv_wash', 'sv_scr'], SLIDES_DOWN_FROM)),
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
