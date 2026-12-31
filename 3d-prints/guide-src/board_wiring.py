# The step that puts the wires on the car's board: which pin each one goes to. The board lies as in its box, USB ports to the
# motor. The pins' names come from the firmware's pin map. Their places are those of the ESP32-S3-DevKitC-1, on the left side.
import wiring
from drawing import BOARD
from drawing import part
from geometry import add
from picture_aids import named
from spec import BOARD_IN_BOX

LEFT_PINS = ['3V3', '3V3', 'RST', 'GPIO4', 'GPIO5', 'GPIO6', 'GPIO7', 'GPIO15', 'GPIO16', 'GPIO17', 'GPIO18', 'GPIO8', 'GPIO3',
             'GPIO46', 'GPIO9', 'GPIO10', 'GPIO11', 'GPIO12', 'GPIO13', 'GPIO14', '5V', 'GND']
PINS_X = -11.4
FIRST_PIN_Y = 30.1
PIN_PITCH_MM = 2.54
PLUGS_START = (0, 0, -14)
PLUG_FACE = (-1.4, 0, -9)
SIGNAL, POWER, GROUND = '#e8890c', '#d6281f', '#1b1c1e'


def _pin(name):
    x, y, z = BOARD_IN_BOX
    return x + PINS_X, y + FIRST_PIN_Y - LEFT_PINS.index(name) * PIN_PITCH_MM, z


def on_the_table(number):
    """The board with the four wires that every car has."""
    steps = [number]
    pins = wiring.pins_of('car')
    wires = [(pins['SERVO_PIN'], SIGNAL, '%s: servo'), (pins['ESC_PIN'], SIGNAL, '%s: ESC'),
             ('5V', POWER, '%s: BEC'), ('GND', GROUND, '%s')]
    pieces = [part('board', BOARD, BOARD_IN_BOX, steps=steps), named('3V3: free', _pin('3V3'), steps)]
    for pin, color, words in wires:
        pieces += [part('board_wire', color, _pin(pin), apart=PLUGS_START, steps=steps),
                   named(words % pin, add(_pin(pin), PLUG_FACE), steps, PLUGS_START)]
    return pieces
