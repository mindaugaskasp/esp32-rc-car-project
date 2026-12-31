# Draws the bought parts and some hardware from their sizes: drive train, wheels, shocks, motor, paper strip.
# python3 bought_meshes.py   writes them into stl/. Run it after changing a size here, in shaftline.py or in shock.py.
# The other screws, nuts, washers and hex keys exist only as files in stl/.
import math
import os

import numpy as np

import phone
import shaftline
import shock
import soldering
from printfile import read_stl
from solids import FULL_TURN
from solids import STL_FOLDER
from solids import along_x
from solids import along_y
from solids import band
from solids import box
from solids import circle
from solids import cylinder
from solids import lathe
from solids import moved
from solids import open_band
from solids import prism
from solids import quad
from solids import turned
from solids import write_stl
from spec import AXLE_PIN_X

HERE = os.path.dirname(os.path.abspath(__file__))
MOTOR_WITH_GEAR = os.path.join(HERE, 'mesh-sources', 'motor_with_gear.stl')


# ---- drive train

WHEEL_AXLE_X, WHEEL_AXLE_Z = 102.4, -.8         # the wheel end of a drive shaft
GEARBOX_OUTPUT_X, GEARBOX_OUTPUT_Z = 22, 25     # its gearbox end
AXLE_CUP_DEPTH = 5
HEX_ADAPTER_X = 9            # its inner face, from the hub's turning line
WHEEL_NUT_X = 22             # where the nut presses on the rim's hub, from the same line
AXLE_PIN_RADIUS = 1
DRIVE_SHAFT_LENGTH = math.hypot(WHEEL_AXLE_X - AXLE_CUP_DEPTH - GEARBOX_OUTPUT_X, GEARBOX_OUTPUT_Z - WHEEL_AXLE_Z)


def drive_shaft():
    """A dog bone along x: a ball with a cross pin at each end."""
    ball = along_x(cylinder(3.4, -3, 3, 20))
    pin = along_x(prism([(-1, -6), (1, -6), (1, 6), (-1, 6)], -1, 1))
    triangles = along_x(cylinder(1.9, 0, DRIVE_SHAFT_LENGTH, 20))
    for end in (0, DRIVE_SHAFT_LENGTH):
        triangles += moved(ball, (end, 0, 0)) + moved(pin, (end, 0, 0))
    return triangles


def center_shaft(length):
    return along_y(cylinder(shaftline.SHAFT_RADIUS_MM, 0, length, 20))


def coupler():
    inside = circle(shaftline.SHAFT_RADIUS_MM, 24)
    outside = circle(shaftline.COUPLER_RADIUS_MM, 24)
    return along_y(band(inside, outside, 0, shaftline.COUPLER_LENGTH_MM))


def differential():
    """With its big bevel gear, across the car."""
    profile = [(0, -22), (4.5, -22), (4.5, -15), (11, -13), (11, -8), (13, -8), (20, -12), (20, -8.5),
               (13, -3), (13, 2), (11, 2), (11, 13), (4.5, 15), (4.5, 22), (0, 22)]
    triangles = lathe(profile, 40)
    tooth = prism([(13, -.7), (20, -1), (20, 1), (13, .7)], -13.6, -11)
    teeth = 30
    for index in range(teeth):
        triangles += turned(tooth, FULL_TURN * index / teeth)
    return along_x(triangles)


# ---- wheel, with blocks and spokes so its turning can be seen. x is outward

TREAD_BLOCKS_AROUND = 20
TREAD_ROWS = [(-10, 4, 0), (8, 22, .5), (26, 40, 0)]    # (inner x, outer x, shift in parts of a block's pitch)
TREAD_ROOT_RADIUS, TREAD_TIP_RADIUS = 61.5, 65
BLOCK_HALF_ANGLE = .085
BLOCK_TIP_SHARE = .85       # a block narrows to this share of its width


def tread_block(x_from, x_to, angle):
    def at(radius, turn, x):
        return [x, radius * math.cos(turn), radius * math.sin(turn)]

    def rectangle(radius, half_angle, inset):
        return [at(radius, angle - half_angle, x_from + inset), at(radius, angle + half_angle, x_from + inset),
                at(radius, angle + half_angle, x_to - inset), at(radius, angle - half_angle, x_to - inset)]

    root = rectangle(TREAD_ROOT_RADIUS, BLOCK_HALF_ANGLE, 0)
    tip = rectangle(TREAD_TIP_RADIUS, BLOCK_HALF_ANGLE * BLOCK_TIP_SHARE, 1)
    triangles = quad(*tip)
    for side in range(4):
        following = (side + 1) % 4
        triangles += quad(root[side], root[following], tip[following], tip[side])
    return triangles


