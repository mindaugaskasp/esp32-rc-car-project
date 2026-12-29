# Vectors, rotation matrices and poses for placing and moving the drawn parts. Plain lists and tuples, no numpy.
# A rotation matrix is three rows. A pose is [rotation, shift]: turn a point by the rotation, then move it by the shift.
from math import cos
from math import sin
from math import sqrt

IDENTITY = [[1, 0, 0], [0, 1, 0], [0, 0, 1]]
HALF_TURN_ABOUT_Z = [[-1, 0, 0], [0, -1, 0], [0, 0, 1]]
Y_UP_Z_TO_REAR = [[1, 0, 0], [0, 0, -1], [0, 1, 0]]        # a part's own y points up and its own z to the rear
Y_DOWN_Z_TO_FRONT = [[1, 0, 0], [0, 0, 1], [0, -1, 0]]
BISECTION_STEPS = 50


# ---- vectors

def add(*vectors):
    return tuple(sum(coordinates) for coordinates in zip(*vectors))


def negated(vector):
    return tuple(-coordinate for coordinate in vector)


def along(start, direction, distance=1.0):
    """The point at a distance from start, measured in lengths of direction."""
    return [point + step * distance for point, step in zip(start, direction)]


def from_to(start, end):
    return [there - here for here, there in zip(start, end)]


def dot(first, second):
    return sum(one * other for one, other in zip(first, second))


def cross(first, second):
    return [first[1] * second[2] - first[2] * second[1],
            first[2] * second[0] - first[0] * second[2],
            first[0] * second[1] - first[1] * second[0]]


def unit(vector):
    return [coordinate / sqrt(sum(other * other for other in vector)) for coordinate in vector]


def distance(first, second):
    return sqrt(sum((one - other) ** 2 for one, other in zip(first, second)))


def rounded(vector, digits):
    return tuple(round(coordinate, digits) for coordinate in vector)


# ---- rotation matrices

def times(first, second):
    return [[sum(first[row][k] * second[k][column] for k in range(3)) for column in range(3)] for row in range(3)]


def transposed(matrix):
    return [[matrix[column][row] for column in range(3)] for row in range(3)]


def turned(matrix, vector):
    return [dot(matrix[row], vector) for row in range(3)]


def turn_about_x(angle):
    return [[1, 0, 0], [0, cos(angle), -sin(angle)], [0, sin(angle), cos(angle)]]


def tilt_x_toward_z(angle):
    return [[cos(angle), 0, -sin(angle)], [0, 1, 0], [sin(angle), 0, cos(angle)]]


def turn_about_z(angle):
    """Counterclockwise seen from above."""
    cosine, sine = cos(angle), sin(angle)
    return [[cosine, -sine, 0], [sine, cosine, 0], [0, 0, 1]]


def columns(x_axis, y_axis, z_axis):
    """The rotation that takes a part's own x, y and z to these three directions."""
    return [[x_axis[row], y_axis[row], z_axis[row]] for row in range(3)]


def _square_to(direction, near):
    """The unit vector nearest to `near` that stands square on the unit vector `direction`."""
    return unit(along(near, direction, -dot(near, direction)))


def axes_with_z_along(direction):
    z_axis = unit(direction)
    x_axis = unit(cross([0, 1, 0], z_axis)) if abs(z_axis[1]) < .99 else [1, 0, 0]
    return columns(x_axis, cross(z_axis, x_axis), z_axis)


def axes_with_x_along(direction, near_z):
    """Turns a part so its +x points along direction and its +z stays near near_z."""
    x_axis = unit(direction)
    z_axis = _square_to(x_axis, near_z)
    return columns(x_axis, cross(z_axis, x_axis), z_axis)


def axes_with_y_from_to(start, end, near_z):
    """Turns a part so its +y points from start to end and its +z stays near near_z."""
    y_axis = unit(from_to(start, end))
    z_axis = _square_to(y_axis, near_z)
    return columns(cross(y_axis, z_axis), y_axis, z_axis)


def spun_about_z(point, center, angle):
    """The point turned about the upright line through center."""
    return along(center, turned(turn_about_z(angle), from_to(center, point)))


# ---- poses

def pose(rotation, point, goes_to):
    """Turned by rotation, with point ending up at goes_to."""
    return [rotation, [goes_to[row] - dot(rotation[row], point) for row in range(3)]]


def turn_between(axes_at_rest, axes_moved):
    """The rotation that takes a part lying along one set of axes to the other."""
    return times(axes_moved, transposed(axes_at_rest))


def posed(a_pose, point):
    return along(turned(a_pose[0], point), a_pose[1])


def then(second, first):
    """One pose for the two in a row: first, then second."""
    return [times(second[0], first[0]), posed(second, first[1])]


# ---- solving

def root(function, low, high):
    """Where the function crosses zero between low and high, by halving."""
    at_low = function(low)
    for _ in range(BISECTION_STEPS):
        middle = (low + high) / 2
        at_middle = function(middle)
        if (at_middle > 0) == (at_low > 0):
            low, at_low = middle, at_middle
        else:
            high = middle
    return (low + high) / 2
