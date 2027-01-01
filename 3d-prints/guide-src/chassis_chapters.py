# The drawings of the chapters that build the car's structure: bottom plate, gearboxes, suspension arms with their hubs,
# shocks. In the car's axes. chassis.py places the pieces these pictures show.
from chassis import ARMS_Y
from chassis import ARM_BALL_OF
from chassis import FRONT
from chassis import FRONT_ARM
from chassis import FRONT_ARMS
from chassis import GEARBOX
from chassis import GEARBOX_BOTTOM
from chassis import GEARBOX_BOTTOMS_ON_THE_BENCH
from chassis import GEARBOX_TOP
from chassis import LOWER
from chassis import REAR
from chassis import REAR_ARM
from chassis import REAR_ARMS
from chassis import REAR_HUB
from chassis import RISER_AT
from chassis import SHOCK_MOUNT
from chassis import SHOCK_MOUNT_AT
from chassis import SIDES
from chassis import UPPER
from chassis import as_context
from chassis import at_end
from chassis import on_arm
from chassis import on_rear_hub
from chassis import rear_hub_turn
from drawing import ALUMINUM
from drawing import ARM_BALL
from drawing import AXLE
from drawing import PRINTED
from drawing import SPACER
from drawing import around
from drawing import chapter
from drawing import labeled
from drawing import part
from drawing import shown_in
from drawing import step
from drivetrain import FRONT_DIFFERENTIAL
from drivetrain import FRONT_INPUT_SHAFT
from drivetrain import REAR_DIFFERENTIAL
from drivetrain import REAR_INPUT_SHAFT
from drivetrain import drive_shaft
from geometry import add
from geometry import axes_with_z_along
from geometry import times
from picture_aids import SERVO_EAR_X
from picture_aids import measure
from picture_aids import named
from shaftline import SHAFT_HEIGHT_MM
from spec import CAR_ORIGIN
from spec import HUB_Y
from spec import REAR_AXLE_Y
from spec import RIGHT
from spec import SERVO_ARM_X
from spec import TO_RIGHT
from spec import WHEEL_AXLE_ON_REAR_HUB_X
from steering import BIG_BEARING_X
from steering import HUB
from steering import SERVOS_ARM
from steering import SERVO_BODY
from steering import SMALL_BEARING_X
from steering import Z_ALONG_X
from suspension import FRONT_SHOCKS
from suspension import REAR_SHOCKS

# ---- the bottom plate
SERVO_POSTS_X = 45              # the shorter posts' faces
SERVO_POSTS = ((18, 4.817), (67, 4.817))
SPACER_5_MM = 5
CAR_LINE_Y, EAR_LINE_Y = 88, 77     # ahead of the servo, clear of its case
MEASURED_AT_Z = 22

SHORTER_SERVO_POSTS = [
    part('floor_front_servo', PRINTED, steps=[0]),
    labeled(dict(SERVO_BODY, steps=[0]), 'servo'),
    labeled(dict(SERVOS_ARM, steps=[0]), 'servo’s arm'),
    *[part(mesh, SPACER, (x, y, z), turn=axes_with_z_along(TO_RIGHT), steps=[0])
      for y, z in SERVO_POSTS
      for mesh, x in (('servo_spacer_5', SERVO_POSTS_X), ('servo_spacer_2', SERVO_POSTS_X + SPACER_5_MM))],
    measure('line_car_to_arm', (0, CAR_LINE_Y, MEASURED_AT_Z), (SERVO_ARM_X, CAR_LINE_Y, MEASURED_AT_Z),
            '64 mm', [0]),
    measure('line_ear_to_arm', (SERVO_EAR_X, EAR_LINE_Y, MEASURED_AT_Z), (SERVO_ARM_X, EAR_LINE_Y, MEASURED_AT_Z),
            'measure this', [0]),
]
BOTTOM_PLATE = chapter(
    'floor', 'Bottom plate',
    marks=[['Front', [0, 178, 0]], ['Rear', [0, -152, 0]]],
    parts=[
        *SHORTER_SERVO_POSTS,
        part('floor_front', PRINTED, steps=[1]),
        part('floor_rear', PRINTED, apart=(0, 0, 32), steps=[1]),
    ],
    steps=[
        step((-82, 66), fit=around([38, 52, 4], 62), marks=[['spacers', [48.5, 18, 10]]]),
        step((-52, 40), ['bp_join_left', 'bp_join', 'bp_join8'], fit=around([0, 13, 0], 172)),
    ])

