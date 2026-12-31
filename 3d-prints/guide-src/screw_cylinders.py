# Draws what goes into the two screw cylinders that pull a hot insert straight: the washers, the long screws and a hex key.
# Along z, the washers' face at 0. The cylinders themselves are printed parts, in remote/meshes.json.
import math

from solids import band
from solids import circle
from solids import quad

GAP_BETWEEN_WASHERS = .06
KEY_LENGTH, KEY_HANDLE = 56, 20


def washers(bore, across, thickness, count):
    return [triangle for number in range(count)
            for triangle in band(circle(bore / 2, 40), circle(across / 2, 40),
                                 number * thickness, (number + 1) * thickness - GAP_BETWEEN_WASHERS)]


def hex_key(across_flats):
    """A key standing on its long leg, tip at 0, the short leg toward +x."""
    corner = across_flats / math.sqrt(3)
    outline = [(corner * math.cos(math.radians(angle)), corner * math.sin(math.radians(angle))) for angle in range(0, 360, 60)]
    faces = []
    for (x0, y0), (x1, y1) in zip(outline, outline[1:] + outline[:1]):
        faces += quad((x0, y0, 0), (x1, y1, 0), (x1, y1, KEY_LENGTH + x1), (x0, y0, KEY_LENGTH + x0))
        faces += quad((x0, y0, KEY_LENGTH + x0), (x1, y1, KEY_LENGTH + x1), (KEY_HANDLE, y1, KEY_LENGTH + x1), (KEY_HANDLE, y0, KEY_LENGTH + x0))
    return faces


MESHES = {
    'washers_m3_0': lambda: washers(3.2, 7, .5, 3),
    'washers_m4_0': lambda: washers(4.3, 9, .8, 4),
    'hex_key_m3_0': lambda: hex_key(2.5),
    'hex_key_m4_0': lambda: hex_key(3),
}
