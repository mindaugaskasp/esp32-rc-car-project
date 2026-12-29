# Setting the gap between the motor's small gear and the big gear: the procedure the guard chapter's last step plays.
# Times are seconds into the step. In the car's axes.
import hardware
from chassis import CLAMP_BARS
from drawing import MOTOR
from drawing import PAPER
from drawing import PINION
from drawing import PRINTED
from drawing import SPUR
from drawing import STEEL
from drawing import around
from drawing import part
from drawing import step
from geometry import Y_DOWN_Z_TO_FRONT
from geometry import add
from spec import MOTOR_IN_MOUNT
from spec import MOTOR_MOUNT_ON_CAR
from spec import MOTOR_SHAFT_X
from spec import SPUR_ON_CAR

# The mount starts GAP_OPEN_MM out from its set place and the adjuster pushes it in along x, the way its keys run
# in the bottom plate's slots. An M3 thread moves 0.5 mm a turn
GAP_OPEN_MM = 1.5
M3_PITCH_MM = .5
M3_HEAD_HEIGHT_MM = 3
KEY_IN_HEAD_MM = 2
SPUR_RADIUS_MM = 19.8       # the gears' outer radii, from their meshes
PINION_RADIUS_MM = 8.96
TURNS_TO_TIGHTEN = 4

PAPER_GOES_IN = 2.5
ADJUSTER_TURNS_FROM = 5
GAP_IS_SET = 10
SCREWS_TIGHTENED_FROM = 13
PAPER_COMES_OUT = 17.5
STEP_ENDS = 20

Z_TO_LEFT = [[0, 0, -1], [0, 1, 0], [1, 0, 0]]
KEY_FROM_RIGHT = [[0, 1, 0], [-1, 0, 0], [0, 0, 1]]
KEY_FROM_BELOW = [[0, 0, 1], [-1, 0, 0], [0, -1, 0]]

# tracks are lists of [seconds, value]. The mount, and all that is screwed to it, slides in while the adjuster turns
SLIDES_IN = [[0, [GAP_OPEN_MM, 0, 0]], [ADJUSTER_TURNS_FROM, [GAP_OPEN_MM, 0, 0]], [GAP_IS_SET, [0, 0, 0]]]
PAPER_RUNS = [
    [GAP_IS_SET + .3, [0, 0, 0]],
    [GAP_IS_SET + .9, [0, 0, 8]],
    [GAP_IS_SET + 1.5, [0, 0, 0]],
    [GAP_IS_SET + 2.1, [0, 0, 8]],
    [GAP_IS_SET + 2.7, [0, 0, 0]],
]
PAPER_MOVES = ([[PAPER_GOES_IN, [0, 0, 45]], [PAPER_GOES_IN + 1.6, [0, 0, 0]]]
               + PAPER_RUNS
               + [[PAPER_COMES_OUT, [0, 0, 0]], [PAPER_COMES_OUT + 1.7, [0, 0, 80]]])
CAPTIONS = [
    [0, 'Mount’s screws loose, motor pushed out against the adjuster'],
    [PAPER_GOES_IN, 'Hold a strip of thin paper between the gears'],
    [ADJUSTER_TURNS_FROM, 'Turn the adjuster in'],
    [GAP_IS_SET, 'Stop when the paper just runs between the gears'],
    [SCREWS_TIGHTENED_FROM, 'Tighten the four screws under the car'],
    [PAPER_COMES_OUT, 'Pull the paper out'],
]

ADJUSTER = hardware.HARDWARE['gu_adj']['pos'][0]
MOTOR_ON_CAR = add(MOTOR_MOUNT_ON_CAR, MOTOR_IN_MOUNT)
# the mount's four screws under the car, as (kind, place)
MOUNT_SCREWS = [(hardware.HARDWARE[key]['typ'], add(place, MOTOR_MOUNT_ON_CAR))
                for key in ('mo_slot16', 'mo_slot12')
                for place in hardware.HARDWARE[key]['pos']]
KEY_UNDER_EACH_SCREW = [add(place, (0, 0, KEY_IN_HEAD_MM - M3_HEAD_HEIGHT_MM)) for _, place in MOUNT_SCREWS]
PAPER_X = (SPUR_RADIUS_MM + MOTOR_SHAFT_X + GAP_OPEN_MM - PINION_RADIUS_MM) / 2


