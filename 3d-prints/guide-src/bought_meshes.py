# Draws the bought parts and some hardware from their sizes: drive train, wheels, shocks, motor, paper strip.
# python3 bought_meshes.py   writes them into stl/. Run it after changing a size here, in shaftline.py or in shock.py.
# The other screws, nuts, inserts, washers and hex keys exist only as files in stl/.
import math
import os

import numpy as np

import shaftline
import shock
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
from solids import prism
from solids import quad
from solids import turned
from solids import write_stl

HERE = os.path.dirname(os.path.abspath(__file__))
MOTOR_WITH_GEAR = os.path.join(HERE, 'mesh-sources', 'motor_with_gear.stl')


# ---- drive train

WHEEL_AXLE_X, WHEEL_AXLE_Z = 102.4, -.8         # the wheel end of a drive shaft
GEARBOX_OUTPUT_X, GEARBOX_OUTPUT_Z = 22, 25     # its gearbox end
AXLE_CUP_DEPTH = 5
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
    hub = lathe([(3, 14), (9, 14), (9, 22), (3, 22)], 24)
    spoke = prism([(8, -4), (34.5, -5.5), (34.5, 5.5), (8, 4)], 15, 21)
    triangles = ring + hub
    spokes = 5
    for index in range(spokes):
        triangles += turned(spoke, FULL_TURN * index / spokes)
    return along_x(triangles)


# ---- the screw that each lower rear arm swings on: head on the frame end's outer face, shank back through the arm

def round_bar_along_y(radius, y_from, y_to, sides=20):
    points = circle(radius, sides)
    triangles = []
    for (x0, z0), (x1, z1) in zip(points, points[1:] + points[:1]):
        triangles.append([(x0, y_from, z0), (x1, y_to, z1), (x1, y_from, z1)])
        triangles.append([(x0, y_from, z0), (x0, y_to, z0), (x1, y_to, z1)])
        triangles.append([(0, y_to, 0), (x1, y_to, z1), (x0, y_to, z0)])
        triangles.append([(0, y_from, 0), (x0, y_from, z0), (x1, y_from, z1)])
    return triangles


def hinge_screw():
    return round_bar_along_y(2.75, 0, 3) + round_bar_along_y(1.5, -46, 0)


# ---- a screw that no file holds: the M4×20 with a longer plain shank under its head

def m4x35():
    corners = read_stl(os.path.join(STL_FOLDER, 's_m4x20.stl'))
    thread_starts = .2
    corners[:, :, 2] += np.where(corners[:, :, 2] > thread_starts, 35 - 20, 0)
    return corners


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


# ---- gear-gap step

def hex_key_2_5():
    """The 3 mm key's shape with a thinner bar."""
    return read_stl(os.path.join(STL_FOLDER, 'x_key.stl')) * (2.5 / 3, 1, 2.5 / 3)


def paper_strip():
    """0.1 mm thick, hanging between the gears: x across it, z along it."""
    return box((-.05, -3.5, -14), (.05, 3.5, 50))


MESHES = {
    'dr_bone': drive_shaft,
    'dr_shaft': lambda: center_shaft(shaftline.ROD_LENGTH_MM),
    'dr_input': lambda: center_shaft(shaftline.INPUT_SHAFT_LENGTH_MM),
    'coupler': coupler,
    'dr_diff': differential,
    'dr_tire': tire,
    'dr_rim': rim,
    'rx_pin': hinge_screw,
    's_m4x35': m4x35,
    'sh_rod': shock_rod,
    'sh_body': shock_body,
    'sh_spring': shock_spring,
    'pinion': pinion,
    'motor': motor,
    'x_key25': hex_key_2_5,
    'paper': paper_strip,
}

if __name__ == '__main__':
    for mesh_name, draw in MESHES.items():
        write_stl(mesh_name, draw())
    print('wrote', ', '.join(MESHES))
