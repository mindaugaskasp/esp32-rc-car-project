# Where the car's weight sits: each group of parts with its grams and its middle, the balance point, and each wheel's load.
# In the car's axes, mm. python3 weights.py prints the sums. The page's map is drawn by markup.weight_map().
from collections import namedtuple

import numpy as np

import car
import chapters
import mesh
from geometry import IDENTITY
from printfile import volume
from spec import CAR_ORIGIN
from spec import HUB_Y
from spec import HUB_Z
from spec import REAR_AXLE_Y
from texts import CAR_KG_WITHOUT_BUMPER

PETG_GRAMS_PER_MM3 = 1.27e-3
WHEEL_RADIUS_MM = 65
WHEEL_MIDDLE_X = 122.5          # the tire's inner side is about 89 from the car's middle, and it is 67 wide
FRONT_AXLE_Y = HUB_Y

# The car as weighed: without front bumper, taken to be without spoiler and phone stand too. Its structure was then an
# earlier set of prints: bottom plate 234, gearboxes 158, arms 118, rear hubs 20, shock mounts 34, steering base 30
CAR_GRAMS = 1000 * CAR_KG_WITHOUT_BUMPER
STRUCTURE_GRAMS_WHEN_WEIGHED = 594

# grams of one drawn piece, by its mesh. Printed solid: from its volume. The rest, and where the figure comes from:
SOLID = {'brace', 'base', 'lid', 'nut', 'holder', 'rail', 'cap', 'guard', 'cover', 'mount', 'st_post_right', 'st_post_left',
         'st_bar', 'st_hub_right', 'st_hub_left', 'st_wheel_link', 'st_servo_link', 'spoiler', 'acc_rail', 'phone_base',
         'knob', 'stand_knob', 'phone_holder', 'phone_jaw'}
GRAMS = {
    # the structure, from its slices
    'floor_front': 106,
    'floor_rear': 119,
    'gearbox_bottom': 56,
    'gearbox_top': 51,
    'gearbox_top_rear': 51,
    'arm_front_low_right': 23.7,
    'arm_front_low_left': 23.7,
    'arm_front_up': 13.1,
    'arm_rear_low_right': 23.9,
    'arm_rear_low_left': 23.9,
    'arm_rear_up': 13.8,
    'rear_hub': 12.1,
    'shock_mount_one': 26,
    'steering_base': 39,
    # shops' and makers' figures for these or like parts
    'battery': 250,
    'motor': 190,
    'esc': 76,
    'sx_servo': 60,
    'sx_servo_arm': 6,
    'board': 12,
    'antenna': 8,
    'phone': 249,
    # steel and carbon, from their sizes
    'spur': 40,
    'pinion': 14,
}
STRUCTURE = {'floor_front', 'floor_rear', 'gearbox_bottom', 'gearbox_top', 'gearbox_top_rear', 'arm_front_low_right',
             'arm_front_low_left', 'arm_front_up', 'arm_rear_low_right', 'arm_rear_low_left', 'arm_rear_up', 'rear_hub',
             'shock_mount_one', 'steering_base'}
# drawn in three pieces, or by the moving car: (grams, middle)
WHEEL_WITH_HEX_AND_AXLE = 181 + 6 + 12
SHOCK = 45
DIFFERENTIAL = 60
DRIVE_SHAFTS_PER_END = 20
CENTER_SHAFT_WITH_COUPLERS = 37
GEARS_Z = 25
QUICK_CONNECT = 50                      # the socket, one adapter, the hand screw and two more M4 screws

Piece = namedtuple('Piece', 'grams middle')
Group = namedtuple('Group', 'name grams middle')
Balance = namedtuple('Balance', 'grams middle front_share left_share wheels height')

# the map's groups: name, the drawn pieces in it (front or rear half of the car only, where a side is given), more pieces
GROUPS = [
    ('Battery in its rail', ['battery', 'rail', 'cap', 'cover'], None, []),
    ('Motor and mount', ['motor', 'mount', 'pinion'], None, []),
    ('Bottom plate, top brace, center shaft', ['floor_front', 'floor_rear', 'brace'], None,
     [Piece(CENTER_SHAFT_WITH_COUPLERS, (0, 13, GEARS_Z))]),
    ('ESC and holder', ['esc', 'holder'], None, []),
    ('Servo-side guard', ['guard'], None, []),
    ('ESP32 box', ['base', 'board', 'lid', 'nut', 'antenna'], None, []),
    ('Steering and servo', ['sx_servo', 'sx_servo_arm', 'steering_base', 'st_post_right', 'st_post_left', 'st_bar',
                            'st_wheel_link', 'st_servo_link'], None, []),
    ('Front gearbox and suspension', ['gearbox_top', 'gearbox_bottom', 'shock_mount_one', 'arm_front_up', 'arm_front_low_right',
                                      'arm_front_low_left', 'st_hub_right', 'st_hub_left'], 'front',
     [Piece(2 * SHOCK, (0, 178, 27)), Piece(DIFFERENTIAL + DRIVE_SHAFTS_PER_END, (0, FRONT_AXLE_Y, GEARS_Z))]),
    ('Rear gearbox and suspension', ['gearbox_top_rear', 'gearbox_bottom', 'shock_mount_one', 'arm_rear_up',
                                     'arm_rear_low_right', 'arm_rear_low_left', 'rear_hub', 'spur'], 'rear',
     [Piece(2 * SHOCK, (0, -152, 27)), Piece(DIFFERENTIAL + DRIVE_SHAFTS_PER_END, (0, REAR_AXLE_Y, GEARS_Z))]),
]
WHEELS = [Piece(WHEEL_WITH_HEX_AND_AXLE, (side * WHEEL_MIDDLE_X, axle, HUB_Z))
          for axle in (FRONT_AXLE_Y, REAR_AXLE_Y) for side in (-1, 1)]