def tire():
    profile = [(36, -11), (52, -17.5), (60, -15.5), (62, -9.5), (62, 39.5), (60, 45.5), (52, 47.5), (36, 42)]
    triangles = along_x(lathe(profile, 60))
    for index in range(TREAD_BLOCKS_AROUND):
        for x_from, x_to, shift in TREAD_ROWS:
            triangles += tread_block(x_from, x_to, FULL_TURN * (index + shift) / TREAD_BLOCKS_AROUND)
    return triangles


def rim():
    ring = lathe([(33.5, -5), (36.4, -5), (36.4, 40), (33.5, 40)], 48)
    hub = lathe([(2.1, 14), (9, 14), (9, WHEEL_NUT_X), (2.1, WHEEL_NUT_X)], 24)
    spoke = prism([(8, -4), (34.5, -5.5), (34.5, 5.5), (8, 4)], 15, 21)
    triangles = ring + hub
    spokes = 5
    for index in range(spokes):
        triangles += turned(spoke, FULL_TURN * index / spokes)
    return along_x(triangles)


# ---- hex adapter: it sits on the wheel's axle and turns the wheel. Its thickness is a stand-in

def hex_adapter():
    """12 mm across its flats, along x, its outer face against the wheel's hub. A slot in its inner face takes the axle's pin."""
    slot_end = AXLE_PIN_X + AXLE_PIN_RADIUS + .1
    beside_the_slot = _hex_beside_the_slot(slot_end)
    upright = (band(circle(2.5, 24), _six_sided(6 / math.cos(math.pi / 6), 24), slot_end, 14)
               + beside_the_slot + turned(beside_the_slot, math.pi))
    return along_x(turned(upright, math.pi / 2))


def _hex_beside_the_slot(slot_end):
    half_slot, half_width, corner = AXLE_PIN_RADIUS + .1, 6, 6 / math.cos(math.pi / 6)
    outer = [(half_slot, -half_width), (corner / 2, -half_width), (corner * .75, -half_width / 2), (corner, 0),
             (corner * .75, half_width / 2), (corner / 2, half_width), (half_slot, half_width)]
    opening = math.acos(half_slot / 2.5)
    inner = [(2.5 * math.cos(angle), 2.5 * math.sin(angle)) for angle in (opening * step / 3 for step in range(-3, 4))]
    return open_band(inner, outer, HEX_ADAPTER_X, slot_end)


def axle_pin():
    """It lies level in the wheel axle's cross hole, along y, and turns the hex adapter. Its size is a stand-in."""
    return along_y(cylinder(AXLE_PIN_RADIUS, -5, 5, 20))


# ---- the differentials' drive gear, along y: its teeth run in the big bevel gear, its shaft leaves the gearbox

def drive_gear():
    return along_y(lathe([(2.5, 13), (4.5, 13), (7, 20), (7, 26), (2.5, 26)], 26))


# ---- M4 screws and nuts that no file holds, from the ones that a file does

def m4_screw(length_mm):
    """The M4×12 or M4×20 with a shorter or longer plain shank under its head."""
    drawn_mm = 20 if length_mm > 20 else 12
    corners = read_stl(os.path.join(STL_FOLDER, 's_m4x%d.stl' % drawn_mm))
    if length_mm < drawn_mm:
        return _shorter(corners, drawn_mm - length_mm)
    longer_by = length_mm - drawn_mm
    in_thread = (corners[:, :, 2] > .2).all(axis=1)
    corners[in_thread, :, 2] += longer_by
    return np.concatenate([corners, cylinder(2, 0, longer_by + .5, 24)])


def _shorter(corners, by_mm):
    """Its threads are squeezed together, its tip keeps its shape."""
    tip_starts = corners[:, :, 2].max() - .8
    heights = corners[:, :, 2]
    squeezed = heights * (tip_starts - by_mm) / tip_starts
    corners[:, :, 2] = np.where(heights <= 0, heights, np.where(heights < tip_starts, squeezed, heights - by_mm))
    return corners


def m4_lock_nut():
    """The M3 lock nut's shape, 7 across its flats and 5 high."""
    return read_stl(os.path.join(STL_FOLDER, 'n_m3.stl')) * (7 / 5.5, 7 / 5.5, 5 / 4)


def wheel_nut():
    """The nut on a wheel axle's thread, along x."""
    return along_x(moved(m4_lock_nut().tolist(), (0, 0, WHEEL_NUT_X)))


# ---- the phone's screen and cameras. Its body is a file

def _on_the_phone(outline, from_y, to_y):
    """A flat piece on one of the phone's faces. outline: points (x, z)."""
    return along_y(prism([(x, -z) for x, z in reversed(outline)], from_y, to_y))


