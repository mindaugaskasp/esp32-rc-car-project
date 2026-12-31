# The phone in the phone stand: its sizes, and what makes its two sides look different.
# It lies sideways. x: along it, z: up, y: to the front of the car, so the screen faces the rear and the cameras the front
from drawing import part

BODY_FRONT_Y = -8.75            # the face with the screen
CAMERA_ISLAND_Y = 1.6           # how far the cameras' raised corner stands out at the back
LENSES = [(-60, 49), (-60, 63)]         # x, z
FLASH = (-60, 36)
# mesh: color
COLORS = {
    'phone': '#8b939d',
    'phone_bezel': '#050607',
    'phone_glass': '#161b22',
    'phone_shine': '#eef2f6',
    'phone_island': '#050607',
    'phone_lens_rims': '#d5dae0',
    'phone_lenses': '#101a2b',
    'phone_flash': '#fff3c9',
}
SCREEN = 'phone_glass'
MESHES = set(COLORS)


def phone(place, **more):
    """Every piece of the phone at this place. more: what drawing.part() takes for a piece."""
    return [part(mesh, color, place, **more) for mesh, color in COLORS.items()]
