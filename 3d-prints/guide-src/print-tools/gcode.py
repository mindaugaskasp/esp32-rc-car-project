# Reads the printed lines of a sliced plate, layer by layer, as points along each line.
import math
from collections import namedtuple

Layer = namedtuple('Layer', 'height lines')     # height in mm above the bed
Line = namedtuple('Line', 'features points')    # points along one unbroken line, and what each belongs to ("Outer wall")

NOT_PART_OF_THE_PRINT = ('Custom', 'Flush', 'Prime tower')
MOVES = ('G1 ', 'G2 ', 'G3 ')
CLOCKWISE_ARC = 'G2 '
SAME_ANGLE = 1e-9


def read_layers(path, point_spacing):
    """The plate's layers from the bed up. A line goes on where only its feature's name changes, as at an overhang."""
    x = y = 0.
    feature = ''
    layers, line = [], None
    for text in open(path):
        if text.startswith('; CHANGE_LAYER'):
            line = None
        elif text.startswith('; Z_HEIGHT'):
            layers.append(Layer(float(text.split(':')[1]), []))
        elif text.startswith('; FEATURE:'):
            feature = text[10:].strip()
        if text[:3] not in MOVES:
            continue
        values = _values(text)
        next_x, next_y = values.get('X', x), values.get('Y', y)
        travels = next_x != x or next_y != y
        if travels and values.get('E', 0) > 0 and feature not in NOT_PART_OF_THE_PRINT:
            if line is None:
                line = Line([], [])
                layers[-1].lines.append(line)
            points = _points_along(text[:3], values, (x, y), (next_x, next_y), point_spacing)
            line.points.extend(points)
            line.features.extend([feature] * len(points))
        elif travels:
            line = None
        x, y = next_x, next_y
    return layers


def _values(text):
    values = {}
    for word in text.split(';')[0].split()[1:]:
        if word[0] in 'XYEIJ':
            values[word[0]] = float(word[1:])
    return values


def _points_along(move, values, start, end, spacing):
    if 'I' not in values and 'J' not in values:
        steps = max(1, int(math.dist(start, end) / spacing))
        return [(start[0] + (end[0] - start[0]) * step / steps, start[1] + (end[1] - start[1]) * step / steps)
                for step in range(steps + 1)]
    center_x, center_y = start[0] + values.get('I', 0), start[1] + values.get('J', 0)
    radius = math.hypot(start[0] - center_x, start[1] - center_y)
    from_angle = math.atan2(start[1] - center_y, start[0] - center_x)
    to_angle = math.atan2(end[1] - center_y, end[0] - center_x)
    if move == CLOCKWISE_ARC and to_angle >= from_angle - SAME_ANGLE:
        to_angle -= 2 * math.pi
    elif move != CLOCKWISE_ARC and to_angle <= from_angle + SAME_ANGLE:
        to_angle += 2 * math.pi
    steps = max(2, int(abs(to_angle - from_angle) * radius / spacing))
    angles = [from_angle + (to_angle - from_angle) * step / steps for step in range(steps + 1)]
    return [(center_x + radius * math.cos(angle), center_y + radius * math.sin(angle)) for angle in angles]


# ---- what holds a line up

CELL_MM = .15


def cell(point):
    return int(point[0] / CELL_MM), int(point[1] / CELL_MM)


def cells_of(lines):
    return {cell(point) for line in lines for point in line.points}


def is_near(point, cells, reach):
    """Whether one of the cells lies within that many cells of the point."""
    column, row = cell(point)
    steps = range(-reach, reach + 1)
    return any((column + across, row + along) in cells for across in steps for along in steps)


def runs_in_the_air(points, held):
    """(first, end) of each stretch of points that nothing holds up."""
    runs, first = [], None
    for index, is_held in enumerate(held + [True]):
        if is_held and first is not None:
            runs.append((first, index))
            first = None
        elif not is_held and first is None:
            first = index
    return runs


def length(points):
    return sum(math.dist(here, there) for here, there in zip(points, points[1:]))
