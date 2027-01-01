# Draws the remote's resistors with their color codes: the one on the green light's leg, and the two of the battery reading,
# soldered end to end, with their three wires. Along x; the two have their joint at 0.
import math

from solids import along_x
from solids import along_y
from solids import cylinder
from solids import lathe
from solids import moved

SIDES = 32
BODY = [(0, -3.4), (.75, -3.4), (1.08, -3.2), (1.25, -2.85), (1.25, -1.95), (1.14, -1.6), (1.02, -1.3),
        (1.02, 1.3), (1.14, 1.6), (1.25, 1.95), (1.25, 2.85), (1.08, 3.2), (.75, 3.4), (0, 3.4)]
BAND_HALF_WIDTH = .27
BANDS = ((-2.4, 1.28), (-.85, 1.05), (.1, 1.05), (2.4, 1.28))        # (place, radius): two digits, zeros, tolerance
WIRE_RADIUS = .8

BODY_COLOR = '#dcc096'
BAND_COLORS = dict(black='#1b1a19', brown='#6a3b18', orange='#ea6a14', yellow='#f0c419', gold='#b08a2e')
CODE_330_OHM = ('orange', 'orange', 'brown', 'gold')
CODE_100_KILOHM = ('brown', 'black', 'yellow', 'gold')

PAIR_AT = [(-14, 0, 0), (14, 0, 0)]
LIGHT_AT = [(8.29, -1.1, -8.6)]        # on the longer leg of power_led_1, in the light's own frame


def _at(places, triangles):
    return [triangle for place in places for triangle in moved(triangles, place)]


def _bodies(places):
    return _at(places, along_x(lathe(BODY[::-1], SIDES)))


def _bands(places, code, color):
    rings = [cylinder(radius, place - BAND_HALF_WIDTH, place + BAND_HALF_WIDTH, SIDES)
             for (place, radius), band_color in zip(BANDS, code) if band_color == color]
    return _at(places, [triangle for ring in rings for triangle in along_x(ring)])


def _drawn_resistor(name, places, code):
    """Every mesh of a resistor, as name: (color, how to draw it). Each color of its code is a mesh of its own."""
    bands = {'%s_%s_0' % (name, color): (BAND_COLORS[color], lambda color=color: _bands(places, code, color)) for color in dict.fromkeys(code)}
    return {'%s_0' % name: (BODY_COLOR, lambda: _bodies(places)), **bands}


def leads():
    joint = lathe([(1.1 * math.cos(angle), 1.1 * math.sin(angle)) for angle in (math.pi / 2 * step / 4 for step in range(4, -5, -1))], 16)
    return along_x(cylinder(.3, -21, 21, 10)) + along_x(joint)


PAIR = _drawn_resistor('resistors', PAIR_AT, CODE_100_KILOHM)
LIGHT = _drawn_resistor('light_resistor', LIGHT_AT, CODE_330_OHM)

MESHES = {
    **{name: draw for name, (_, draw) in {**PAIR, **LIGHT}.items()},
    'resistor_leads_0': leads,
    'wire_plus_0': lambda: along_x(cylinder(WIRE_RADIUS, -34, -20, 14)),
    'wire_ground_0': lambda: along_x(cylinder(WIRE_RADIUS, 20, 34, 14)),
    'wire_sense_0': lambda: moved(along_y(cylinder(WIRE_RADIUS, 0, 26, 14)), (0, -26, 0)),
}

# The wires of drawings.json that carry a resistor: it is drawn wherever they are.
ON_WIRE = {'resistor_leads_0': PAIR, 'power_led_1': LIGHT}


def with_resistors(pieces):
    """The pieces of a drawing, each wire that carries a resistor followed by the resistor's own. The wire's label names the
    resistor, so it goes to the resistor's body."""
    drawn = []
    for piece in pieces:
        resistor = ON_WIRE.get(piece['m'], {})
        bare = {key: value for key, value in piece.items() if key != 'lab'}
        drawn.append(bare if resistor else piece)
        on_it = [{**bare, 'm': name, 'c': color} for name, (color, _) in resistor.items()]
        if on_it and 'lab' in piece:
            on_it[0]['lab'] = piece['lab']
        drawn += on_it
    return drawn


def hidden_with_wires(names):
    return [*names, *(mesh for name in names for mesh in ON_WIRE.get(name, {}))]
