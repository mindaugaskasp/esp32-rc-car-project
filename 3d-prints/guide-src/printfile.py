# The printed parts as the guide draws them, read from the print file: which object each guide mesh is, and how that object lies in the part's own axes.
# python3 printfile.py fit PLATE "OBJECT NAME" OWN_AXES.stl [PIECE]   prints the table row for a new part, or for one whose outer size changed
import itertools
import math
import os
import struct
import sys
from collections import namedtuple

import numpy as np

from threemf import ThreeMF

HERE = os.path.dirname(os.path.abspath(__file__))
PRINT_FILE = os.path.join(HERE, '..', 'esp32-rc-car.3mf')

# An object's mesh is stored around the middle of its bounding box, lying as it prints. A row takes it to the part's own axes:
#   turns   quarter turns and others, in degrees about x, y or z, applied in this order
#   middle  where the middle of the stored bounding box ends up, in mm
#   size    the stored bounding box, in mm. A part whose outer size changed may have a new middle, so the build stops until its row is fitted again
#   piece   for an object that holds several loose pieces: which one, counted from the largest. Without it the row means the whole object
Printed = namedtuple('Printed', 'plate object turns middle size piece', defaults=(None,))

PRINTED = {
    'lid':            Printed(20, 'Lid',                          [('x', 180)],              (-0.931, 7.3529, 34.2),      (36.138, 102.4342, 17.2)),
    'nut':            Printed(20, 'Antenna nut',                  [],                        (0, 0, 1),                   (13.8564, 12, 2)),
    'brace':          Printed(17, 'Brace',                        [],                        (5.5, 132, 6.3),             (41, 264, 12.6)),
    'holder':         Printed(18, 'ESC holder',                   [],                        (7, 0, 13),                  (82.6, 82.2, 26)),
    'rail':           Printed(16, 'Battery rail',                 [('z', 90)],               (-42.5, 0.5, 24.35),         (171, 65, 48.7)),
    'cap':            Printed(16, 'Battery frame',                [],                        (-42.25, 3, 5.5),            (65.5, 108, 11)),
    'guard':          Printed(22, 'Servo-side guard',             [('y', -90)],              (67.05, -0.85, 13.6),        (52.8, 142.7, 33.1)),
    'cover':          Printed(22, 'Edge cover',                   [('x', 90), ('z', 90)],    (-78.1, 0.25, 1.7),          (132.5, 22.6, 6.2)),
    'mount':          Printed(15, 'Motor mount',                  [('x', -90)],              (0.25, -55, 20.1988),        (43.5, 45.3976, 52)),
    'base':           Printed(19, 'ESP32 box',                    [],                        (6.5, 7.3529, 19.15),        (43.0762, 121.8342, 38.3)),
    'phone_holder':   Printed(34, 'Phone holder',                 [('x', 90)],               (0, -1.2, 33.5012),          (44, 78.9976, 26.4)),
    'phone_jaw':      Printed(34, 'Phone jaw',                    [('x', 90)],               (0, -10.45, -23.75),         (44, 56.5, 31.9)),
    'st_post_right':  Printed(13, 'Steering post, right',         [('x', 180)],              (5.5162, 9.7814, -0.25),     (39.0324, 49.308, 12.5)),
    'st_post_left':   Printed(13, 'Steering post, left',          [('x', 180)],              (-0.2912, 10.2177, -0.25),   (28.5824, 48.4354, 12.5)),
    'st_bar':         Printed(13, 'Steering bar',                 [],                        (0, 1.8951, 2.8),            (91.6, 11.7902, 5.6)),
    'sx_spacers':     Printed(13, 'Spacer 1',                     [],                        (0.0016, 0, 0.75),           (6.7969, 6.7984, 1.5), piece=0),
    'st_hub_right':   Printed( 8, 'Front hub, right',             [('y', -90)],              (-0.9, -8.2988, 0),          (41.6, 41.5974, 17.8)),
    'st_hub_left':    Printed( 8, 'Front hub, left',              [('x', 90), ('z', 90)],    (0.9, -8.2988, 0),           (41.5974, 41.6, 17.8)),
    'st_servo_link':  Printed(21, 'Servo link, ball printed in',  [],                        (0, 0.0013, 7.9988),         (12.6, 74.0374, 15.9976), piece=0),
    'st_servo_link_2': Printed(21, 'Servo link, both balls printed in', [],                   (0, 0.0013, 7.9988),         (12.6, 74.0374, 15.9976), piece=0),
    'st_ball_upright': Printed(21, 'Servo link, both balls printed in', [],                   (0, 0, 0),                   (6, 8.5979, 8.5956), piece=1),
    'gearbox_top':    Printed( 4, 'Front gearbox top',            [('x', 180)],              (0, -2.5, 12.5),             (55, 65, 25)),
    'bumper':         Printed(24, 'Front bumper',                 [('z', -45)],              (0, 58.4787, 0),             (223.0516, 223.0516, 24)),
    'spoiler':        Printed(31, 'Rear spoiler',                 [('x', 170)],              (0, -18.185, -0.6829),       (160, 54.0004, 101.239)),
    'acc_rail':       Printed(34, 'Accessory rail',               [],                        (5.45, 3.15, 6.5),           (63.1, 33.5, 13)),
    'phone_base':     Printed(34, 'Phone base, for the rail',     [],                        (7.5, 3.725, 28.6),          (59, 26.15, 40)),
    'stand_knob':     Printed(34, 'Hand screw knob',              [],                        (0, 0, 4.3),                 (9.8636, 10, 8.6)),
    'knob':           Printed(23, 'Front hand screw knob',        [('y', 180)],              (0, 0, 3.3),                 (15.7018, 14, 6.6)),
    'st_wheel_link':  Printed(14, 'Wheel link, balls printed in', [],                        (0.005, 0, 4),               (15.99, 74.295, 8), piece=0),
    'st_ball_in':     Printed(14, 'Wheel link, balls printed in', [],                        (0, 0, 0.25),                (8.5999, 8.5914, 5.5), piece=1),
    'st_spacer_tall': Printed(14, 'Tall spacer',                  [],                        (0, 0, 1),                   (6.8, 6.8, 2)),
    'st_half_ball':   Printed(21, 'Half ball',                    [],                        (0, 0, 1.5),                 (8.8, 8.8, 3)),
    'offroad_bumper': Printed(25, 'Off-road bumper body',        [('x', 180), ('z', 45)],   (0, 27.2359, 8),             (218.8696, 218.8696, 40)),
    'grille_guard':   Printed(26, 'Tube guard',                  [('x', -90), ('y', -45)],  (0.0018, -3, 21.4286),       (233.6228, 233.6178, 6)),
    'cable_clip':     Printed(26, 'Cable clip',                  [('y', -90)],              (0, -23.2, 21.95),           (31.1, 65.6, 9)),
    'shovel_v':       Printed(27, 'V snow shovel',                [('x', 180), ('z', -135)], (0, 51.86, -8.8),            (243.0468, 243.0468, 100)),
    'screw_knob':     Printed(27, 'Screw knob',                   [('y', 180)],              (0, 0, 4),                   (20.2358, 20.2358, 8)),
    'plough_frame':   Printed(28, 'Plow push frame',              [],                        (0, 31.1555, 2.5),           (226, 88.689, 17)),
    'plough_mount':   Printed(28, 'Plow mount',                   [('x', -90)],              (0, 32.7508, -14.65),        (166, 53.3, 65.5016)),
    'plough_swivel':  Printed(28, 'Plow swivel',                  [('y', 180)],              (0, -1.75, 4.25),            (81, 50.5, 20.5)),
    'plough_blade':   Printed(29, 'Plow blade half 1',            [('x', 180), ('y', -90)],  (86.25, -11.0314, 53.3022),  (96.6964, 41.9372, 172.5)),
    'plough_edge':    Printed(30, 'Plow edge strip 1',            [],                        (86.25, 12, 3),              (172.5, 24, 6)),
    'shock_mount':    Printed(11, 'Shock mount 1',                [('x', 90)],               (0, -2, 12.5),               (70, 25, 15)),
    'shock_mount_one': Printed(10, 'Shock mount, one piece 1',    [('x', 90)],               (0, -2, 7.5),                (70, 35, 15)),
    'shock_riser':    Printed(11, 'Riser 10 mm 1',                [],                        (0, -1, 5),                  (40, 13, 10)),
    'floor_front':    Printed( 1, 'Bottom plate, front half',     [],                        (0, 73, 0),                  (150, 210, 20)),
    'floor_front_servo': Printed( 2, 'Bottom plate, front half, shorter servo posts', [],    (0, 73, 0),                  (150, 210, 20)),
    'floor_rear':     Printed( 3, 'Bottom plate, rear half',      [('x', 180)],              (0, -44.5, -5),              (150, 215, 10)),
    'clamp_bar_front': Printed(15, 'Motor clamp bar, front',      [],                        (0, 0, 1.3),                 (29.2, 15, 2.6)),
    'clamp_bar_rear': Printed(15, 'Motor clamp bar, rear',        [],                        (0, 0, 1.3),                 (29.2, 15, 2.6)),
    'motor_stop':     Printed(15, 'Motor stop',                   [],                        (-1.2325, -1.251, 4.3),      (10.665, 13.138, 8.6)),
    'servo_spacer_2': Printed( 2, 'Servo spacer 2 mm 1',          [],                        (0, 0.2, 1),                 (7.2, 9.4, 2)),
    'servo_spacer_5': Printed( 2, 'Servo spacer 5 mm 1',          [],                        (0, 0.2, 2.5),               (7.2, 9.4, 5)),
    'gearbox_bottom': Printed( 4, 'Front gearbox bottom',         [],                        (0, -2.5, -12.5),            (55, 65, 25)),
    'gearbox_top_rear': Printed( 5, 'Rear gearbox top',           [('y', 180)],              (0, -2.5, 12.5),             (55, 65, 25)),
    'arm_front_low_right': Printed( 6, 'Front lower arm, right',  [],                        (43.385, 2.4, 0.75),         (99.17, 35.2, 14.5), piece=0),
    'arm_front_low_left': Printed( 6, 'Front lower arm, left',    [],                        (-43.385, 2.4, 0.75),        (99.17, 35.2, 14.5), piece=0),
    'arm_ball':       Printed( 6, 'Front lower arm, right',       [],                        (0, 0, 0),                   (10.1982, 10.1982, 8), piece=1),
    'arm_rear_low_right': Printed( 7, 'Rear lower arm, right',    [],                        (39.25, -2.4, 0.75),         (90.9, 35.2, 14.5)),
    'arm_rear_low_left': Printed( 7, 'Rear lower arm, left',      [],                        (-39.25, -2.4, 0.75),        (90.9, 35.2, 14.5)),
    'arm_front_up':   Printed( 6, 'Front upper arm 1',            [('x', 180)],              (42.995, 0, 0),              (95.99, 29.6, 10.4), piece=0),
    'arm_rear_up':    Printed( 7, 'Rear upper arm 1',             [],                        (39.2, 0, 0.9),              (88.4, 30, 9.8)),
    'rear_hub':       Printed( 9, 'Rear hub 1',                   [('y', -90)],              (-0.1, 0, 0),                (60, 25.2, 19.2)),
    'steering_base':  Printed(12, 'Steering base',                [],                        (0, -1.5, 17.55),            (108, 41, 35.1)),
    'steering_cover': Printed(12, 'Steering cover plate',         [],                        (0.005, 0, 2),               (95.99, 15.995, 4)),
    'front_socket':   Printed(23, 'Front socket',                 [],                        (0, 7.25, -1.5),             (63, 14.5, 26.2)),
    'front_adapter':  Printed(23, 'Adapter 1',                    [('x', 180)],              (0, 9.925, 3),               (66.5, 18.85, 36)),
    'rear_bumper':    Printed(32, 'Rear step bumper',            [('x', -90)],              (0, 59.5, -5.3),             (236, 49.4, 17)),
    'rear_adapter':   Printed(33, 'Rear adapter',                [('x', 180)],              (0, 25.515, 5.5),            (91, 50.97, 41)),
    'rear_socket':    Printed(33, 'Rear socket',                 [],                        (0, 7.25, -1.5),             (63, 14.5, 26.2)),
    'rear_knob':      Printed(33, 'Rear hand screw knob',        [],                        (0, 0, 16),                  (19.7074, 19.9952, 32)),
    'wall_bracket':   Printed(35, 'Wall bracket',                 [('x', 90)],               (0, -3, -41.1),              (116, 117.8, 62)),
}

