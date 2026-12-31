# The drawings of the motor mount: its nuts, the motor, the way into the car and the two clamp bars under it.
from chassis import CLAMP_BARS
from chassis import CLAMP_BARS_TOP_Z
from chassis import CLAMP_BAR_MM
from chassis import faint_bottom_plate
from drawing import CONTEXT
from drawing import MOTOR
from drawing import PINION
from drawing import PRINTED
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


CHAPTER = chapter(
    'motor', 'Motor mount',
    at=add(CAR_ORIGIN, MOTOR_MOUNT_ON_CAR),
    marks=[['Gear side', [0, -84, 36]]],
    parts=[
        part('mount', PRINTED, steps=[0, 1, 2]),
        part('mount', CONTEXT, steps=[4]),
        part('motor', MOTOR, MOTOR_IN_MOUNT, turn=Y_DOWN_Z_TO_FRONT, steps=[1], apart=(0, 62, 0)),
        part('motor', MOTOR, MOTOR_IN_MOUNT, turn=Y_DOWN_Z_TO_FRONT, steps=[2, 4]),
        part('pinion', PINION, MOTOR_IN_MOUNT, turn=Y_DOWN_Z_TO_FRONT, steps=[4]),
        *_mount_slides_in(3),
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
            [0, 'Push the small gear on'],
            [GEAR_ON, 'Slide the mount in from the car’s right side'],
            [MOUNT_OVER_SLOTS, 'The two keys drop into the long slots'],
        ])),
        step((-90, -60), ['mo_slot16', 'mo_slot12', 'mo_wash'], fit=around([-4, -61, -24], 56),
             marks=[['Toward the steering', [-4, -26, -10]], ['Toward the rear', [-4, -100, -10]]]),
    ])
