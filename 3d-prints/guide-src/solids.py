# Simple solids as lists of triangles, for the parts that are drawn from their sizes, and the STL writer they share.
# A triangle is three [x, y, z] points, in mm. Outlines are lists of (x, y) points; a solid grows from its outline along z.
import math
import os
import struct

import numpy as np

STL_FOLDER = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'stl')
NO_AREA_MM2 = 1e-7
FULL_TURN = 2 * math.pi


def write_stl(name, triangles):
    corners = np.array(triangles, float)
    areas = np.linalg.norm(np.cross(corners[:, 1] - corners[:, 0], corners[:, 2] - corners[:, 0]), axis=1)
    corners = corners[areas > NO_AREA_MM2]
    with open(os.path.join(STL_FOLDER, name + '.stl'), 'wb') as file:
        file.write(b'\0' * 80 + struct.pack('<I', len(corners)))
        for triangle in corners:
            file.write(struct.pack('<12fH', 0, 0, 0, *triangle.reshape(-1), 0))


# ---- ways to lay a solid that was drawn along z

def along_x(triangles):
    return [[[z, x, y] for x, y, z in triangle] for triangle in triangles]


def along_y(triangles):
    return [[[x, z, -y] for x, y, z in triangle] for triangle in triangles]


def moved(triangles, shift):
    return [[[here + step for here, step in zip(point, shift)] for point in triangle] for triangle in triangles]


def turned(triangles, angle):
    """Turned about z."""
    cosine, sine = math.cos(angle), math.sin(angle)
    return [[[x * cosine - y * sine, x * sine + y * cosine, z] for x, y, z in triangle] for triangle in triangles]


# ---- solids

def quad(first, second, third, fourth):
    return [[first, second, third], [first, third, fourth]]


def circle(radius, sides):
    angles = [FULL_TURN * side / sides for side in range(sides)]
    return [(radius * math.cos(angle), radius * math.sin(angle)) for angle in angles]


def prism(outline, bottom, top):
    """A solid between two heights. Its ends are fans from the outline's middle, so the outline must be close to convex."""
    middle = [sum(point[axis] for point in outline) / len(outline) for axis in (0, 1)]
    triangles = []
    for here, there in zip(outline, outline[1:] + outline[:1]):
        triangles += quad([*here, bottom], [*there, bottom], [*there, top], [*here, top])
        triangles.append([[*middle, top], [*here, top], [*there, top]])
        triangles.append([[*middle, bottom], [*there, bottom], [*here, bottom]])
    return triangles


def cylinder(radius, bottom, top, sides):
    return prism(circle(radius, sides), bottom, top)


def band(inner, outer, bottom, top):
    """A closed ring between two outlines with the same number of points."""
    return open_band(inner + inner[:1], outer + outer[:1], bottom, top, ends=False)


def open_band(inner, outer, bottom, top, ends=True):
    """A piece of a ring, from the outlines' first points to their last. ends: close it at both."""
    triangles = []
    for inner_here, inner_next, outer_here, outer_next in zip(inner, inner[1:], outer, outer[1:]):
        triangles += quad([*outer_here, bottom], [*outer_next, bottom], [*outer_next, top], [*outer_here, top])
        triangles += quad([*inner_next, bottom], [*inner_here, bottom], [*inner_here, top], [*inner_next, top])
        triangles += quad([*inner_here, top], [*outer_here, top], [*outer_next, top], [*inner_next, top])
        triangles += quad([*outer_here, bottom], [*inner_here, bottom], [*inner_next, bottom], [*outer_next, bottom])
    if ends:
        triangles += quad([*inner[0], bottom], [*outer[0], bottom], [*outer[0], top], [*inner[0], top])
        triangles += quad([*outer[-1], bottom], [*inner[-1], bottom], [*inner[-1], top], [*outer[-1], top])
    return triangles


def lathe(profile, sides):
    """A closed profile of (radius, height) points, turned about z."""
    def at(point, angle):
        radius, height = point
        return [radius * math.cos(angle), radius * math.sin(angle), height]

    triangles = []
    for here, there in zip(profile, profile[1:] + profile[:1]):
        for side in range(sides):
            start, end = FULL_TURN * side / sides, FULL_TURN * (side + 1) / sides
            triangles += quad(at(here, start), at(there, start), at(there, end), at(here, end))
    return triangles


def box(low, high):
    corners = [[(high if index >> axis & 1 else low)[axis] for axis in range(3)] for index in range(8)]
    faces = [(0, 2, 3, 1), (4, 5, 7, 6), (0, 1, 5, 4), (2, 6, 7, 3), (0, 4, 6, 2), (1, 3, 7, 5)]
    return [triangle for face in faces for triangle in quad(*(corners[corner] for corner in face))]