# Objects on a chapter's plate that the guide draws through another object: each is a second copy of the object named beside it
COPIES = {
    'Adapter 2': 'Adapter 1',
    'Adapter 3': 'Adapter 1',
    'Adapter 4': 'Adapter 1',
    'Spacer 2': 'Spacer 1',
    'Spacer 3': 'Spacer 1',
    'Spacer 4': 'Spacer 1',
    'Spacer 5': 'Spacer 1',
    'Spacer 6': 'Spacer 1',
    'Screw knob 2': 'Screw knob',
    'Plow blade half 2': 'Plow blade half 1',
    'Plow edge strip 2': 'Plow edge strip 1',
    'Shock mount, one piece 2': 'Shock mount, one piece 1',
    'Shock mount 2': 'Shock mount 1',
    'Riser 10 mm 2': 'Riser 10 mm 1',
    'Servo spacer 2 mm 2': 'Servo spacer 2 mm 1',
    'Servo spacer 5 mm 2': 'Servo spacer 5 mm 1',
    'Rear gearbox bottom': 'Front gearbox bottom',
    'Front upper arm 2': 'Front upper arm 1',
    'Rear upper arm 2': 'Rear upper arm 1',
    'Rear hub 2': 'Rear hub 1',
}

# Objects on a chapter's plate that the guide leaves out
NOT_DRAWN = {
    'Riser 12.5 mm',
    'Servo spacer 1 mm 1',
    'Servo spacer 1 mm 2',
    'Servo spacer 3 mm 1',
    'Servo spacer 3 mm 2',
    'Antenna nut, 1 dot',
    'Antenna nut, 1 dot (2)',
    'Antenna nut, 2 dots',
    'Antenna nut, 2 dots (2)',
    'Antenna nut, 3 dots',
    'Antenna nut, 3 dots (2)',
    'Antenna washer',
    'Antenna washer (2)',
    *('M3 washer %d' % number for number in range(1, 9)),
}

