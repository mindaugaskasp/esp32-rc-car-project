# Checks an STL as it lies on the bed: closed, size, faces leaning outward low down, overhangs by steepness, footprint
# and center of mass.
# python3 meshcheck.py PART_ON_BED.stl ...   (needs numpy)
import os
import struct
import sys
from collections import Counter

import numpy as np

ON_BED_MM = .01
UPRIGHT_BELOW_MM = 1.2          # a face that leans outward lower than this curled up on the printer
POINTS_PER_MM = 1e4             # corners nearer than a ten-thousandth of a millimeter are one point
LEVEL, UPRIGHT = -.9995, -.05   # how far down a face's normal points: a flat ceiling, nearly a wall
OVERHANGS = [                   # (name, the normal's z from, to)
    ('up to 45 deg from vertical', -.7072, UPRIGHT),
    ('45 to 60', -.867, -.7072),
    ('60 to 89', LEVEL, -.867),
    ('flat ceilings', -np.inf, LEVEL),
]


def read_stl(path):
    data = open(path, 'rb').read()
    count = struct.unpack('<I', data[80:84])[0]
    record = np.dtype([('normal', '<3f4'), ('corners', '<9f4'), ('attribute', '<u2')])
    return np.frombuffer(data[84:], dtype=record, count=count)['corners'].reshape(-1, 3, 3).astype(float)


def count_open_edges(triangles):
    points = np.round(triangles * POINTS_PER_MM).astype(np.int64).reshape(-1, 3)
    numbers = np.unique(points, axis=0, return_inverse=True)[1].reshape(-1, 3)
    edges = Counter()
    for first, second, third in numbers:
        for edge in ((first, second), (second, third), (third, first)):
            edges[min(edge), max(edge)] += 1
    return sum(1 for uses in edges.values() if uses != 2)


def volume_and_center(triangles):
    cone_volumes = (triangles[:, 0] * np.cross(triangles[:, 1], triangles[:, 2])).sum(1) / 6
    volume = cone_volumes.sum()
    return volume, (triangles.sum(1) / 4 * cone_volumes[:, None]).sum(0) / volume


def print_footprint(triangles, areas, on_bed, volume, center):
    bed_area = areas[on_bed].sum()
    print('   volume %.0f mm3, center of mass' % volume, np.round(center, 1), '| on the bed %.0f mm2' % bed_area)
    if bed_area:
        bed_center = (triangles[on_bed].mean(1) * areas[on_bed, None]).sum(0) / bed_area
        corners = triangles[on_bed].reshape(-1, 3)[:, :2]
        print('   footprint: center', np.round(bed_center[:2], 1),
              'box', np.round(corners.min(0), 1), np.round(corners.max(0), 1))


def check(path):
    triangles = read_stl(path)
    low, high = triangles.min((0, 1)), triangles.max((0, 1))
    print('==', os.path.basename(path), 'size', np.round(high - low, 2), 'z from', round(low[2], 3))
    print('   open or odd edges', count_open_edges(triangles))

    crosses = np.cross(triangles[:, 1] - triangles[:, 0], triangles[:, 2] - triangles[:, 0])
    areas = np.linalg.norm(crosses, axis=1) / 2
    normals = crosses / (2 * areas[:, None] + 1e-30)
    heights = triangles[:, :, 2] - low[2]
    on_bed = heights.max(1) < ON_BED_MM
    volume, center = volume_and_center(triangles)
    print_footprint(triangles, areas, on_bed, volume, center - [0, 0, low[2]])

    faces_down = (normals[:, 2] < UPRIGHT) & ~on_bed
    leaning = faces_down & (heights.min(1) < UPRIGHT_BELOW_MM) & (normals[:, 2] > -.999)
    print('   leaning outward below %.1f mm: %.1f mm2' % (UPRIGHT_BELOW_MM, areas[leaning].sum()))
    for name, steepest, least in OVERHANGS:
        chosen = faces_down & (normals[:, 2] > steepest) & (normals[:, 2] <= least)
        if chosen.any():
            lowest_points = np.unique(np.round(heights[chosen].min(1), 1))[:10]
            print('   %-27s %7.1f mm2  at z %s' % (name, areas[chosen].sum(), lowest_points))


if __name__ == '__main__':
    for stl_path in sys.argv[1:]:
        check(stl_path)