def played(a_part, **tracks):
    """A piece that moves while its step plays.

    tk  d    how far it is moved from its place, over time
        a    how far it is turned, in degrees over time, about the line ax: [point, direction]
        on   the time spans [from, to] in which it is drawn. Left out: always
        hot  the time spans in which it is lit up
    """
    return dict(a_part, tk=tracks)


def stay_at_each(points, start, end, leaves_early=.3):
    """A track that stays at each point in turn, as offsets from the first point."""
    stay = (end - start) / len(points)

    def offset(point):
        return [round(coordinate - first, 3) for coordinate, first in zip(point, points[0])]

    track = []
    for number, point in enumerate(points):
        track.append([start + number * stay, offset(point)])
        track.append([start + (number + 1) * stay - leaves_early, offset(point)])
    return track


def _hardware_part(kind, place, steps, turn=None):
    return part(kind, hardware.COLOR[kind], place, turn=turn, steps=steps)


def parts(steps):
    """Everything the procedure shows, for these steps of the chapter."""
    adjuster_turns = [[ADJUSTER_TURNS_FROM, 0], [GAP_IS_SET, -360 * GAP_OPEN_MM / M3_PITCH_MM]]
    key_in_adjuster = add(ADJUSTER, (M3_HEAD_HEIGHT_MM - KEY_IN_HEAD_MM, 0, 0))
    first_screw = KEY_UNDER_EACH_SCREW[0]
    tightening = [[SCREWS_TIGHTENED_FROM, PAPER_COMES_OUT]]
    shown = [
        played(part('mount', PRINTED, MOTOR_MOUNT_ON_CAR, steps=steps), d=SLIDES_IN),
        played(part('motor', MOTOR, MOTOR_ON_CAR, turn=Y_DOWN_Z_TO_FRONT, steps=steps), d=SLIDES_IN),
        played(part('pinion', PINION, MOTOR_ON_CAR, turn=Y_DOWN_Z_TO_FRONT, steps=steps), d=SLIDES_IN),
        part('spur', SPUR, SPUR_ON_CAR, turn=Y_DOWN_Z_TO_FRONT, steps=steps),
        played(_hardware_part('s_m3x25', ADJUSTER, steps, turn=Z_TO_LEFT),
               d=SLIDES_IN, hot=[[ADJUSTER_TURNS_FROM, GAP_IS_SET]]),
        played(part('x_key25', STEEL, key_in_adjuster, turn=KEY_FROM_RIGHT, steps=steps),
               d=SLIDES_IN, a=adjuster_turns, ax=[list(ADJUSTER), [1, 0, 0]],
               on=[[ADJUSTER_TURNS_FROM - .8, GAP_IS_SET + .5]]),
        played(part('paper', PAPER, (PAPER_X, -88, 25.3), steps=steps),
               d=PAPER_MOVES, on=[[PAPER_GOES_IN, STEP_ENDS - .7]]),
        played(part('x_key25', STEEL, first_screw, turn=KEY_FROM_BELOW, steps=steps),
               d=stay_at_each(KEY_UNDER_EACH_SCREW, SCREWS_TIGHTENED_FROM, PAPER_COMES_OUT),
               a=[[SCREWS_TIGHTENED_FROM, 0], [PAPER_COMES_OUT, 360 * TURNS_TO_TIGHTEN]],
               ax=[list(first_screw), [0, 0, 1]], on=tightening),
    ]
    shown += [played(_hardware_part(kind, place, steps), d=SLIDES_IN, hot=tightening) for kind, place in MOUNT_SCREWS]
    shown += [played(_hardware_part('w_m3', add(place, MOTOR_MOUNT_ON_CAR), steps), d=SLIDES_IN)
              for place in hardware.HARDWARE['mo_wash']['pos']]
    shown += [played(dict(bar, steps=steps), d=SLIDES_IN) for bar in CLAMP_BARS]
    return shown


# the adjuster is one of the played pieces, so the step does not draw it again as hardware of an earlier step
STEP = step(
    (-64, 18),
    fit=around([42, -74, 8], 60),
    old=['gu_nut', 'gu_adjnut', 'gu_edge', 'gu_floor'],
    marks=[
        ['Big gear', [-12, -91, 40]],
        ['Small gear, on the motor', [MOTOR_SHAFT_X, -88, 24]],
        ['Adjuster', [60, -58.5, 7]],
    ],
    play=dict(
        len=STEP_ENDS,
        read=dict(k=[[time, offset[0]] for time, offset in SLIDES_IN], label='Motor out by', unit=' mm'),
        caps=CAPTIONS))