def _rounded_plate(left, right, low, high, radius):
    corners = [(right - radius, high - radius, 0), (left + radius, high - radius, 1), (left + radius, low + radius, 2),
               (right - radius, low + radius, 3)]
    return [(x + radius * math.cos(angle), z + radius * math.sin(angle)) for x, z, quarter in corners
            for angle in ((quarter + step / 5) * math.pi / 2 for step in range(6))]


def _round_plate(middle, radius):
    return [(middle[0] + x, middle[1] + z) for x, z in circle(radius, 28)]


def _on_the_screen(outline, layer):
    """The layers lie on each other, each a little nearer to the viewer."""
    return _on_the_phone(outline, phone.BODY_FRONT_Y - .12 * layer, phone.BODY_FRONT_Y + .3)


def _on_every_lens(radius, height):
    return [triangle for lens in phone.LENSES
            for triangle in _on_the_phone(_round_plate(lens, radius), phone.CAMERA_ISLAND_Y - .3, phone.CAMERA_ISLAND_Y + height)]


PHONE_PIECES = {
    'phone_bezel': lambda: _on_the_screen(_rounded_plate(-80.8, 80.8, 1.8, 76.2, 9), 1),
    'phone_glass': lambda: _on_the_screen(_rounded_plate(-78.3, 78.3, 4.2, 73.8, 7), 2),
    # light falling across a switched-off screen: a broad streak and a narrow one
    'phone_shine': lambda: (_on_the_screen([(-6, 4.2), (14, 4.2), (47, 73.8), (27, 73.8)], 3)
                            + _on_the_screen([(20, 4.2), (25, 4.2), (58, 73.8), (53, 73.8)], 3)),
    'phone_island': lambda: _on_the_screen(_rounded_plate(-75.6, -71, 28, 50, 2.2), 4),
    'phone_lens_rims': lambda: _on_every_lens(5.2, .5),
    'phone_lenses': lambda: _on_every_lens(4.1, .8),
    'phone_flash': lambda: _on_the_phone(_round_plate(phone.FLASH, 2), -.3, .4),
}


# ---- shock, upright: the rod with the lower eye at zero, the body with the upper eye at zero, the spring from zero up

def shock_eye():
    """Its screw lies along y."""
    return [[[x, z, y] for x, y, z in triangle] for triangle in cylinder(4.4, -4, 4, 20)]


def shock_rod():
    seat = shock.LOWER_EYE_TO_SEAT_MM
    rod_end = shock.EYE_TO_EYE_FREE_MM - 38     # 21 mm inside the body at full length, so a gap never shows
    profile = [(0, 4), (1.6, 4), (1.6, 12), (9, 12), (9, seat), (1.6, seat), (1.6, rod_end), (0, rod_end)]
    return lathe(profile, 28) + shock_eye()


def shock_body():
    seat = -shock.UPPER_EYE_TO_SEAT_MM
    profile = [(0, -59), (6, -59), (6, seat), (9.2, seat), (9.2, -36), (6, -36), (6, -13),
               (7.5, -13), (7.5, -6), (2.5, -6), (2.5, -3), (0, -3)]
    return lathe(profile, 28) + shock_eye()


def shock_spring():
    coil_radius, wire_radius, turns = 7.6, 1.1, 6.5
    steps, wire_sides = 150, 8

    def wire_ring(step):
        angle = FULL_TURN * turns * step / steps
        outward = np.array([math.cos(angle), math.sin(angle), 0.])
        upward = np.array([0, 0, 1.])
        center = np.array([coil_radius * math.cos(angle), coil_radius * math.sin(angle), shock.SPRING_FREE_MM * step / steps])
        wire_angles = [FULL_TURN * side / wire_sides for side in range(wire_sides)]
        return [list(center + wire_radius * (math.cos(turn) * outward + math.sin(turn) * upward)) for turn in wire_angles]

    triangles = []
    for step in range(steps):
        here, there = wire_ring(step), wire_ring(step + 1)
        for side in range(wire_sides):
            following = (side + 1) % wire_sides
            triangles += quad(here[side], here[following], there[following], there[side])
    return triangles


# ---- motor and its small gear, along the motor's shaft. The gear's teeth and hub come from an older mesh of both

GEAR_FROM_Z, GEAR_TO_Z = -16.5, -4.5
TOUCHING_MM = 1e-6


def pinion():
    motor_with_gear = read_stl(MOTOR_WITH_GEAR)
    heights = motor_with_gear[:, :, 2]
    in_gear = (heights.min(1) >= GEAR_FROM_Z - TOUCHING_MM) & (heights.max(1) <= GEAR_TO_Z + TOUCHING_MM)
    return motor_with_gear[in_gear]


def motor():
    can = cylinder(18, 0, 50, 96)
    neck = cylinder(6.5, -4, 0, 48)
    shaft = cylinder(1.6, -17, 0, 24)
    return can + neck + shaft


