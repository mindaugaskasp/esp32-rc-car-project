# How the page plays each crash of crash.py: how the car moves, what it hits, and which parts come loose or are colored.
# Seconds count from the scene's start. Places are in the page's axes. A picture of the order in which parts give, not a simulation.
import math
from collections import namedtuple

import numpy as np

import crash
import drivetrain
import mesh
import phone
from geometry import add
from spec import CAR_ORIGIN

HIT = 1.6
SETTLED = 2.4
LOOSE = 3.0
SCENE_ENDS = 5.5
MOVE_KEYS = 12                          # a fall or a skid as this many straight pieces

DROP_MM = 170
SKID_MM = 230
LANDING_DEGREES = 9
UPSIDE_DOWN_FROM, UPSIDE_DOWN_AT_HIT = 60, 160
CAR_MIDDLE = np.array([0, 132, -30.])

GROUND, CURB, LOW_CURB, POST = 'cr_ground', 'cr_curb', 'cr_low_curb', 'cr_post'
OBSTACLE = '#8f8a86'
GROUND_GRAY = '#c9c3bd'
QUARTER_TURN = [[0, 1, 0], [-1, 0, 0], [0, 0, 1]]           # a curb's face turned to face the car's side
BELOW = (0, 0, -1)
HALF_TURN = [[-1, 0, 0], [0, -1, 0], [0, 0, 1]]

AXLE_Y = {'front': 271.8, 'rear': -7.8}
AXLE_Z = -50.8
WHEEL_X, TIRE_OUTSIDE_X, TIRE_MM = 122, 156, 65
FOOT_Z = AXLE_Z - TIRE_MM
LOW_CURB_HIT_Z = FOOT_Z + 12
BUMPER_END = (138, 345, -28)
SPOILER_TIP = (80, -49, 43)

WHEEL_BEARINGS = ['sx_small', 'sx_big', 'sx_axle']
WHEEL = ['axle_pin', 'dr_tire', 'dr_rim', 'dr_hex', 'wheel_nut']
SERVO_LINK_SET = ['st_servo_link', 'st_half_ball']
SHOCK_SET = ['shock_mount_one', 'sh_rod', 'sh_body', 'sh_spring']
LEFT_OUT = ['acc_rail', 'phone_base', 'stand_knob', 'knob', 'phone_holder', 'phone_jaw', *sorted(phone.MESHES)]

RIGHT_HUB = {'front': 'st_hub_right', 'rear': 'rear_hub'}

# Meshes that come loose together: moved by `way` and turned by `degrees` about `axis` through `point`
Loose = namedtuple('Loose', 'meshes end right way point axis degrees starts ends', defaults=(HIT, LOOSE))
# push_from: the side of the hit that the push comes from. view: the camera's turn and height, the middle of the picture
# and half its height
Scene = namedtuple('Scene', 'hit push_from axis moves turns things loose view steer', defaults=(None,))


def rotation(axis, degrees):
    x, y, z = np.array(axis, float) / np.linalg.norm(axis)
    skew = np.array([[0, -z, y], [z, 0, -x], [-y, x, 0]])
    angle = math.radians(degrees)
    return np.eye(3) + math.sin(angle) * skew + (1 - math.cos(angle)) * skew @ skew


def on_moved_car(point, axis, degrees, shift=(0, 0, 0)):
    return rotation(axis, degrees) @ (np.array(point, float) - CAR_MIDDLE) + CAR_MIDDLE + shift


def _keys(way_at):
    """way_at(share of the time to the hit) as straight pieces."""
    return [[round(HIT * k / MOVE_KEYS, 3), [round(float(value), 1) for value in way_at(k / MOVE_KEYS)]]
            for k in range(MOVE_KEYS + 1)]


def _after_hit(*keys):
    return [[seconds, [round(float(value), 1) for value in shift]] for seconds, shift in keys]


def _view(end, height, half_height=195):
    return (40 if end == 'front' else -40, height), (40, AXLE_Y[end] - (45 if end == 'front' else -45), -20), half_height


def _wheel_comes_off(end, way, axis, degrees):
    return Loose([RIGHT_HUB[end]] + WHEEL_BEARINGS + WHEEL, end, True, way, (102, AXLE_Y[end], AXLE_Z), axis, degrees)


