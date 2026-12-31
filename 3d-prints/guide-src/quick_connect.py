# The quick connect at the front, the wall bracket that holds the car by it, and how an accessory slides onto it.
# A socket stays on the front gearbox. Each accessory is screwed to an adapter, which slides down onto the socket.
import car
import drivetrain
import phone
from chassis import FRONT
from chassis import GEARBOX
from chassis import as_context
from drawing import CONTEXT
from drawing import PRINTED
from drawing import STEEL
from drawing import around
from drawing import chapter
from drawing import labeled
from drawing import part
from drawing import shown_in
from drawing import step
from geometry import add
from geometry import negated
from geometry import times
from geometry import turned
from geometry import IDENTITY
from spec import ACCESSORY_FORWARD
from spec import BUMPER_ON_CAR
from spec import CAR_ORIGIN
from spec import FRONT_KNOB_ON_CAR
from spec import HAND_SCREW_HEAD_Z
from spec import WALL_Z

SCREW_DOWN = [[1, 0, 0], [0, -1, 0], [0, 0, -1]]
SLIDES_DOWN_FROM = (0, 0, 62)
KNOB_FROM = (0, 0, 92)
FROM_LOW_AT_THE_SIDE = (20, -20)       # the only side from which no accessory hides the socket
AROUND_THE_SOCKET = around([0, 195, 40], 95)

# an accessory's chapter is drawn from its own place, as if it sat on the gearbox itself. ON_ADAPTER moves all of it forward
ON_ADAPTER = add(CAR_ORIGIN, ACCESSORY_FORWARD)


def in_accessory_axes(parts):
    """Pieces placed in the car's axes, as an accessory's chapter places them."""
    back = negated(ACCESSORY_FORWARD)
    return [dict(a_part, t=[round(float(value), 3) for value in add(a_part['t'], back)]) for a_part in parts]


SOCKET = part('front_socket', PRINTED, BUMPER_ON_CAR)
ADAPTER = part('front_adapter', PRINTED, BUMPER_ON_CAR)
HAND_SCREW = [part('knob', PRINTED, FRONT_KNOB_ON_CAR),
              part('s_m3x25', STEEL, (FRONT_KNOB_ON_CAR[0], FRONT_KNOB_ON_CAR[1], HAND_SCREW_HEAD_Z), turn=SCREW_DOWN)]


def adapter(steps, color=PRINTED, apart=(0, 0, 0), label=None):
    """The adapter in an accessory's chapter."""
    return shown_in(in_accessory_axes([dict(ADAPTER, c=color)]), steps, apart, label)


def slid_on(step_number, accessory, label):
    """The step that slides an accessory, already on its adapter, onto the socket and locks it."""
    steps = [step_number]
    return [*shown_in(in_accessory_axes(as_context(GEARBOX[FRONT])), steps),
            *shown_in(in_accessory_axes([SOCKET]), steps, None, 'socket on the car'),
            *adapter(steps, apart=SLIDES_DOWN_FROM, label='adapter'),
            *shown_in(accessory, steps, SLIDES_DOWN_FROM, label),
            *shown_in(in_accessory_axes(HAND_SCREW), steps, KNOB_FROM, 'hand screw')]


CHAPTER = chapter(
    'quick', 'Front Quick Connect',
    hidden=['bumper', 'front_adapter'],
    parts=[
        *shown_in(as_context(GEARBOX[FRONT]), [1]),
        part('front_socket', PRINTED, BUMPER_ON_CAR, steps=[0]),
        part('front_socket', PRINTED, BUMPER_ON_CAR, apart=(0, 40, 0), steps=[1]),
        part('knob', PRINTED, FRONT_KNOB_ON_CAR, steps=[2]),
    ],
    steps=[
        step((52, 44), ['qc_ins'], fit=around([0, 190, 16], 44)),
        step((52, 34), ['qc_wash', 'qc_scr'], fit=around([0, 188, 14], 58), rides=(['qc_ins'], (0, 40, 0))),
        step((52, 30), ['qc_nut', 'qc_hand'], fit=around([0, 192, 38], 30), old=[]),
    ])

# ---- the car on the wall, nose up. Drawn from the car's axes turned so its front points up; the wall is behind it
NOSE_UP = [[1, 0, 0], [0, 0, -1], [0, 1, 0]]
LEFT_OFF = {'bumper', 'front_adapter', 'knob', 'spoiler', 'acc_rail', 'phone_base', 'stand_knob', 'phone_holder', 'phone_jaw'} | phone.MESHES
LIFTED = 11
AWAY = -125                         # the car starts this far from the wall
HELD_HIGH, AT_THE_STOP, LET_DOWN, HANGS = .6, 2.6, 3.4, 4.2
LIFT_AGAIN, LIFTED_AGAIN, PULLED_AWAY, STEP_ENDS = 6.5, 7.3, 9.6, 10.5
CAR_MOVES = [[0, [0, AWAY, LIFTED]], [HELD_HIGH, [0, AWAY, LIFTED]], [AT_THE_STOP, [0, 0, LIFTED]], [LET_DOWN, [0, 0, LIFTED]],
             [HANGS, [0, 0, 0]], [LIFT_AGAIN, [0, 0, 0]], [LIFTED_AGAIN, [0, 0, LIFTED]], [PULLED_AWAY, [0, AWAY, LIFTED]]]


def _nose_up(a_part, steps=None, **more):
    """A piece in the car's axes, turned with the car as it hangs."""
    turn = times(NOSE_UP, a_part['r'] or IDENTITY)
    return dict(m=a_part['m'], c=a_part['c'], t=[round(float(value), 3) for value in turned(NOSE_UP, a_part['t'])],
                r=[[round(float(value), 6) for value in row] for row in turn], g=0, ex=[0, 0, 0], id=None, steps=steps, **more)


def _hanging_car(steps):
    """The whole car without its accessories. Each piece follows the car's way onto the bracket and off it."""
    from_page = negated(CAR_ORIGIN)
    pieces = [dict(piece, t=add(piece['t'], from_page)) for piece in car.every_part() + drivetrain.on_page()]
    return [_nose_up(piece, steps=steps, tk=dict(d=CAR_MOVES)) for piece in pieces if piece['m'] not in LEFT_OFF]


BRACKET = _nose_up(part('wall_bracket', PRINTED, BUMPER_ON_CAR))
WALL = part('x_wall', '#d8d4cd', (0, -WALL_Z, 0))

WALL_CHAPTER = chapter(
    'wall', 'Quick Connect: Wall Bracket',
    at=(0, 136, -20),
    hidden=sorted({piece['m'] for piece in car.every_part()}),
    parts=[WALL, BRACKET, *_hanging_car(steps=[1])],
    steps=[
        step((-58, 24), ['wa_scr'], fit=around([0, 40, 186], 92)),
        step((-62, 14), fit=around([0, 0, 40], 285), old=['wa_scr'], play=dict(
            len=STEP_ENDS,
            read=dict(k=[[seconds, shift[2]] for seconds, shift in CAR_MOVES], label='Lifted by', unit=' mm'),
            caps=[
                [0, 'Hold the car nose up, about 1 cm higher'],
                [HELD_HIGH, 'Push it onto the bracket, up to the stop'],
                [LET_DOWN, 'Let it down. It hangs'],
                [LIFT_AGAIN, 'To take it off, lift it about 1 cm'],
                [LIFTED_AGAIN, 'Pull it away'],
            ])),
    ])