SAME_SHAPE_MM = 0.05        # a fitted part may lie this far from its print-file object
SAME_SIZE_MM = 0.001
EXACT_TURN = 1e-4           # a rotation matrix this close to a turn in whole degrees is that turn
FITTED_ANGLES = range(-175, 181, 5)


def rotation(turns):
    matrix = np.eye(3)
    for axis, degrees in turns:
        matrix = _turn(axis, degrees) @ matrix
    return matrix


def _turn(axis, degrees):
    # whole quarter turns stay exact
    cosine = {0: 1, 90: 0, 180: -1, 270: 0}.get(degrees % 360, math.cos(math.radians(degrees)))
    sine = {0: 0, 90: 1, 180: 0, 270: -1}.get(degrees % 360, math.sin(math.radians(degrees)))
    first, second = {'x': (1, 2), 'y': (2, 0), 'z': (0, 1)}[axis]
    matrix = np.eye(3)
    matrix[first, first] = matrix[second, second] = cosine
    matrix[second, first] = sine
    matrix[first, second] = -sine
    return matrix


def bounding_box(triangles):
    points = triangles.reshape(-1, 3)
    return points.min(0), points.max(0)


def volume(triangles):
    return float(np.einsum('ij,ij->i', triangles[:, 0], np.cross(triangles[:, 1], triangles[:, 2])).sum() / 6)


