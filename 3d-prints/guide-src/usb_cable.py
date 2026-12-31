# Draws the USB cable that loads the remote's firmware: its plug in the ESP32's port, the cable up and out of the open back.
# Its place is in the remote's axes. The plug's outside is a usual size, not a certain cable's.
import math

from solids import FULL_TURN
from solids import box
from solids import quad

PORT = (120.7, 12, -3.2)        # the middle of the ESP32's USB port, which looks to +x
CABLE_RADIUS = 1.9
SIDES = 14
BEND_RADIUS = 9
BEND_STEPS = 8


def _path():
    """The cable's middle line and its direction: out of the plug, round a bend, then up."""
    x, y, z = PORT
    start = x + 24
    points = [((x + 18, y, z), 0)]
    for step in range(BEND_STEPS + 1):
        turn = math.pi / 2 * step / BEND_STEPS
        points.append(((start + BEND_RADIUS * math.sin(turn), y, z - BEND_RADIUS * (1 - math.cos(turn))), turn))
    points.append(((start + BEND_RADIUS, y, z - 90), math.pi / 2))
    return points


def _ring(middle, turn):
    ring = []
    for side in range(SIDES):
        angle = FULL_TURN * side / SIDES
        across, over = CABLE_RADIUS * math.cos(angle), CABLE_RADIUS * math.sin(angle)
        ring.append([middle[0] + over * math.sin(turn), middle[1] + across, middle[2] + over * math.cos(turn)])
    return ring


def usb_cable():
    x, y, z = PORT
    tongue = box((x - 5, y - 4.1, z - 1.2), (x + 1, y + 4.1, z + 1.2))
    plug = box((x + .8, y - 5.8, z - 3), (x + 18, y + 5.8, z + 3))
    rings = [_ring(middle, turn) for middle, turn in _path()]
    cable = [triangle for here, there in zip(rings, rings[1:]) for side in range(SIDES)
             for triangle in quad(here[side], there[side], there[(side + 1) % SIDES], here[(side + 1) % SIDES])]
    return tongue + plug + cable