PHONE_STAND = ['acc_rail', 'phone_base', 'stand_knob', 'phone_holder', 'phone_jaw', 'phone']


def _middle(triangles):
    """The middle of a closed mesh's volume."""
    cones = np.einsum('ij,ij->i', triangles[:, 0], np.cross(triangles[:, 1], triangles[:, 2]))
    return (triangles.sum(1) / 4 * cones[:, None]).sum(0) / cones.sum()


def _drawn_pieces():
    """(mesh, Piece) for every drawn part whose weight is known, on the car with its optional printed parts."""
    faces = mesh.all_meshes()
    pieces = []
    for placed in car.whole_car([chapter['id'] for chapter in chapters.CHAPTERS]):
        name = placed['m']
        if name not in SOLID and name not in GRAMS:
            continue
        grams = GRAMS[name] if name in GRAMS else volume(faces[name]) * PETG_GRAMS_PER_MM3
        middle = np.array(placed['r'] or IDENTITY) @ _middle(faces[name]) + placed['t'] - np.array(CAR_ORIGIN)
        pieces.append((name, Piece(grams, middle)))
    return pieces


def _joined(name, pieces):
    grams = sum(piece.grams for piece in pieces)
    middle = sum(np.array(piece.middle, float) * piece.grams for piece in pieces) / grams
    return Group(name, grams, tuple(middle))


def _group(name, meshes, end, more, drawn):
    on_this_end = {None: lambda y: True, 'front': lambda y: y > 0, 'rear': lambda y: y < 0}[end]
    return _joined(name, [piece for mesh_name, piece in drawn
                          if mesh_name in meshes and on_this_end(piece.middle[1])] + more)


def balance(groups):
    whole = _joined('car', groups)
    x, y, z = whole.middle
    front = (y - REAR_AXLE_Y) / (FRONT_AXLE_Y - REAR_AXLE_Y)
    left = .5 - x / (2 * WHEEL_MIDDLE_X)
    wheels = {(end, side): whole.grams * end_share * side_share
              for end, end_share in (('front', front), ('rear', 1 - front))
              for side, side_share in (('left', left), ('right', 1 - left))}
    return Balance(whole.grams, whole.middle, front, left, wheels, z - (HUB_Z - WHEEL_RADIUS_MM))


def weigh(bumper_grams):
    """The groups of the car as it drives, with its bumper: heaviest first, and its balance.

    What the known weights leave of the weighed car is screws, wires and straps, taken to be spread like the rest.
    """
    drawn = _drawn_pieces()
    groups = [_group(*row, drawn) for row in GROUPS]
    known = _joined('known', groups + WHEELS)
    structure_grams = sum(piece.grams for mesh_name, piece in drawn if mesh_name in STRUCTURE)
    known_grams_when_weighed = known.grams - structure_grams + STRUCTURE_GRAMS_WHEN_WEIGHED
    rest = Group('Screws, wires, straps', CAR_GRAMS - known_grams_when_weighed, known.middle)
    assert 50 < rest.grams < 250, 'the parts leave %.0f g of the weighed car for screws and wires' % rest.grams
    bumper = Group('Front bumper on its quick connect', bumper_grams + QUICK_CONNECT, (0, 242, 14))
    groups = sorted(groups + [bumper], key=lambda group: -group.grams)
    everything = groups + [rest] + WHEELS
    # what the owner may add
    extras = {name: _joined(name, [piece for mesh_name, piece in drawn if mesh_name in meshes])
              for name, meshes in (('spoiler', ['spoiler']), ('phone', PHONE_STAND))}
    return groups, rest, balance(everything), {name: balance(everything + [extra]) for name, extra in extras.items()}


if __name__ == '__main__':
    all_groups, others, whole_car, with_extra = weigh(128)
    for group in all_groups + [others]:
        print('%-32s %4.0f g at %s' % (group.name, group.grams, [round(value) for value in group.middle]))
    for label, result in [('car', whole_car)] + list(with_extra.items()):
        print('%-8s %4.0f g, front %.1f %%, left %.1f %%, middle %s, %.0f mm above the ground, wheels %s'
              % (label, result.grams, 100 * result.front_share, 100 * result.left_share,
                 [round(value) for value in result.middle], result.height,
                 {' '.join(key): round(value) for key, value in result.wheels.items()}))