def stored_piece(print_file, plate, object_name, piece):
    """The triangles a row means, moved so the middle of their bounding box is the origin."""
    object_id = print_file.object_id(plate, object_name)
    if piece is None:
        triangles = print_file.triangles(object_id)
    else:
        triangles = _by_size(print_file.shells(object_id))[piece]
    low, high = bounding_box(triangles)
    return triangles - (low + high) / 2


def _by_size(shells):
    """Largest first. Pieces of one size follow each other by their place, lowest x, then y, then z."""
    def key(shell):
        low, high = bounding_box(shell)
        return (-round(volume(shell), 1), tuple(np.round((low + high) / 2, 2)))
    return sorted(shells, key=key)


def own_axes(print_file, name):
    row = PRINTED[name]
    stored = stored_piece(print_file, row.plate, row.object, row.piece)
    low, high = bounding_box(stored)
    if np.abs((high - low) - row.size).max() > SAME_SIZE_MM:
        raise SystemExit(
            'The outer size of %r on plate %d changed from %s to %s mm, so its middle may have moved.\n'
            'Export the part in its own axes and fit its row in printfile.py again:\n'
            '  python3 printfile.py fit %d "%s" OWN_AXES.stl%s'
            % (row.object, row.plate, _numbers(row.size), _numbers(high - low), row.plate, row.object,
               '' if row.piece is None else ' %d' % row.piece))
    return stored @ rotation(row.turns).T + row.middle


def printed_meshes():
    """Every drawn printed part as triangles in its own axes, by its guide mesh name."""
    print_file = ThreeMF(PRINT_FILE)
    return {name: own_axes(print_file, name) for name in PRINTED}


