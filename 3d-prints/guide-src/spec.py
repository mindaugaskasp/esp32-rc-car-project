# Directions, sizes and places that more than one file of the guide draws from, worked out from the part files.
# Millimeters and radians. A part's place is in its chapter's own axes unless its name says otherwise.
from math import cos
from math import radians
from math import sin

# ---- directions: x to the car's right, y to its front, z up
TO_RIGHT = (1, 0, 0)
TO_LEFT = (-1, 0, 0)
TO_FRONT = (0, 1, 0)
TO_REAR = (0, -1, 0)
UP = (0, 0, 1)
DOWN = (0, 0, -1)
RIGHT = 1                   # the sign of x on each side of the car
LEFT = -1
RIGHT_AND_LEFT = ((RIGHT, 'R'), (LEFT, 'L'))      # with the letter that ends the names of each side's moving groups

# ---- the brace, and the car's axes (the top of the bottom plate) seen from the brace
BRACE_TOP = 12.6
CAR_ORIGIN = (0, 119, -50)

# ---- the ESP32 box and its lid
BOX_INNER_X = 25.4 / 2 * 1.003 + .3
BOX_INNER_END = 62.74 / 2 * 1.003 + .3
BOX_MOTOR_END_Y = -BOX_INNER_END - 1.5 - .6
BOX_STEERING_END_Y = 62.74 / 2 + 17.2
BOX_SCREW_X = BOX_INNER_X + 1.6 - 4.3 - 2.3
BOX_SCREW_MOTOR_END_Y = BOX_MOTOR_END_Y - 1.6 - 3.4 - 3.8 - 4.3
BOX_SCREW_STEERING_END_Y = BOX_STEERING_END_Y + 1.6 + 3.4 + 3.8 + 4.3
BOX_INSERT_FROM_END = 6.4
BOX_BOSS_TOP = 29.4 - 4.2 + .35
LID_LUG_TOP = 29.4 - 4.2 + .4 + 6
BOX_ON_BRACE_Y = 234.5 - (BOX_SCREW_STEERING_END_Y + 4.3 + 2.3)
BOX_ON_BRACE = (0, BOX_ON_BRACE_Y, BRACE_TOP)
ANTENNA_JACK = (-15.8, 45, 35.4)       # it leaves the lid's left wall, and the antenna turns about its line, along x
ANTENNA_NUT = (-19, 45, 35.4)
ANTENNA = (-21.3, 45, 35.4)
BOARD_IN_BOX = (0, 0, 31.9)

# ---- the ESC holder
ESC_HOLDER_ON_BRACE_Y = 58.5
ESC_HOLDER_ON_BRACE = (0, ESC_HOLDER_ON_BRACE_Y, BRACE_TOP)
ESC_HOLDER_SCREWS = ((-8, -18), (8, 18))
ESC_IN_HOLDER = (0, 0, 10.3)

# ---- the battery rail, in the car's axes, and the battery frame on top of it
BATTERY_FRAME_ON_RAIL = (0, 0, 37.6)
BATTERY_IN_RAIL = (-41.5, 0, 11.6)

# ---- the motor mount, in the car's axes
MOTOR_SHAFT_X = 27.65       # the motor's shaft from the car's middle
MOTOR_MOUNT_ON_CAR = (MOTOR_SHAFT_X, 0, 0)
MOTOR_IN_MOUNT = (0, -75, 25.5)
SPUR_ON_CAR = (0, -91, 25)

# ---- the phone stand, in the accessory rail's axes: the brace's motor end, on top of the brace, the holder upright
PHONE_HINGE_Y = 6
PHONE_HINGE_Z = 28          # the pivot above the brace
PHONE_HINGE = (0, PHONE_HINGE_Y, PHONE_HINGE_Z)
PHONE_WIDTH = 78            # the phone's width as drawn
PHONE_REST_Z = PHONE_HINGE_Z + 27.5
HAND_SCREW = (29, 1.65)
PHONE_FOOT_TOP = 11.6       # the top of the base's foot
KNOB_UNDERSIDE = 12
STAND_KNOB_HEAD_SEAT = 8        # the screw's head sits this far above the knob's underside
PHONE_STAND_ON_BRACE = (0, 0, BRACE_TOP)
KNOB_IN_STAND = (HAND_SCREW[0], HAND_SCREW[1], KNOB_UNDERSIDE)
PHONE_JAW_IN_STAND = (0, PHONE_HINGE_Y + 12, PHONE_REST_Z + PHONE_WIDTH)
PHONE_IN_STAND = (0, PHONE_HINGE_Y + 4, PHONE_REST_Z)

