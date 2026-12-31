# Draws the two resistors of the remote's battery reading, soldered end to end, with their three wires. Along x, the joint at 0.
import math

from solids import along_x
from solids import along_y
from solids import cylinder
from solids import lathe
from solids import moved

RESISTOR_AT = (-14, 14)
BODY = [(0, -3.4), (.9, -3.4), (1.25, -2.9), (1.25, -1.9), (1.05, -1.4), (1.05, 1.4), (1.25, 1.9), (1.25, 2.9), (.9, 3.4), (0, 3.4)]
BANDS = ((-2.4, 1.3), (-.7, 1.1), (.4, 1.1), (2.4, 1.3))        # (place, radius)
WIRE_RADIUS = .8


def _at_both(triangles):
    return [triangle for x in RESISTOR_AT for triangle in moved(triangles, (x, 0, 0))]


def bodies():
    return _at_both(along_x(lathe(BODY[::-1], 28)))


def bands():
    return _at_both([triangle for place, radius in BANDS for triangle in along_x(cylinder(radius, place - .28, place + .28, 28))])


def leads():
    joint = lathe([(1.1 * math.cos(angle), 1.1 * math.sin(angle)) for angle in (math.pi / 2 * step / 4 for step in range(4, -5, -1))], 16)
    return along_x(cylinder(.3, -21, 21, 10)) + along_x(joint)


RESISTORS = {
    'resistors_0': bodies,
    'resistor_bands_0': bands,
    'resistor_leads_0': leads,
    'wire_plus_0': lambda: along_x(cylinder(WIRE_RADIUS, -34, -20, 14)),
    'wire_ground_0': lambda: along_x(cylinder(WIRE_RADIUS, 20, 34, 14)),
    'wire_sense_0': lambda: moved(along_y(cylinder(WIRE_RADIUS, 0, 26, 14)), (0, -26, 0)),
}
