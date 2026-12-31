# The drawings of the motor mount: its nuts, the motor, the way into the car and the two clamp bars under it.
from chassis import CLAMP_BARS
from chassis import CLAMP_BARS_TOP_Z
from chassis import CLAMP_BAR_MM
from chassis import faint_bottom_plate
from drawing import CONTEXT
from drawing import MOTOR
from drawing import PINION
from drawing import PRINTED
from drawing import SPUR
from drawing import STEEL
from drawing import around
from drawing import chapter
from drawing import labeled
from drawing import part
from drawing import step
from geometry import Y_DOWN_Z_TO_FRONT
from geometry import add
from geometry import negated
from moving import fitted_hardware
from moving import played
from picture_aids import named
from spec import CAR_ORIGIN
from spec import MOTOR_IN_MOUNT
from spec import MOTOR_MOUNT_ON_CAR
from spec import SPUR_ON_CAR

CLAMP_BARS_BOTTOM_Z = CLAMP_BARS_TOP_Z - CLAMP_BAR_MM
GEAR_ON, MOUNT_OVER_SLOTS, MOUNT_DOWN, MOUNT_STEP_ENDS = 1.6, 4.4, 5.2, 6.6
KEYS_CLEAR_OF_PLATE = 3.5       # the keys under the mount are 2.5 high
MOUNT_SLIDES = [[0, [58, 0, KEYS_CLEAR_OF_PLATE]], [GEAR_ON, [58, 0, KEYS_CLEAR_OF_PLATE]], [MOUNT_OVER_SLOTS, [0, 0, KEYS_CLEAR_OF_PLATE]],
                [MOUNT_DOWN, [0, 0, 0]]]
GEAR_SLIDES = [[0, [58, -26, KEYS_CLEAR_OF_PLATE]], [.3, [58, -26, KEYS_CLEAR_OF_PLATE]]] + MOUNT_SLIDES[1:]


def _mount_slides_in(number):
    """The mount with all that is screwed to it."""
    steps = [number]
    mount = [part('mount', PRINTED, steps=steps), part('motor', MOTOR, MOTOR_IN_MOUNT, turn=Y_DOWN_Z_TO_FRONT, steps=steps),
             *fitted_hardware(['mo_nut_rear', 'mo_nut_side', 'mo_nut_low', 'mo_face', 'mo_clamp'], steps),
             named('key', (-5, -80, -2), steps)]
    gear = labeled(part('pinion', PINION, MOTOR_IN_MOUNT, turn=Y_DOWN_Z_TO_FRONT, steps=steps), 'small gear')
    return [played(piece, d=MOUNT_SLIDES) for piece in mount] + [played(gear, d=GEAR_SLIDES)]


LOCK_SCREW_TIP = (0, -82, 27.1)         # on the shaft, in the middle of the gear's collar
LOCK_SCREW_LENGTH, KEY_IN_SOCKET, KEY_LONG_LEG = 4, 1.5, 60.6
GEAR_LEVEL, SCREW_COMES, SCREW_HELD, KEY_COMES, KEY_IN, TIGHT, LOCK_STEP_ENDS = 1.6, 1.8, 3, 3.2, 4, 6.4, 8
LAST_TURNS_MM = .8