# ---- the front end and the suspension, in the car's axes
GEARBOX_ON_CAR = (0, 153, 25)       # the front gearbox: the middle of its axles, on the seam between its halves
BUMPER_HOLES_X = (-20, 20)
BUMPER_ON_CAR = (0, 183, 15)
ACCESSORY_FORWARD = (0, 19.35, 0)      # an accessory on its adapter, from its place on the gearbox itself
FRONT_KNOB_ON_CAR = (0, 192, 36.4)     # the hand screw that locks an adapter on the socket
HAND_SCREW_HEAD_Z = 43
WALL_Z = -85                           # the wall under a car that hangs on the wall bracket
SPOILER_ON_CAR = (0, -157, 50)
PLOW_HINGE = (0, 233.6, -35.8)      # where the plow's swivel and push frame hinge, with the blade straight
POST_X = 40                 # the steering posts turn on pins at (±40, 98)
POST_Y = 98
POST_Z = 29
BAR_Y = 112.5
BAR_Z = 35
HUB_X = 102.4               # the front hubs turn on the line through (±102.4, 152.8)
HUB_Y = 152.8
HUB_Z = -.8                 # the height of the wheels' axles
REAR_AXLE_Y = HUB_Y - 279.6
AXLE_PIN_X = 10             # the pin's hole in a wheel axle, from the front hub's turning line
WHEEL_AXLE_ON_REAR_HUB_X = 1        # how much further out the axle sits on a rear hub: it stops at the big bearing
ARM_HINGE_X = 21            # the suspension arms swing on lines along y at x = ±21
UPPER_ARM_HINGE_Z = 45
LOWER_ARM_HINGE_Z = -5
UPPER_ARM_BALL_Z = HUB_Z + 24.75
LOWER_ARM_BALL_Z = HUB_Z - 24.75
FRONT_UPPER_ARM_LENGTH = 83
FRONT_LOWER_ARM_LENGTH = 85

# ---- the steering's joints
# the ball under the front arm of each post, where its wheel link starts:
# the arm is 28 long and leans 11.5 degrees outward
POST_FRONT_ARM_BALL = (POST_X + 28 * sin(radians(11.5)), POST_Y + 28 * cos(radians(11.5)))
POST_FRONT_ARM_BALL_Z = 19.
# the end of the right post's outer arm, where the servo link starts: 21 long, 25 degrees behind straight out
POST_OUTER_ARM_END = (POST_X + 21 * cos(radians(25)), POST_Y - 21 * sin(radians(25)))
HUB_ARM_BEHIND_AXLE = 23.5      # the ball on each hub's arm sits this far behind the hub's turning line
HUB_ARM_BALL_ABOVE_AXLE = 6.3
POST_SCREW_LEAN = radians(10)   # the screws through the balls lean outward, at the posts and at the hubs
HUB_SCREW_LEAN = radians(12)
SERVO_SHAFT_Y = 32.4
SERVO_SHAFT_Z = 10
SERVO_ARM_X = 64.2
SERVO_ARM_LENGTH = 24           # from the shaft to the hole the servo link uses
SERVO_ARM_LEAN = radians(3.1)   # the arm stands this far back from upright
SERVO_LINK_AT_POST = (POST_OUTER_ARM_END[0], POST_OUTER_ARM_END[1], 39.5)
SERVO_LINK_AT_ARM = (59.7,
                     SERVO_SHAFT_Y - SERVO_ARM_LENGTH * sin(SERVO_ARM_LEAN),
                     SERVO_SHAFT_Z + SERVO_ARM_LENGTH * cos(SERVO_ARM_LEAN))


def post_ball(side):
    """The middle of the ball that joins a wheel link to its post. side: 1 right, -1 left."""
    return [side * POST_FRONT_ARM_BALL[0], POST_FRONT_ARM_BALL[1], POST_FRONT_ARM_BALL_Z]


def hub_ball(side):
    """The middle of the ball that joins a wheel link to its hub."""
    return [side * HUB_X, HUB_Y - HUB_ARM_BEHIND_AXLE, HUB_Z + HUB_ARM_BALL_ABOVE_AXLE]


def post_screw_axis(side):
    """The way the screw through a post's ball points, from below to above."""
    return [side * sin(POST_SCREW_LEAN), 0, cos(POST_SCREW_LEAN)]


def hub_screw_axis(side):
    return [side * sin(HUB_SCREW_LEAN), 0, cos(HUB_SCREW_LEAN)]


def drive_shaft_ends(side, axle_y):
    """The joints of a wheel's drive shaft: at the differential, and in the cup of the wheel's axle."""
    return [side * 22, axle_y, 25], [side * (HUB_X - 5), axle_y, HUB_Z]
