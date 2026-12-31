# The drawings of the side guards: the servo-side guard with the motor adjuster, and the edge cover.
import geargap
from chassis import faint_bottom_plate
from drawing import CONTEXT
from drawing import PRINTED
from drawing import around
from drawing import chapter
from drawing import part
from drawing import step
from drivetrain import wheel
from moving import fitted_hardware
from moving import played
from picture_aids import named
from spec import HUB_Y
from spec import MOTOR_MOUNT_ON_CAR
from spec import REAR_AXLE_Y
from spec import RIGHT

GUARD_BETWEEN_TIRES, GUARD_IN, GUARD_STEP_ENDS = 2.4, 4.6, 6
GUARD_SLIDES = [[0, [66, 11, 0]], [.6, [66, 11, 0]], [GUARD_BETWEEN_TIRES, [22, 11, 0]], [GUARD_IN, [0, 0, 0]]]


def _guard_slides_in(number):
    """The guard with its nuts and the adjuster, on its way in between the right tires."""
    steps = [number]
    guard = [part('guard', PRINTED, steps=steps), *fitted_hardware(['gu_nut', 'gu_adjnut', 'gu_adj'], steps),
             named('low lip', (72, 20, -10), steps)]
    tires = [dict(wheel(RIGHT, axle_y)[0], steps=steps) for axle_y in (HUB_Y, REAR_AXLE_Y)]
    return [played(piece, d=GUARD_SLIDES) for piece in guard] + tires


# last, so that nothing it covers has to be reached past it
CHAPTER = chapter(
    'guard', 'Side guards',
    marks=[['Motor end', [66, -75, 8]], ['Steering end', [74, 73, 8]]],
    parts=[
        part('guard', PRINTED, steps=[0, 1, 3]),
        *_guard_slides_in(2),
        *faint_bottom_plate(steps=[2, 3]),
        part('guard', PRINTED, faint=1, steps=[4]),
        part('mount', CONTEXT, MOTOR_MOUNT_ON_CAR, steps=[4]),
        *geargap.adjuster_parts(steps=[4]),
        part('cover', PRINTED, steps=[5]),
        part('rail', CONTEXT, faint=1, steps=[5]),
    ],
    steps=[
        step((165, 68), ['gu_nut']),
        step((-55, 34), ['gu_adjnut', 'gu_adj'], fit=around([70, -56, 10], 44)),
        step((-24, -24), fit=around([84, 0, 4], 104), old=[],
             marks=[['edge of the bottom plate', [75, 36, -10], dict(on=[[0, GUARD_IN]])]], play=dict(len=GUARD_STEP_ENDS, caps=[
            [0, 'Hold the guard about 10 mm further forward'],
            [GUARD_BETWEEN_TIRES, 'Push it in and back at the same time'],
            [GUARD_IN, 'Its low lip hooks under the edge of the bottom plate'],
        ])),
        step((-40, -30), ['gu_edge', 'gu_floor']),
        geargap.ADJUSTER_STEP,
        step((-155, 22), ['ra_cover'], old=[],
             marks=[['Motor end', [-78, -68, 0]], ['Steering end', [-78, 69, 0]]]),
    ])