# ---- the gearboxes. The bearings' places, from the middle of the axles
DIFFERENTIAL_BEARING_X = 8.85
DRIVE_GEAR_BEARINGS_Y = (26, 31)
RING_GEAR_X, RING_GEAR_RADIUS = 10, 20


def _bearings(end):
    axle_y, toward_middle = (HUB_Y, -1) if end == FRONT else (REAR_AXLE_Y, 1)
    along_shaft = (0, toward_middle, 0)
    return [
        part('sx_big', ALUMINUM, (side * DIFFERENTIAL_BEARING_X, axle_y, SHAFT_HEIGHT_MM), turn=axes_with_z_along((side, 0, 0)))
        for side in SIDES
    ] + [
        part('sx_small', ALUMINUM, (0, ARMS_Y[end] + toward_middle * y, SHAFT_HEIGHT_MM), turn=axes_with_z_along(along_shaft))
        for y in DRIVE_GEAR_BEARINGS_Y
    ]


GEARBOX_BEARINGS = _bearings(FRONT) + _bearings(REAR)


def _gears(end):
    """What goes into a gearbox: the differential, its drive gear with the shaft, and the bearings of both."""
    gears, shaft = (FRONT_DIFFERENTIAL, FRONT_INPUT_SHAFT) if end == FRONT else (REAR_DIFFERENTIAL, REAR_INPUT_SHAFT)
    return gears + [shaft] + _bearings(end)


def _top_of_ring_gear(end):
    """The front one is on the car's left, the rear one on its right, as the gearboxes are turned."""
    return at_end(end, (-RING_GEAR_X, HUB_Y, SHAFT_HEIGHT_MM + RING_GEAR_RADIUS))


def _labeled_gears(end, steps, apart):
    ring, drive_gear, shaft, *bearings = shown_in(_gears(end), steps, apart)
    return [labeled(ring, 'differential'), labeled(drive_gear, 'drive gear'), shaft,
            labeled(bearings[0], 'bearing 10 × 15 × 4'), bearings[1], bearings[2],
            labeled(bearings[3], 'bearing 5 × 10 × 4')]


GEARBOXES = chapter(
    'gear', 'Gearboxes',
    parts=[
        labeled(part('gearbox_bottom', PRINTED, GEARBOX_BOTTOMS_ON_THE_BENCH[0], steps=[0]), 'gearbox bottom'),
        labeled(part('gearbox_bottom', PRINTED, GEARBOX_BOTTOMS_ON_THE_BENCH[1], steps=[0]), 'the same again'),
        labeled(dict(GEARBOX_BOTTOM[FRONT], steps=[1], ex=[0, 0, 40]), 'front'),
        labeled(dict(GEARBOX_BOTTOM[REAR], steps=[1], ex=[0, 0, 40]), 'rear'),
        *shown_in(as_context(GEARBOX_BOTTOM.values()), [2, 3]),
        *_labeled_gears(FRONT, [2], (0, 0, 46)),
        named('ring gear', _top_of_ring_gear(FRONT), [2], (0, 0, 46)),
        *shown_in(_gears(REAR), [2], (0, 0, 46)),
        *shown_in(_gears(FRONT) + _gears(REAR), [3], (0, 0, 40)),
        named('front: ring gear on the left', _top_of_ring_gear(FRONT), [3], (0, 0, 40)),
        named('rear: ring gear on the right', _top_of_ring_gear(REAR), [3], (0, 0, 40)),
        *shown_in(as_context(GEARBOX_BOTTOM.values()), [4]),
        labeled(dict(GEARBOX_TOP[FRONT], steps=[4], ex=[0, 0, 40]), 'top from plate 4'),
        labeled(dict(GEARBOX_TOP[REAR], steps=[4], ex=[0, 0, 40]), 'top from plate 5'),
    ],
    steps=[
        step((62, 26), ['gb_ins'], fit=around([0, 236, 34], 72), old=[]),
        step((-32, -30), ['gb_low'], fit=around([0, 13, 14], 190), old=[]),
        step((-50, 40), fit=around([0, 142, 42], 66), old=[]),
        step((-90, 62), fit=around([0, 13, 20], 178), old=[], marks=[['Front', [0, 178, 0]], ['Rear', [0, -152, 0]]]),
        step((-42, 26), ['gb_end', 'gb_mid', 'gbr_end', 'gbr_mid'], fit=around([0, 13, 40], 176), old=[]),
    ])