def _landing(end):
    toward = 1 if end == 'front' else -1
    axis = (-toward, .7, 0)
    hit = (WHEEL_X, AXLE_Y[end], FOOT_Z)
    ground = on_moved_car(hit, axis, LANDING_DEGREES)
    flat = ground[2] - FOOT_Z
    return Scene(
        hit, BELOW, axis,
        _keys(lambda share: (0, 0, DROP_MM * (1 - share ** 2))) + _after_hit((SETTLED, (0, 0, flat))),
        [[0, LANDING_DEGREES], [HIT, LANDING_DEGREES], [SETTLED, 0]],
        [(GROUND, (0, 132, ground[2]), None)],
        [Loose(SHOCK_SET, end, False, (0, 0, 20), (0, AXLE_Y[end], 0), (1, 0, 0), -9 * toward)],
        _view(end, 12))


def _curb(end):
    toward = 1 if end == 'front' else -1
    hit = (WHEEL_X, AXLE_Y[end] + toward * TIRE_MM, AXLE_Z)
    if end == 'front':
        loose = [Loose(SERVO_LINK_SET, None, False, (16, 0, 24), (60, 180, -10), (1, 0, 0), 24, 2.2, 3.4)]
        steer = [[HIT, 0], [2.1, 20]]
    else:
        loose, steer = [_wheel_comes_off(end, (30, 16, 0), (0, 0, 1), 24)], None
    return Scene(
        hit, (0, toward, 0), (0, 0, 1),
        _keys(lambda share: (0, -toward * SKID_MM * (1 - share), 0)) + _after_hit((SETTLED, (0, toward * 8, 0))),
        [[0, 0], [HIT, 0], [SETTLED, -5 * toward]],
        [(GROUND, (0, 132, FOOT_Z), None), (CURB, hit, None if end == 'front' else HALF_TURN)],
        loose, _view(end, 24), steer)


def _sideways(end):
    hit = (TIRE_OUTSIDE_X, AXLE_Y[end], LOW_CURB_HIT_Z)
    return Scene(
        hit, (1, 0, 0), (0, 1, 0),
        _keys(lambda share: (-SKID_MM * (1 - share), 0, 0)) + _after_hit((2.1, (0, 0, 22)), (2.9, (0, 0, 0))),
        [[0, 0], [HIT, 0], [2.1, 10], [2.9, 0]],
        [(GROUND, (0, 132, FOOT_Z), None), (LOW_CURB, hit, QUARTER_TURN)],
        [_wheel_comes_off(end, (20, 0, 8), (0, 1, 0), 22)], _view(end, 16))


def _head_on(_end):
    return Scene(
        BUMPER_END, (0, 1, 0), (0, 0, 1),
        _keys(lambda share: (0, -SKID_MM * (1 - share), 0)) + _after_hit((SETTLED, (0, 14, 0))),
        [[0, 0], [HIT, 0], [SETTLED, -7]],
        [(GROUND, (0, 132, FOOT_Z), None), (POST, BUMPER_END, None)],
        [Loose(['bumper', 'front_adapter'], None, False, (0, 16, 0), (0, 302, -28), (0, 0, 1), -11)],
        ((4, 32), (40, 252, -30), 195))


def _lowest(axis, degrees, without, whole_car):
    faces = mesh.all_meshes()
    lowest = 0
    for piece in whole_car + drivetrain.on_page():
        if piece['m'] in without:
            continue
        points = faces[piece['m']].reshape(-1, 3) @ np.array(piece['r'] or np.eye(3), float).T + piece['t']
        moved = (points - CAR_MIDDLE) @ rotation(axis, degrees).T + CAR_MIDDLE
        lowest = min(lowest, moved[:, 2].min())
    return lowest


def _roll_over(_end, whole_car):
    axis = (0, 1, 0)
    ground = on_moved_car(SPOILER_TIP, axis, UPSIDE_DOWN_AT_HIT)[2]
    upside_down = ground - _lowest(axis, 180, LEFT_OUT + ['antenna', 'antenna_nut', 'spoiler'], whole_car)
    turns = [[0, UPSIDE_DOWN_FROM], [HIT, UPSIDE_DOWN_AT_HIT], [2.6, 180]]
    return Scene(
        SPOILER_TIP, BELOW, axis,
        _keys(lambda share: (-90 * (1 - share), 0, DROP_MM * (1 - share ** 2))) + _after_hit((2.6, (24, 0, upside_down))),
        turns, [(GROUND, (0, 132, ground), None)],
        [Loose(['antenna'], None, False, (0, 0, 0), (-43.8, 211.2, 48), (0, 1, 0), -72, 1.05, HIT + .2),
         Loose(['spoiler'], None, False, (-8, -16, -26), (0, -38, 0), (0, 1, 0), -8, HIT, 2.6)],
        ((-40, 16), (0, 90, -10), 215))


