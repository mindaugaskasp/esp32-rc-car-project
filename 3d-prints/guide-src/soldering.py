# Draws the brass heat inserts with their grooves, and the soldering iron with its brass insert tip and temperature screen.
# Outer sizes of the inserts: Ruthex RX-M3x5.7 and RX-M4x8.1. The grooves run opposite ways in the two bands, as on the
# real ones; their number and depth, the thread and the whole iron are drawn by eye.
import math

from solids import FULL_TURN
from solids import band
from solids import box
from solids import circle
from solids import lathe
from solids import quad
from solids import turned

GROOVE_SLOPE = math.tan(math.radians(30))
POINTS_A_TOOTH = 4              # two on its crest, two in the groove
STEPS_ALONG_A_BAND = 4


# ---- heat inserts: the wide end at height 0, the narrow end up

def _ring(radius_at, height, twist, points):
    angles = [FULL_TURN * point / points + twist for point in range(points)]
    return [[radius_at(point) * math.cos(angle), radius_at(point) * math.sin(angle), height]
            for point, angle in enumerate(angles)]


def _between(rings):
    """The skin of a closed row of rings, from each to the next and from the last to the first."""
    triangles = []
    for here, there in zip(rings, rings[1:] + rings[:1]):
        for point in range(len(here)):
            after = (point + 1) % len(here)
            triangles += quad(here[point], here[after], there[after], there[point])
    return triangles


def insert(radius, groove, narrow, bands, length, bore, pitch, teeth):
    """bands: (from height, to height, way of the grooves). bore: the thread's largest radius."""
    points = teeth * POINTS_A_TOOTH
    waist = radius - groove

    def smooth(value):
        return lambda point: value

    def toothed(point):
        return radius if point % POINTS_A_TOOTH < 2 else waist

    rings, twist = [_ring(smooth(waist), 0, 0, points)], 0
    for low, high, way in bands:
        rings.append(_ring(smooth(waist), low, twist, points))
        for step in range(STEPS_ALONG_A_BAND + 1):
            height = low + (high - low) * step / STEPS_ALONG_A_BAND
            turn = twist + way * GROOVE_SLOPE * (height - low) / radius
            rings.append(_ring(toothed, height, turn, points))
        twist = turn
        rings.append(_ring(smooth(waist), high, twist, points))
    rings += [_ring(smooth(value), height, twist, points)
              for value, height in ((narrow, bands[-1][1] + .15), (narrow, length - .2), (narrow - .2, length))]
    turns = int((length - .4) / pitch)
    for number in range(turns):
        height = length - .2 - number * pitch
        rings += [_ring(smooth(bore), height, twist, points), _ring(smooth(bore - .6 * pitch), height - pitch / 2, twist, points)]
    rings.append(_ring(smooth(bore + .1), 0, twist, points))
    return _between(rings)


INSERTS = {
    'i_m3': lambda: insert(2.3, .28, 2.02, [(.12, 1.6, 1), (2.28, 3.53, -1)], 5.7, 1.5, .5, 22),
    'i_m4': lambda: insert(3.15, .34, 2.77, [(.15, 2.27, 1), (3.24, 5.02, -1)], 8.1, 2.0, .7, 26),
}


# ---- the iron: its tip's shoulder at height 0, the handle up, the screen toward the picture

SCREEN_FACES = math.radians(-62)        # the direction the steps with the iron are seen from
SCREEN_FRONT = 9.4                      # from the iron's middle
SCREEN_LOW, SCREEN_HIGH = 35, 51
SCREEN_HALF_WIDTH = 7
# of a seven-segment digit: a on top, on clockwise, g in the middle
SEGMENTS = {'0': 'abcdef', '2': 'abged', '4': 'fgbc', 'C': 'afed'}


def _lathe_upward(profile, sides):
    """A lathe takes its profile downward on the outside; these are written from the bottom up."""
    return lathe(profile[::-1], sides)


def insert_tip():
    return _lathe_upward([(0, -4.2), (.9, -4.2), (1.2, -3.8), (1.2, 0), (2.45, 0), (2.6, .15), (2.6, 4.6), (2.25, 4.9), (2.25, 5.5),
                          (2.6, 5.8), (2.6, 6.6), (2.25, 6.9), (2.25, 7.5), (2.6, 7.8), (3.4, 9.4), (3.4, 14), (0, 14)], 48)


def sleeve_and_nut():
    sleeve = _lathe_upward([(3.4, 12), (4.1, 12), (4.4, 12.3), (4.4, 20), (3.4, 20)], 40)
    nut = band(circle(4.2, 6), circle(6.3, 6), 18, 22.5)
    return sleeve + nut


def handle():
    return _lathe_upward([(0, 22.5), (5.4, 22.5), (6.2, 23), (8.6, 32), (8.6, 54), (8.1, 55),
                          (8.1, 84), (8.6, 85), (8.6, 97), (7.4, 100), (0, 100)], 48)


def grip_and_cable():
    ribs = [(radius, 55 + 4 * number + up) for number in range(7)
            for radius, up in ((8.9, .4), (9.3, 1), (9.3, 3.2), (8.9, 3.8))]
    grip = _lathe_upward([(8, 55)] + ribs + [(8, 84)], 48)
    return grip + _lathe_upward([(0, 100), (3.2, 100), (2.6, 108), (1.8, 110), (1.8, 171), (0, 171)], 20)


def _toward_the_picture(triangles):
    return turned(triangles, SCREEN_FACES)


def screen():
    return _toward_the_picture(box((3, -SCREEN_HALF_WIDTH, SCREEN_LOW), (SCREEN_FRONT, SCREEN_HALF_WIDTH, SCREEN_HIGH)))


def _digit(sign, left, bottom, width, height, stroke):
    """A lit digit on the screen, as flat bars. left runs along y, bottom along z."""
    middle, top, right = bottom + height / 2, bottom + height, left + width
    half = stroke / 2
    bars = {
        'a': (left, right, top - stroke, top), 'd': (left, right, bottom, bottom + stroke), 'g': (left, right, middle - half, middle + half),
        'f': (left, left + stroke, middle, top), 'b': (right - stroke, right, middle, top),
        'e': (left, left + stroke, bottom, middle), 'c': (right - stroke, right, bottom, middle),
    }
    return [triangle for segment in SEGMENTS[sign] for low_y, high_y, low_z, high_z in [bars[segment]]
            for triangle in box((SCREEN_FRONT - .05, low_y, low_z), (SCREEN_FRONT + .12, high_y, high_z))]


def digits():
    """240 in large digits, and °C under it."""
    lit = [triangle for number, sign in enumerate('240') for triangle in _digit(sign, -5.9 + 4.2 * number, 42.6, 3.4, 6.8, .8)]
    lit += _digit('0', 1.1, 39.3, 1.5, 1.5, .4) + _digit('C', 3.3, 36.6, 2.6, 4.2, .6)
    return _toward_the_picture(lit)


IRON = {
    'iron_tip_m3_0': insert_tip,
    'iron_shaft_0': sleeve_and_nut,
    'iron_handle_0': handle,
    'iron_grip_0': grip_and_cable,
    'iron_screen_0': screen,
    'iron_digits_0': digits,
}
