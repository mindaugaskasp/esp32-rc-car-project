# Finds printed lines of a sliced plate with no plastic within 0.3 mm in the two layers below, and flags a stretch that
# is bent, ends in the air or is a long bridge.
# python3 inair.py PLATE.gcode ...
import math
import sys
from concurrent.futures import ProcessPoolExecutor

from gcode import cell
from gcode import cells_of
from gcode import is_near
from gcode import length
from gcode import read_layers
from gcode import runs_in_the_air

POINT_SPACING_MM = .15
LAYERS_BELOW_MM = .31           # plastic this far down still holds a line up: two layers of 0.15 mm
HELD_WITHIN_CELLS = 2
JOINED_WITHIN_CELLS = 3         # a line's end this near a line of its own layer sticks to it
CLOSED_LINE_MM = .6             # a line whose ends are this near is a loop, so it has no free end

SHORT_ENOUGH_MM = 1.2
SHORT_BEND_MM = 2.5
SHORT_FREE_END_MM = 2
LONG_BRIDGE_MM = 12
STRAIGHT_SHARE = .85            # a stretch is bent when its ends are nearer than this share of its length

MAP_SQUARE_MM = 6               # findings this near each other are reported as one
WORKERS = 5


def kind_of(stretch, has_free_end):
    stretch_length = length(stretch)
    if math.dist(stretch[0], stretch[-1]) < STRAIGHT_SHARE * stretch_length and stretch_length > SHORT_BEND_MM:
        return 'RING/BENT'
    if has_free_end and stretch_length > SHORT_FREE_END_MM:
        return 'FREE END'
    return 'LONG' if stretch_length > LONG_BRIDGE_MM else 'ok'


def findings_in(layer, below):
    """(kind, height, feature, length, middle x, middle y) of each stretch in the air."""
    findings, laid = [], set()
    for line in layer.lines:
        points = line.points
        is_loop = math.dist(points[0], points[-1]) < CLOSED_LINE_MM
        held = [is_near(point, below, HELD_WITHIN_CELLS) for point in points]
        for first, end in runs_in_the_air(points, held):
            stretch = points[first:end]
            if length(stretch) <= SHORT_ENOUGH_MM:
                continue
            starts_free = first == 0 and not is_near(points[0], laid, JOINED_WITHIN_CELLS)
            ends_free = end == len(points) and not is_near(points[-1], laid, JOINED_WITHIN_CELLS)
            middle = [sum(point[axis] for point in stretch) / len(stretch) for axis in (0, 1)]
            findings.append((kind_of(stretch, (starts_free or ends_free) and not is_loop),
                             layer.height, line.features[0], length(stretch), *middle))
        laid.update(cell(point) for point in points)
    return findings


def check_plate(path):
    findings, lower_layers = [], []
    for layer in read_layers(path, POINT_SPACING_MM):
        below = set().union(*(cells for height, cells in lower_layers if height < layer.height - 1e-6))
        if below:
            findings += findings_in(layer, below)
        lower_layers.append((layer.height, cells_of(layer.lines)))
        lower_layers = [lower for lower in lower_layers if lower[0] > layer.height - LAYERS_BELOW_MM]
    return report(path, findings)


def report(path, findings):
    groups = {}
    for finding in findings:
        kind, height, _, _, x, y = finding
        if kind != 'ok':
            groups.setdefault((height, kind, int(x / MAP_SQUARE_MM), int(y / MAP_SQUARE_MM)), []).append(finding)
    fine = sum(finding[0] == 'ok' for finding in findings)
    lines = ['== %s  (%d short straight bridges are fine)' % (path, fine)]
    for height, kind, *square in sorted(groups, key=lambda group: group[:2]):
        group = groups[height, kind, square[0], square[1]]
        lengths = [finding[3] for finding in group]
        features = '/'.join(sorted({finding[2] for finding in group}))
        lines.append('  %-9s z %.1f at x %.0f y %.0f: %d lines, longest %.1f mm, total %.0f mm, %s'
                     % (kind, height, group[0][4], group[0][5], len(group), max(lengths), sum(lengths), features))
    return '\n'.join(lines + ['  ... %d in all' % len(groups)])


if __name__ == '__main__':
    with ProcessPoolExecutor(WORKERS) as workers:
        for plate_report in workers.map(check_plate, sys.argv[1:]):
            print(plate_report)