# ---- the metal steering links' pieces. Along x, with the joint's screw along z. The ball head's sizes are read off photos

def ball_head():
    """Its ball's middle is zero. The shank points along x."""
    eye = band(circle(3, 32), circle(4.6, 32), -2.1, 2.1)
    neck = box((3.6, -2.35, -2.1), (7.6, 2.35, 2.1))
    shank = moved(along_x(cylinder(2.75, 0, 8.2, 24)), (7.3, 0, 0))
    return eye + neck + shank


def ball_of_a_head():
    profile = [(1.55, -3), (1.95, -3), (1.95, -2.21), (2.6, -1.4), (2.95, 0), (2.6, 1.4), (1.95, 2.21), (1.95, 3), (1.55, 3)]
    return lathe(profile, 28)


def link_rod():
    return moved(along_x(cylinder(1.5, 0, 42, 20)), (-21, 0, 0))


def jam_nut():
    """A plain M3 nut, 5.5 across its flats. It starts at zero, against the head's shank."""
    across_corners = 5.5 / math.cos(math.pi / 6)
    return along_x(band(circle(1.5, 24), _six_sided(across_corners / 2, 24), 0, 2.4))


def _six_sided(corner_radius, points):
    """A hexagon's outline with as many points as a circle's, so a band can join them."""
    half_side = math.pi / 6
    outline = []
    for index in range(points):
        angle = FULL_TURN * index / points
        from_flat = (angle % (2 * half_side)) - half_side
        radius = corner_radius * math.cos(half_side) / math.cos(from_flat)
        outline.append((radius * math.cos(angle), radius * math.sin(angle)))
    return outline


# ---- gear-gap step

def hex_key_2_5():
    """The 3 mm key's shape with a thinner bar."""
    return read_stl(os.path.join(STL_FOLDER, 'x_key.stl')) * (2.5 / 3, 1, 2.5 / 3)


def hex_key_1_5():
    """The 3 mm key's shape at half its thickness, and shorter."""
    return read_stl(os.path.join(STL_FOLDER, 'x_key.stl')) * (.5, .6, .6)


def lock_screw():
    """The headless M3 screw in the small gear's collar. Its tip is at zero, its socket at the other end."""
    outside, socket, length, socket_deep = circle(1.5, 24), circle(.87, 24), 4, 1.6
    return prism(outside, 0, length - socket_deep) + band(socket, outside, length - socket_deep, length)


def paper_strip():
    """0.1 mm thick, hanging between the gears: x across it, z along it."""
    return box((-.05, -3.5, -14), (.05, 3.5, 50))


# ---- what the crashes of the finished car hit. Each touches the car at its own zero

def ground():
    return box((-420, -480, -6), (420, 480, 0))


def curb():
    """As high as a wheel's axle. Its face looks to -y."""
    return box((-70, 0, -65), (70, 60, 4))


def low_curb():
    return box((-110, 0, -12), (110, 60, 14))


def post():
    return box((-28, 0, -88), (28, 50, 90))


def wall():
    """Behind the hanging car. Its face looks to -y."""
    return box((-175, 0, -245), (175, 8, 285))


MESHES = {
    'dr_bone': drive_shaft,
    'dr_shaft': lambda: center_shaft(shaftline.ROD_LENGTH_MM),
    'dr_input': lambda: center_shaft(shaftline.INPUT_SHAFT_LENGTH_MM),
    'coupler': coupler,
    'dr_diff': differential,
    'dr_tire': tire,
    'dr_rim': rim,
    'dr_hex': hex_adapter,
    'axle_pin': axle_pin,
    'dr_gear': drive_gear,
    's_m4x8': lambda: m4_screw(8),
    's_m4x10': lambda: m4_screw(10),
    's_m4x25': lambda: m4_screw(25),
    's_m4x30': lambda: m4_screw(30),
    's_m4x35': lambda: m4_screw(35),
    'n_m4': m4_lock_nut,
    'wheel_nut': wheel_nut,
    'ml_head': ball_head,
    'ml_ball': ball_of_a_head,
    'ml_rod': link_rod,
    'ml_nut': jam_nut,
    'sh_rod': shock_rod,
    'sh_body': shock_body,
    'sh_spring': shock_spring,
    'pinion': pinion,
    'motor': motor,
    'x_key25': hex_key_2_5,
    'x_key15': hex_key_1_5,
    'lock_screw': lock_screw,
    'paper': paper_strip,
    **PHONE_PIECES,
    **soldering.INSERTS,
    'x_wall': wall,
    'cr_ground': ground,
    'cr_curb': curb,
    'cr_low_curb': low_curb,
    'cr_post': post,
}

if __name__ == '__main__':
    for mesh_name, draw in MESHES.items():
        write_stl(mesh_name, draw())
    print('wrote', ', '.join(MESHES))