def check_print_file(print_file, chapter_plates):
    """Every row finds its object, and each object on a plate that a chapter prints is drawn, a copy of a drawn one, or left out on purpose."""
    for row in PRINTED.values():
        print_file.object_id(row.plate, row.object)
    drawn = {(row.plate, row.object) for row in PRINTED.values()}
    for number in chapter_plates:
        for object_id, name in print_file.plate(number).objects:
            if (number, name) in drawn or name in NOT_DRAWN:
                continue
            if name not in COPIES:
                raise SystemExit(
                    'Plate %d of the print file holds %r, which the guide does not know.\n'
                    'Give it a row in PRINTED, or name it in COPIES or NOT_DRAWN (printfile.py).' % (number, name))
            _check_copy(print_file, number, object_id, name)


def _check_copy(print_file, plate, object_id, name):
    drawn_on = {row.plate for row in PRINTED.values() if row.object == COPIES[name]}
    original_plate = plate if plate in drawn_on else min(drawn_on)
    original = print_file.triangles(print_file.object_id(original_plate, COPIES[name]))
    copy = print_file.triangles(object_id)
    if copy.shape != original.shape or np.abs(copy - original).max() > SAME_SIZE_MM:
        raise SystemExit('Plate %d: %r is no longer a copy of %r, and the guide draws only the second.'
                         % (plate, name, COPIES[name]))


def plates_of(mesh_names):
    return {PRINTED[name].plate for name in mesh_names if name in PRINTED}


# ---- fitting a row: the print file's piece against an STL of the same export in the part's own axes

def read_stl(path):
    data = open(path, 'rb').read()
    count = struct.unpack('<I', data[80:84])[0]
    record = np.dtype([('normal', '<3f4'), ('corners', '<9f4'), ('attribute', '<u2')])
    return np.frombuffer(data[84:], dtype=record, count=count)['corners'].reshape(-1, 3, 3).astype(float)


def best_rotation(stored, own):
    """The rotation that takes the stored points nearest to their own-axes partners (Kabsch)."""
    covariance = (stored - stored.mean(0)).T @ (own - own.mean(0))
    left, _, right = np.linalg.svd(covariance)
    mirrored = np.sign(np.linalg.det(right.T @ left.T))
    return right.T @ np.diag([1, 1, mirrored]) @ left.T


def turns_of(matrix):
    """The shortest list of turns in whole degrees that makes this rotation: one turn, or a quarter turn and then one more."""
    single = [[(axis, degrees)] for axis in 'xyz' for degrees in FITTED_ANGLES]
    quarter = [[(axis, degrees)] for axis in 'xyz' for degrees in (90, -90, 180)]
    for turns in [[]] + single + [first + second for first, second in itertools.product(quarter, single)]:
        if np.abs(rotation(turns) - matrix).max() < EXACT_TURN:
            return turns
    raise SystemExit('The part is turned by something other than whole steps of 5 degrees:\n%s' % matrix)


def fit(plate, object_name, own_axes_stl, piece=None):
    stored = stored_piece(ThreeMF(PRINT_FILE), plate, object_name, piece)
    own = read_stl(own_axes_stl)
    if stored.shape != own.shape:
        raise SystemExit('%r has %d triangles and the STL %d: they are not the same export.'
                         % (object_name, len(stored), len(own)))
    stored_points, own_points = stored.reshape(-1, 3), own.reshape(-1, 3)
    turns = turns_of(best_rotation(stored_points, own_points))
    turned = stored_points @ rotation(turns).T
    middle = np.round((own_points - turned).mean(0), 4)
    leftover = np.linalg.norm(turned + middle - own_points, axis=1).max()
    if leftover > SAME_SHAPE_MM:
        raise SystemExit('%r and the STL are not the same shape: %.3f mm apart at the worst point.'
                         % (object_name, leftover))
    low, high = bounding_box(stored)
    row = 'Printed(%d, %r, %r, (%s), (%s)%s)' % (plate, object_name, turns, _numbers(middle), _numbers(high - low),
                                                '' if piece is None else ', piece=%d' % piece)
    return row, leftover


def _numbers(values):
    return ', '.join(('%.4f' % (float(value) + 0)).rstrip('0').rstrip('.') for value in values)


if __name__ == '__main__':
    if len(sys.argv) < 5 or sys.argv[1] != 'fit':
        raise SystemExit('python3 printfile.py fit PLATE "OBJECT NAME" OWN_AXES.stl [PIECE]')
    fitted_row, fitted_leftover = fit(int(sys.argv[2]), sys.argv[3], sys.argv[4],
                                      int(sys.argv[5]) if len(sys.argv) > 5 else None)
    print(fitted_row)
    print('largest distance between the two: %.5f mm' % fitted_leftover)
