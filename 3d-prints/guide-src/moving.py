# Pieces that move while a step plays a procedure, and hardware that moves with them. Times are seconds into the step.
import hardware
from drawing import part
from geometry import axes_with_z_along


def played(a_part, **tracks):
    """A piece that moves while its step plays.

    tk  d    how far it is moved from its place, over time
        a    how far it is turned, in degrees over time, about the line ax: [point, direction]
        on   the time spans [from, to] in which it is drawn. Left out: always
        hot  the time spans in which it is lit up
    """
    return dict(a_part, tk=tracks)


def fitted_hardware(keys, steps, apart=(0, 0, 0)):
    """Hardware of earlier steps as pieces of its own, for a step in which the part that holds it moves."""
    return [part(pieces['typ'], hardware.COLOR[pieces['typ']], place, turn=axes_with_z_along(pieces['dir']),
                 apart=apart, steps=steps)
            for pieces in (hardware.HARDWARE[key] for key in keys) for place in pieces['pos']]