def _gear_is_locked(number):
    """The gear slides level with the big one, then its small screw is tightened from above."""
    steps = [number]
    up = [0, 0, 1]
    socket = add(LOCK_SCREW_TIP, (0, 0, LOCK_SCREW_LENGTH - KEY_IN_SOCKET))
    raised = [0, 0, LAST_TURNS_MM]
    tightening = [[KEY_IN, 0], [TIGHT, -580]]
    return [
        labeled(part('spur', SPUR, add(SPUR_ON_CAR, negated(MOTOR_MOUNT_ON_CAR)), turn=Y_DOWN_Z_TO_FRONT, steps=steps), 'big gear'),
        labeled(played(part('pinion', PINION, MOTOR_IN_MOUNT, turn=Y_DOWN_Z_TO_FRONT, steps=steps),
                       d=[[0, [0, -5, 0]], [.4, [0, -5, 0]], [GEAR_LEVEL, [0, 0, 0]]]), 'small gear'),
        labeled(played(part('lock_screw', STEEL, LOCK_SCREW_TIP, steps=steps),
                       d=[[SCREW_COMES, [0, 0, 26]], [SCREW_HELD, raised], [KEY_IN, raised], [TIGHT, [0, 0, 0]]],
                       a=tightening, ax=[list(LOCK_SCREW_TIP), up], on=[[SCREW_COMES, LOCK_STEP_ENDS * 9]]), 'small screw'),
        labeled(played(part('x_key15', STEEL, add(socket, (0, 0, KEY_LONG_LEG)), turn=Y_DOWN_Z_TO_FRONT, steps=steps),
                       d=[[KEY_COMES, [0, 0, 30]], [KEY_IN, raised], [TIGHT, [0, 0, 0]], [TIGHT + .4, [0, 0, 0]], [LOCK_STEP_ENDS - .4, [0, 0, 34]]],
                       a=tightening, ax=[list(socket), up], on=[[KEY_COMES, LOCK_STEP_ENDS - .4]]), 'small hex key'),
    ]


CHAPTER = chapter(
    'motor', 'Motor mount',
    at=add(CAR_ORIGIN, MOTOR_MOUNT_ON_CAR),
    marks=[['Gear side', [0, -84, 36]]],
    parts=[
        part('mount', PRINTED, steps=[0, 1, 2]),
        part('mount', CONTEXT, steps=[4, 5]),
        part('motor', MOTOR, MOTOR_IN_MOUNT, turn=Y_DOWN_Z_TO_FRONT, steps=[1], apart=(0, 62, 0)),
        part('motor', MOTOR, MOTOR_IN_MOUNT, turn=Y_DOWN_Z_TO_FRONT, steps=[2, 4, 5]),
        part('pinion', PINION, MOTOR_IN_MOUNT, turn=Y_DOWN_Z_TO_FRONT, steps=[4]),
        *_mount_slides_in(3),
        *_gear_is_locked(5),
        *faint_bottom_plate(steps=[3, 4], seen_from=MOTOR_MOUNT_ON_CAR),
        *[dict(bar, t=list(add(bar['t'], negated(MOTOR_MOUNT_ON_CAR))), steps=[4], ex=[0, 0, -16], lab=label)
          for bar, label in zip(CLAMP_BARS, ('clamp bar', 'clamp bar'))],
        named('round recess', (5, -36.5, CLAMP_BARS_BOTTOM_Z), [4], (0, 0, -16)),
        named('notch', (-5, -85.5, CLAMP_BARS_BOTTOM_Z), [4], (0, 0, -16)),
    ],
    steps=[
        step((-128, 34), ['mo_nut_rear', 'mo_nut_side', 'mo_nut_low'], alone=True),
        step((-118, 20), ['mo_face'], alone=True),
        step((-38, 28), ['mo_clamp'], alone=True, marks=[['Gear side', [0, -84, 36]], ['Steering end', [0, -14, 26]]]),
        step((-52, 40), fit=around([20, -58, 10], 74), old=[], marks=[['long slots', [-15, -78.5, 0], dict(on=[[0, MOUNT_OVER_SLOTS]])]], play=dict(len=MOUNT_STEP_ENDS, caps=[
            [0, 'Push the small gear on, its screw still loose'],
            [GEAR_ON, 'Slide the mount in from the car’s right side'],
            [MOUNT_OVER_SLOTS, 'The two keys drop into the long slots'],
        ])),
        step((-90, -60), ['mo_slot16', 'mo_slot12', 'mo_wash'], fit=around([-4, -61, -24], 56),
             marks=[['Toward the steering', [-4, -26, -10]], ['Toward the rear', [-4, -100, -10]]]),
        step((-14, 34), fit=around([0, -83, 30], 27), marks=[['collar', [4.6, -80.6, 24]]], play=dict(len=LOCK_STEP_ENDS, caps=[
            [0, 'Slide the small gear level with the big one'],
            [SCREW_COMES, 'The small screw goes into its collar'],
            [KEY_COMES, 'Tighten it firmly with a small hex key'],
            [TIGHT, 'The gear no longer slips on the shaft'],
        ])),
    ])
