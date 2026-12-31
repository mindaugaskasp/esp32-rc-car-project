# How a drawn piece, a step's picture and a chapter are written down for the page, and the colors of the pieces.
# The short keys are the page's own (app.js reads them), so they stay as they are.
from spec import CAR_ORIGIN

# ---- colors
PRINTED = '#ff671f'             # the parts this guide prints
BOX = '#3d6b73'
LID = '#e8e2d4'
CONTEXT = '#9aa3ad'             # a part of another chapter, drawn to show where things go
BOTTOM_PLATE_PANE = '#6f87a0'
THREADED_ROD = '#6f87a0'
ARM_BALL = '#5b636d'
ANTENNA_BLACK = '#2a2c30'
ANTENNA_JACK_BRASS = '#c79a3a'
BOARD = '#1d232b'
FOAM = '#e0b64c'
ESC_BLACK = '#33373d'
CABLE_TIE = '#f4f4ee'
BATTERY = '#9aa0a6'
MOTOR = '#2b2f36'
PINION = '#ffd43b'
SPUR = '#6f7f8f'
SERVO = '#8f2f2f'
SERVO_ARM = '#b9bec5'
ALUMINUM = '#c9ced6'
AXLE = '#8a8f97'
WHEEL = '#aab2ba'
STEEL = '#ced4da'
SHAFT_STEEL = '#aeb6bf'
PAPER = '#1c7ed6'
TPU = '#3a3d42'
SPACER = '#74c0fc'
TALL_SPACER = '#1c7ed6'
BALL = '#ffe066'


def part(mesh, color, place=(0, 0, 0), turn=None, faint=0, apart=(0, 0, 0), chapter=None, steps=None):
    """One drawn piece, as the page reads it.

    m      the mesh's name
    c      its color
    t      its place, in the axes of the chapter or of the car
    r      its rotation matrix. None: as the mesh is stored
    g      not 0: drawn faint, to be seen through
    ex     how far it is moved out while a step shows its pieces apart
    id     on the whole car: the chapter whose label it carries
    steps  the steps of its chapter that show it. None: all of them
    """
    return dict(m=mesh, c=color, t=[round(float(coordinate), 3) for coordinate in place], r=turn, g=faint,
                ex=list(apart), id=chapter, steps=steps)


def labeled(a_part, label):
    return dict(a_part, lab=label)


def shown_in(parts, steps, apart=None, label=None, swing=None):
    """Copies of placed pieces for some steps of a chapter. Only the first carries the label.

    swing: [point, axis, degrees], for pieces that come in on an arc instead of a straight line.
    """
    return [dict(a_part, steps=steps, ex=list(apart or (0, 0, 0)), lab=label if number == 0 else None, sw=swing)
            for number, a_part in enumerate(parts)]


def on_car(a_part, **more):
    """A piece placed in the car's axes, as the page places it: in the brace's axes."""
    return dict(a_part, t=[round(own + origin, 3) for own, origin in zip(a_part['t'], CAR_ORIGIN)], **more)


def around(center, radius):
    """What a step's picture frames: a ball of this radius around this point."""
    return dict(c=center, r=radius)


def step(camera, hardware=(), fit=None, **more):
    """One step's picture.

    cam    where the camera stands, as (turn, height) in degrees
    hw     the hardware that goes in, by its keys in hardware.py
    fit    what the picture frames. None: the whole chapter
    more:  old    the hardware of earlier steps that stays drawn. Left out: all that the step does not put in itself
           rides  (keys, apart): hardware of earlier steps in a part that starts the step apart, and how far. It comes with the part
           alone  the step is done at the table: the rest of the car is not drawn
           marks  labels in the picture, in place of the chapter's own
           at     where the step is drawn, when it is not at its chapter's place
           play   a procedure that the step plays over time
           inPlay the hardware of hw that the procedure itself shows going in
           hide   meshes of the whole car that the step's picture leaves out
           overview  nothing to do yet: the picture says that it shows the next steps
    """
    return dict(hw=list(hardware), cam=list(camera), fit=fit, **more)


def _earlier_hardware(steps):
    """Each step with the hardware of earlier steps that stays drawn (old), where the step does not name it itself."""
    seen = []
    filled = []
    for a_step in steps:
        riding, _ = a_step.get('rides', ((), None))
        earlier = [key for key in seen if key not in a_step['hw'] and key not in riding]
        filled.append(dict(a_step, old=a_step.get('old', earlier)))
        seen += a_step['hw']
    return filled


def chapter(key, name, parts, steps, at=CAR_ORIGIN, marks=(), hidden=()):
    """One chapter's drawing.

    at      where the chapter's own axes sit on the page
    marks   labels in every picture: [words, point]
    hidden  meshes of the whole car that the chapter's pictures leave out
    """
    return dict(id=key, name=name, at=list(at), parts=parts, steps=_earlier_hardware(steps), marks=list(marks),
                hide=list(hidden))