PLAYED = {'landing': _landing, 'curb': _curb, 'sideways': _sideways, 'head_on': _head_on}

# where the label of a part points
LABEL_AT = {
    'arm_front': (62, 272, -58), 'arm_rear': (62, -8, -58), 'lower_front': (62, 272, -58), 'lower_rear': (62, -8, -58),
    'upper_front': (62, 272, -14), 'upper_rear': (62, -8, -14), 'top_front': (12, 259, -4), 'top_rear': (12, 5, -4),
    'plate_front': (24, 291, -56), 'plate_rear': (24, -27, -56), 'hub_front': (102, 272, -50), 'hub_rear': (101, -8, -50),
    'servo_link': (61, 181, -9), 'servo': (50, 161, -38), 'antenna': (-18, 211, 48), 'spoiler': (30, -51, 40),
    'inserts': (12, -21, -36), 'bumper': (100, 338, -30), 'adapter': (24, 318, -20), 'bottom_front': (12, 291, -36),
}
SHOCK_MOUNT_AT = {'front': (20, 294, 25), 'rear': (20, -30, 25)}


def _numbers(pieces, meshes, end, right):
    """The numbers of the pieces that these meshes draw at this end of the car, all or only on the right."""
    middle_y = (AXLE_Y['front'] + AXLE_Y['rear']) / 2
    return [number for number, piece in enumerate(pieces)
            if piece['m'] in meshes and (end is None or (piece['t'][1] > middle_y) == (end == 'front'))
            and (not right or piece['t'][0] > 0)]


def _loose_for_page(loose, whole_car, drive):
    tracks = dict(d=[[loose.starts, [0, 0, 0]], [loose.ends, list(loose.way)]],
                  a=[[loose.starts, 0], [loose.ends, loose.degrees]], ax=[list(loose.point), list(loose.axis)])
    found = dict(car=_numbers(whole_car, loose.meshes, loose.end, loose.right),
                 drive=_numbers(drive, loose.meshes, loose.end, loose.right))
    assert found['car'], loose
    return dict(found, tk=tracks)


def _mark_for_page(one_crash, key, words, rank, whole_car):
    part = crash.PARTS[key]
    is_mount = key == 'mount'
    end = one_crash.end if is_mount else part.end
    numbers = _numbers(whole_car, part.meshes, end, part.right)
    assert numbers, key
    return dict(words=words, rank=rank, bought=part.bought, car=numbers,
                at=list(SHOCK_MOUNT_AT[end] if is_mount else LABEL_AT[key]))


def _for_page(one_crash, whole_car, drive):
    scene = (_roll_over(one_crash.end, whole_car) if one_crash.kind == 'roll_over'
             else PLAYED[one_crash.kind](one_crash.end))
    (azimuth, elevation), middle, half_height = scene.view
    return dict(
        name=one_crash.name, len=SCENE_ENDS, hitAt=HIT, hit=list(scene.hit), **{'from': list(scene.push_from)},
        car=dict(d=scene.moves, a=scene.turns, ax=[CAR_MIDDLE.tolist(), list(scene.axis)], even=1),
        steer=scene.steer, test=crash.shown_test(one_crash),
        things=[dict(m=name, c=GROUND_GRAY if name == GROUND else OBSTACLE,
                     t=[round(float(value), 1) for value in place], r=turn) for name, place, turn in scene.things],
        loose=[_loose_for_page(loose, whole_car, drive) for loose in scene.loose],
        marks=[_mark_for_page(one_crash, *mark, whole_car) for mark in crash.marks(one_crash)],
        hide=_numbers(whole_car, LEFT_OUT, None, False),
        view=dict(azimuth=azimuth, elevation=elevation, center=list(middle), halfHeight=half_height, halfWidth=half_height))


def for_page(whole_car):
    drive = drivetrain.on_page()
    return [_for_page(one_crash, whole_car, drive) for one_crash in crash.CRASHES]