# ---- the suspension arms and the hubs. The loose pieces lie in front of the car, each in its own axes
ARM_BENCH_AT = add(CAR_ORIGIN, (0, 215, 60))
HUB_BENCH_X = 46
REAR_HUB_SMALL_BEARING_X = 4.5
REAR_HUB_BIG_BEARING_X = BIG_BEARING_X + WHEEL_AXLE_ON_REAR_HUB_X


def _rear_hub_set(side):
    """A rear hub with its bearings and the wheel's axle."""
    turn = rear_hub_turn(side)
    bearing_turn = times(turn, Z_ALONG_X)
    return [REAR_HUB[side],
            part('sx_small', ALUMINUM, on_rear_hub(side, REAR_HUB_SMALL_BEARING_X), turn=bearing_turn),
            part('sx_big', ALUMINUM, on_rear_hub(side, REAR_HUB_BIG_BEARING_X), turn=bearing_turn),
            part('sx_axle', AXLE, on_rear_hub(side, WHEEL_AXLE_ON_REAR_HUB_X), turn=turn)]


REAR_HUB_SET = {side: _rear_hub_set(side) for side in SIDES}


def _front_arms_on_the_bench(number):
    steps = [number]
    return [
        labeled(part('arm_front_low_right', PRINTED, (-42, -24, 0), steps=steps), 'front lower arm'),
        labeled(part('arm_ball', ARM_BALL, (-42 + 84.97, -24, -2.5), steps=steps), 'ball, printed in'),
        labeled(part('arm_front_up', PRINTED, (-42, 26, 0), steps=steps), 'front upper arm'),
        part('arm_ball', ARM_BALL, (-42 + 82.99, 26, 1.2), steps=steps),
    ]


def _bearings_on_the_bench(number):
    """A front and a rear hub side by side, seen from their inner side."""
    steps = [number]

    def pushed_in(mesh, color, hub_y, x, from_x, turn=Z_ALONG_X):
        return part(mesh, color, (x, hub_y, 0), turn=turn, apart=(from_x, 0, 0), steps=steps)

    front, rear = -HUB_BENCH_X, HUB_BENCH_X
    return [
        labeled(part('st_hub_right', PRINTED, (0, front, 0), steps=steps), 'front hub'),
        labeled(pushed_in('sx_small', ALUMINUM, front, SMALL_BEARING_X, -26), 'small bearing first'),
        labeled(pushed_in('sx_big', ALUMINUM, front, BIG_BEARING_X, -42), 'big bearing'),
        labeled(pushed_in('sx_axle', AXLE, front, 0, -66, turn=None), 'wheel axle'),
        labeled(part('rear_hub', PRINTED, (0, rear, 0), steps=steps), 'rear hub, arrows to the front'),
        pushed_in('sx_small', ALUMINUM, rear, REAR_HUB_SMALL_BEARING_X, -26),
        pushed_in('sx_big', ALUMINUM, rear, REAR_HUB_BIG_BEARING_X, -42),
        pushed_in('sx_axle', AXLE, rear, WHEEL_AXLE_ON_REAR_HUB_X, -66, turn=None),
    ]


def _arms_go_on(number, end, arm_of, balls_too):
    """The arms of both sides come in from outside."""
    steps = [number]
    pieces = shown_in(as_context(GEARBOX[end]), steps)
    for side in SIDES:
        for level, label in ((UPPER, 'upper arm'), (LOWER, 'lower arm')):
            moved = [arm_of[level, side]] + ([ARM_BALL_OF[level, side]] if balls_too else [])
            pieces += shown_in(moved, steps, (side * 34, 0, 0), label if side == RIGHT else None)
    return pieces


def _hubs_go_on(number, end, arms, hub_of, axle_y, label):
    steps = [number]
    pieces = shown_in(as_context(GEARBOX[end]) + as_context(arms), steps)
    for side in SIDES:
        on_right = side == RIGHT
        pieces += shown_in(hub_of[side], steps, (side * 44, 0, 0), label if on_right else None)
        pieces += shown_in([drive_shaft(side, axle_y)], steps, (side * 22, 0, 0), 'drive shaft' if on_right else None)
    return pieces


