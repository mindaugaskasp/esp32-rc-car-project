# The step that shows how a narrow ring holds a screw in its hole, for the four front accessories. The wall is cut open.
from drawing import CONTEXT
from drawing import PRINTED
from drawing import STEEL
from drawing import around
from drawing import labeled
from drawing import part
from drawing import step
from geometry import axes_with_z_along
from hardware import COLOR
from hardware import HUNG_FORWARD
from hardware import LENGTH_MM
from moving import played
from picture_aids import HEAD_OFF_THE_WALL_MM
from picture_aids import M4_16_MM
from picture_aids import TURNS_THROUGH_RING
from picture_aids import WALL_MM
from picture_aids import named
from spec import BUMPER_HOLES_X
from spec import BUMPER_ON_CAR
from spec import TO_FRONT
from spec import TO_REAR

HOLE_X, HOLE_Z = BUMPER_HOLES_X[1], BUMPER_ON_CAR[2]
BACK_Y = BUMPER_ON_CAR[1]
FRONT_Y = BACK_Y + WALL_MM
KEY_IN_HEAD_MM = 2.5
M4_HEAD_MM = 4
STARTS_OFF_BY = M4_16_MM + 9
TOUCHES, TURNED, STEP_ENDS = 1.6, 4.6, 7
COMES_IN = [[0, [0, STARTS_OFF_BY, 0]], [.4, [0, STARTS_OFF_BY, 0]], [TOUCHES, [0, M4_16_MM, 0]],
            [TURNED, [0, HEAD_OFF_THE_WALL_MM, 0]]]
TURNS = [[TOUCHES, 0], [TURNED, 360 * TURNS_THROUGH_RING]]


def _goes_in(a_part):
    return played(a_part, d=COMES_IN, a=TURNS, ax=[[HOLE_X, FRONT_Y, HOLE_Z], list(TO_REAR)])


def ring_parts(number, wall_color, with_key=True):
    """The pieces of the step: a screw with its washer turns into the wall until it hangs in the ring."""
    steps = [number]
    at_hole = (HOLE_X, BACK_Y, HOLE_Z)
    on_wall = (HOLE_X, FRONT_Y, HOLE_Z)
    pieces = [
        labeled(part('cut_wall', wall_color, at_hole, steps=steps), 'wall, cut open'),
        labeled(part('cut_ring', PRINTED if wall_color != PRINTED else CONTEXT, at_hole, steps=steps), 'narrow ring'),
        _goes_in(part('w_m4', COLOR['w_m4'], (HOLE_X, FRONT_Y - LENGTH_MM['w_m4'], HOLE_Z), turn=axes_with_z_along(TO_FRONT), steps=steps)),
        _goes_in(part('s_m4x16', COLOR['s_m4x16'], on_wall, turn=axes_with_z_along(TO_REAR), steps=steps)),
        named('back', (HOLE_X, BACK_Y, HOLE_Z - 8), steps),
    ]
    if with_key:
        key_at = (HOLE_X, FRONT_Y + M4_HEAD_MM - KEY_IN_HEAD_MM, HOLE_Z)
        pieces.append(_goes_in(part('x_key', STEEL, key_at, steps=steps)))
    return pieces


# from where the hanging screws start when their accessory starts this far from the adapter
def hung_from(apart_y):
    return 0, apart_y + HUNG_FORWARD, 0


def ring_step(keys):
    """keys: the washers and screws that this step puts in."""
    return step((14, 16), keys, fit=around([HOLE_X, FRONT_Y + 6, HOLE_Z], 29), old=[], alone=True, inPlay=keys,
                play=dict(len=STEP_ENDS, caps=[
                    [0, 'Set the screw’s tip in its hole'],
                    [TOUCHES, 'Turn it about three turns'],
                    [TURNED, 'The ring holds the screw. Its tip doesn’t stick out at the back'],
                ]))
