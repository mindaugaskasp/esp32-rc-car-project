# What the pictures need besides the car's parts: measuring lines, arrows, the points that labels stand on, a screw hole cut
# open, the wires on the board, and the steering posts' bearing. python3 picture_aids.py writes their meshes into stl/.
import math

from drawing import part
from geometry import axes_with_x_along
from geometry import distance
from geometry import from_to
from shaftline import ROD_LENGTH_MM
from solids import along_x
from solids import band
from solids import box
from solids import circle
from solids import cylinder
from solids import lathe
from solids import moved
from solids import open_band
from solids import prism
from solids import write_stl
from spec import SERVO_ARM_X
from spec import SERVO_ARM_LENGTH
from spec import POST_FRONT_ARM_BALL

MEASURE = '#1971c2'
SNOW = '#4dabf7'
SMOOTH = 24
SAME_LENGTH_MM = .06

# ---- measuring lines, by mesh name: (length, how heavy the line is drawn)
SERVO_EAR_X = 52            # the back of the drawn servo's ears, on the spacers, from the car's middle
BALL_HEADS_APART = 58.3
TILT_MEASURED_AT = 40       # a rod end's tilt is measured this far from its ball
TILT_ASIDE = 16             # and must be at least this much to each side
LINES = {
    'line_car_to_arm': (SERVO_ARM_X, 1),
    'line_ear_to_arm': (SERVO_ARM_X - SERVO_EAR_X, .7),
    'line_rod': (ROD_LENGTH_MM, 1.6),
    'line_posts': (2 * POST_FRONT_ARM_BALL[0], 1),
    'line_arm_hole': (SERVO_ARM_LENGTH, .7),
    'line_link': (BALL_HEADS_APART, .8),
    'line_tilt_at': (TILT_MEASURED_AT, .6),
    'line_tilt': (TILT_ASIDE, .6),
}


def _measuring_line(length, weight):
    """Along x from zero, with an arrow head and a crossbar at each end."""
    head = min(5 * weight, length / 3)
    arrow = [(0, 0), (0, head), (1.6 * weight, head)]
    bar = 5 * weight
    thin = .3 * weight
    return (along_x(cylinder(.45 * weight, head, length - head, 12))
            + along_x(lathe(arrow, 16))
            + along_x(lathe([(radius, length - height) for radius, height in arrow[::-1]], 16))
            + box((-thin, -bar, -thin), (thin, bar, thin)) + box((-thin, -thin, -bar), (thin, thin, bar))
            + box((length - thin, -bar, -thin), (length + thin, bar, thin))
            + box((length - thin, -thin, -bar), (length + thin, thin, bar)))


def measure(mesh, start, end, label, steps, up=(0, 0, 1)):
    """A measuring line between two points, with its words."""
    assert abs(distance(start, end) - LINES[mesh][0]) < SAME_LENGTH_MM, (mesh, distance(start, end))
    return dict(part(mesh, MEASURE, start, turn=axes_with_x_along(from_to(start, end), up), steps=steps), lab=label)


# ---- a point on a piece that a label names. It moves with the piece

def named(words, place, steps, apart=(0, 0, 0)):
    return dict(part('label_point', '#2a211f', place, apart=apart, steps=steps), lab=words)


# ---- a screw hole of a bumper cut in half, with the narrow ring that holds the screw. The screw goes in along -y,
# and the cut looks to +x. Sizes as in the printed parts
WALL_MM = 7.2
RING_MM = 2
HOLE_RADIUS = 2.15
RING_RADIUS = 1.5
WALL_HALF_HEIGHT = 11
WALL_DEEP = 9
M4_PITCH_MM = .7
TURNS_THROUGH_RING = 3
HUNG_IN_BY_MM = TURNS_THROUGH_RING * M4_PITCH_MM + .1       # the hanging screw's tip, past the wall's front face
M4_16_MM = 16
HEAD_OFF_THE_WALL_MM = M4_16_MM - HUNG_IN_BY_MM             # where a hanging screw's head stands, from the wall
HALF_CIRCLE_STEPS = 24


def _half_circle(radius):
    angles = [math.pi * step / HALF_CIRCLE_STEPS for step in range(HALF_CIRCLE_STEPS + 1)]
    return [(radius * math.cos(angle), radius * math.sin(angle)) for angle in angles]


def _half_wall_outline():
    """Around the half hole: a rectangle with as many points as the half circle."""
    outline = []
    for x, y in _half_circle(1):
        stretch = min(WALL_HALF_HEIGHT / max(abs(x), 1e-9), WALL_DEEP / max(abs(y), 1e-9))
        outline.append((x * stretch, y * stretch))
    return outline


def _cut_toward_x(triangles):
    """Drawn along z with the cut looking to -y: turned so the hole runs along y and the cut looks to +x."""
    return [[[-y, z, x] for x, y, z in triangle][::-1] for triangle in triangles]


def cut_wall():
    return _cut_toward_x(open_band(_half_circle(HOLE_RADIUS), _half_wall_outline(), 0, WALL_MM))


def cut_ring():
    return _cut_toward_x(open_band(_half_circle(RING_RADIUS), _half_circle(HOLE_RADIUS), WALL_MM - RING_MM, WALL_MM))


# ---- the plug and wire on one of the board's pins. The wire leaves to -x

def board_wire():
    return (box((-1.27, -1.27, -15), (1.27, 1.27, -4))
            + moved(along_x(cylinder(.9, -24, -1.2, 12)), (0, 0, -13.5)))


def bearing_10_20_6():
    """The rings of a steering post's bearing. Its z runs from the seat up."""
    outer = band(circle(8.6, 48), circle(10, 48), 0, 6)
    inner = band(circle(5, 48), circle(6.4, 48), 0, 6)
    return outer + inner + band(circle(6.4, 48), circle(8.6, 48), .4, 5.6)


def snow_arrow():
    """Flat, along x from its middle."""
    return prism([(-45, -5), (15, -5), (15, 5), (-45, 5)], 0, 2) + prism([(15, -14), (45, 0), (15, 14)], 0, 2)


MESHES = {
    **{name: (lambda line=line: _measuring_line(*line)) for name, line in LINES.items()},
    'label_point': lambda: box((-.25, -.25, -.25), (.25, .25, .25)),
    'cut_wall': cut_wall,
    'cut_ring': cut_ring,
    'board_wire': board_wire,
    'post_bearing': bearing_10_20_6,
    'snow_arrow': snow_arrow,
}

if __name__ == '__main__':
    for mesh_name, draw in MESHES.items():
        write_stl(mesh_name, draw())
    print('wrote', ', '.join(MESHES))