FRONT_HINGES = ['ar_low_end', 'ar_low_mid', 'ar_up_end', 'ar_up_mid']
REAR_HINGES = ['arr_low_end', 'arr_low_mid', 'arr_up_end', 'arr_up_mid']

ARMS = chapter(
    'arms', 'Suspension arms and hubs',
    parts=(_front_arms_on_the_bench(0) + _bearings_on_the_bench(1) + _arms_go_on(2, FRONT, FRONT_ARM, True)
           + _arms_go_on(3, REAR, REAR_ARM, False)
           + _hubs_go_on(4, FRONT, FRONT_ARMS, HUB, HUB_Y, 'hub’s own arm, raised ring up')
           + _hubs_go_on(5, REAR, REAR_ARMS, REAR_HUB_SET, REAR_AXLE_Y, 'rear hub, arrows to the front')),
    steps=[
        step((-62, 46), fit=around([0, 0, 0], 60), at=ARM_BENCH_AT),
        step((-150, 22), fit=around([-20, 0, 0], 80), at=ARM_BENCH_AT),
        step((38, 14), FRONT_HINGES, fit=around([0, 156, 18], 112), old=[]),
        step((-38, 14), REAR_HINGES, fit=around([0, -130, 18], 112), old=[]),
        step((-40, 18), ['st_king', 'st_king2'], fit=around([56, 150, 12], 92), old=FRONT_HINGES),
        step((-32, 16), ['arr_hub', 'arr_hubn', 'arr_hub2', 'arr_hubn2'], fit=around([56, -130, 12], 92), old=REAR_HINGES),
    ])

# ---- the shocks. The one-piece mount and the mount on its riser hold them in the same place
ONE_PIECE_ON_THE_BENCH = (-48, 173.25, 100)
MOUNT_ON_THE_BENCH = (48, 173.25, 104)
RISER_ON_THE_BENCH = (48, 173.25, 84)
assert add(RISER_AT, (0, 0, 10)) == SHOCK_MOUNT_AT
FRONT_SHOCK_SCREWS = ['sm_m4', 'sm_scr', 'sm_nut', 'sm_low', 'sm_lown']
REAR_SHOCK_SCREWS = ['smr_m4', 'smr_scr', 'smr_nut', 'smr_low', 'smr_lown']

SHOCKS = chapter(
    'shocks', 'Shocks',
    parts=[
        labeled(part('shock_mount_one', PRINTED, ONE_PIECE_ON_THE_BENCH, steps=[0]), 'one piece'),
        labeled(part('shock_mount', PRINTED, MOUNT_ON_THE_BENCH, steps=[0]), 'mount'),
        labeled(part('shock_riser', PRINTED, RISER_ON_THE_BENCH, steps=[0]), '10 mm riser'),
        *shown_in(as_context(GEARBOX[FRONT]), [1, 2]),
        *shown_in(as_context([SHOCK_MOUNT[FRONT]]), [2]),
        labeled(dict(SHOCK_MOUNT[FRONT], steps=[1], ex=[0, 0, 30]), 'shock mount'),
        named('inner hole', on_arm(FRONT, LOWER, RIGHT, (45.48, 17.8, -1.8)), [2]),
        named('inner hole', on_arm(REAR, LOWER, RIGHT, (44.97, -17.8, -1.85)), [3]),
        *shown_in(as_context(FRONT_ARMS), [2]),
        *shown_in(FRONT_SHOCKS, [2], (0, 30, 0), 'shock'),
        *shown_in(as_context(GEARBOX[REAR] + REAR_ARMS), [3]),
        *shown_in([SHOCK_MOUNT[REAR]], [3], (0, 0, 30)),
        *shown_in(REAR_SHOCKS, [3], (0, -30, 0), 'shock'),
    ],
    steps=[
        step((150, 24), fit=around([0, 173, 102], 92), old=[]),
        step((150, 34), ['sm_m4'], fit=around([0, 172, 66], 62), old=[]),
        step((62, 20), FRONT_SHOCK_SCREWS[1:], fit=around([0, 180, 26], 112), old=['sm_m4']),
        step((-62, 24), REAR_SHOCK_SCREWS, fit=around([0, -150, 34], 112), old=[]),
    ])
