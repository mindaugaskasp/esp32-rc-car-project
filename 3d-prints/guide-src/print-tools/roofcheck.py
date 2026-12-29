# Lists, layer by layer, the printed lines inside a window of a sliced plate and where each has nothing under it.
# python3 roofcheck.py PLATE.gcode X Y HALF_WIDTH Z_FROM Z_TO
#   X, Y, HALF_WIDTH: the window's middle and half its width, in mm on the plate. Z_FROM, Z_TO: heights in mm
import math
import sys
from collections import namedtuple

from gcode import cells_of
from gcode import is_near
from gcode import length
from gcode import read_layers
from gcode import runs_in_the_air

POINT_SPACING_MM = .1
HELD_WITHIN_CELLS = 2
SHORTEST_GAP_MM = .3
STRAIGHT_SHARE = .95        # a stretch is straight when its ends are at least this share of its length apart
SAME_HEIGHT_MM = 1e-6


class Window(namedtuple('Window', 'x y half_width')):
    def holds(self, point):
        return abs(point[0] - self.x) <= self.half_width and abs(point[1] - self.y) <= self.half_width


def described_gap(line, first, end, window):
    stretch = line.points[first:end]
    middle = len(stretch) // 2
    stretch_length, ends_apart = length(stretch), math.dist(stretch[0], stretch[-1])
    is_straight = ends_apart > STRAIGHT_SHARE * stretch_length
    is_held = first > 0 and end < len(line.points)
    return '%s, %.1f mm in the air at x %.1f y %.1f, %s, %s' % (
        line.features[first + middle], stretch_length, stretch[middle][0] - window.x, stretch[middle][1] - window.y,
        'straight' if is_straight else 'bent (ends %.1f mm apart)' % ends_apart,
        'held at both ends' if is_held else 'STARTS OR ENDS IN THE AIR')


def gaps_in(line, below, window):
    held = [is_near(point, below, HELD_WITHIN_CELLS) for point in line.points]
    gaps = []
    for first, end in runs_in_the_air(line.points, held):
        stretch = line.points[first:end]
        if window.holds(stretch[len(stretch) // 2]) and length(stretch) > SHORTEST_GAP_MM:
            gaps.append(described_gap(line, first, end, window))
    return gaps


def print_layer(layer, below, window):
    print('z %.1f' % layer.height)
    lines = [line for line in layer.lines if any(window.holds(point) for point in line.points)]
    for line in lines:
        gaps = gaps_in(line, below, window)
        if gaps:
            across = [point[0] - window.x for point in line.points if window.holds(point)]
            along = [point[1] - window.y for point in line.points if window.holds(point)]
            print('  line of %.0f mm, here x %.1f to %.1f, y %.1f to %.1f: %s'
                  % (length(line.points), min(across), max(across), min(along), max(along), '; '.join(gaps)))
    print('  lines in the window: %d' % len(lines))


def main(path, *numbers):
    x, y, half_width, lowest, highest = (float(number) for number in numbers)
    window = Window(x, y, half_width)
    layers = sorted(read_layers(path, POINT_SPACING_MM), key=lambda layer: layer.height)
    for index, layer in enumerate(layers):
        if lowest - SAME_HEIGHT_MM <= layer.height <= highest + SAME_HEIGHT_MM:
            below = cells_of(layers[index - 1].lines) if index else set()
            print_layer(layer, below, window)


if __name__ == '__main__':
    main(*sys.argv[1:7])
