# The steering as the guide draws it: the chapter that builds it, and the later one that joins it to the servo.
# In the car's axes. steering.py places the pieces these pictures show.
from chassis import FRONT_ARMS
from chassis import as_context
from drawing import ALUMINUM
from drawing import BALL
from drawing import PRINTED
from drawing import around
from drawing import chapter
from drawing import labeled
from drawing import part
from drawing import shown_in
from drawing import step
from drivetrain import CENTER_ROD
from drivetrain import COUPLERS
from drivetrain import FRONT_INPUT_SHAFT
from geometry import Y_DOWN_Z_TO_FRONT
from geometry import Y_UP_Z_TO_REAR
from geometry import add
from geometry import along
from moving import played
from picture_aids import measure
from picture_aids import named
from spec import CAR_ORIGIN
from spec import LEFT
from spec import POST_FRONT_ARM_BALL
from spec import POST_X
from spec import POST_Y
from spec import POST_Z
from spec import RIGHT
from spec import SERVO_LINK_AT_ARM
from spec import SERVO_SHAFT_Y
from spec import SERVO_SHAFT_Z
from spec import TO_RIGHT
from spec import UP
from spec import hub_screw_axis
from spec import post_ball
from spec import post_screw_axis
from steering import ALL_BALLS
from steering import ALL_HUB_SPACERS
from steering import ALL_POST_SPACERS
from steering import BALLS_AT_HUBS
from steering import BALLS_AT_POSTS
from steering import BALL_AT_HUB
from steering import BALL_AT_POST
from steering import BAR
from steering import BASE_AND_COVER
from steering import BOTH_HUBS
from steering import BOTH_WHEEL_LINKS
from steering import COVER_PLATE
from steering import FLAT_EYE_HEIGHT
from steering import HUB
from steering import HUB_SPACERS
from steering import LEFT_POST
from steering import POSTS_AND_BAR
from steering import POST_SPACERS
from steering import RIGHT_POST
from steering import SERVOS_ARM
from steering import SERVO_BODY
from steering import SERVO_LINK
from steering import SERVO_LINK_BALL_AT_ARM
from steering import SERVO_LINK_BALL_AT_POST
from steering import SERVO_LINK_RUN
from steering import SERVO_LINK_SPACERS
from steering import SPACER_ABOVE_HUB_BALL
from steering import SPACER_ABOVE_POST_BALL
from steering import SPACER_AT_SERVOS_ARM
from steering import SPACER_BELOW_HUB_BALL
from steering import SPACER_BELOW_POST_BALL
from steering import SPACER_ON_POSTS_OUTER_ARM
from steering import STEERING_BASE
from steering import UPRIGHT_EYE_HEIGHT
from steering import WHEELS
from steering import WHEEL_LINK
from steering import WHEEL_LINK_BALL_Y
from steering import following_steering
from suspension import following_suspension

LOOSE_LINKS_AT = add(CAR_ORIGIN, (0, 215, 80))      # where a chapter shows its loose links
FRONT_END = as_context(FRONT_ARMS + BOTH_HUBS)
SHAFT_THROUGH_BASE = as_context([CENTER_ROD, *COUPLERS, FRONT_INPUT_SHAFT])
NOWHERE = [0, 0, 0]
POSTS_COME_FROM = (0, 0, 16)
BEARING_COMES_FROM = 24
POST_ARM_TOP_Z = 38       # just above the posts' front arms
MEASURED_BESIDE_ARM_X = 69
POST_BEARINGS = [part('post_bearing', ALUMINUM, (side * POST_X, POST_Y, POST_Z)) for side in (RIGHT, LEFT)]


def _link_set(side):
    return (WHEEL_LINK[side] + BALL_AT_POST[side] + BALL_AT_HUB[side] + POST_SPACERS[side] + HUB_SPACERS[side])


def _overview(number):
    steps = [number]
    return (shown_in(FRONT_END + SHAFT_THROUGH_BASE, steps)
            + shown_in([STEERING_BASE], steps, label='steering base')
            + shown_in([SERVO_BODY], steps, (30, 0, 0), 'servo')
            + shown_in([COVER_PLATE], steps, (0, 0, 88), 'cover plate')
            + shown_in([RIGHT_POST], steps, (0, 0, 34), 'post')
            + shown_in([LEFT_POST], steps, (0, 0, 34))
            + shown_in(POST_BEARINGS, steps, (0, 0, 34 + BEARING_COMES_FROM / 2), 'bearing')
            + shown_in([BAR], steps, (0, 0, 62), 'bar')
            + shown_in(_link_set(RIGHT), steps, (14, 0, 34), 'wheel link')
            + shown_in(_link_set(LEFT), steps, (-14, 0, 34)))


def _wheel_link_on_the_bench(number):
    steps = [number]
    return [
        labeled(part('st_wheel_link', PRINTED, (0, 0, -FLAT_EYE_HEIGHT), steps=steps), 'wheel link'),
        labeled(part('st_ball_in', BALL, (0, -WHEEL_LINK_BALL_Y, 0), steps=steps), 'ball, printed in'),
        labeled(part('st_ball_in', BALL, (0, WHEEL_LINK_BALL_Y, 0), steps=steps), 'ball, printed in'),
    ]


# the servo link on the table, in its own axes: its flat eye with the ball at -y, its upright eye at +y
FLAT_EYE = (0, -SERVO_LINK_RUN / 2, 0)
UPRIGHT_EYE = (0, SERVO_LINK_RUN / 2, UPRIGHT_EYE_HEIGHT - FLAT_EYE_HEIGHT)
HALVES_MEET, HALVES_GO_IN, HALVES_ARE_IN, BALL_TURNS, BALL_IN_LINE, HALF_BALL_STEP_ENDS = 1.6, 2.2, 4, 4.6, 6, 7.6
QUARTER_TURN = 90


def _servo_link_on_the_bench(number):
    """The link with both balls printed in."""
    steps = [number]
    return [
        labeled(part('st_servo_link_2', PRINTED, (0, 0, -FLAT_EYE_HEIGHT), steps=steps), 'servo link'),
        labeled(part('st_ball_in', BALL, FLAT_EYE, steps=steps), 'ball, printed in'),
        labeled(part('st_ball_upright', BALL, UPRIGHT_EYE, steps=steps), 'ball, printed in'),
    ]


def _half_balls_go_in(number):
    """The other link: two halves of a ball go through the slot of its empty eye and turn into line with it."""
    steps = [number]
    link = [part('st_servo_link', PRINTED, (0, 0, -FLAT_EYE_HEIGHT), steps=steps),
            part('st_ball_in', BALL, FLAT_EYE, steps=steps),
            named('slot', add(UPRIGHT_EYE, (-3, -1, 4.6)), steps)]
    halves = []
    for turn, side in ((Y_UP_Z_TO_REAR, -1), (Y_DOWN_Z_TO_FRONT, 1)):
        apart, together = [-24, side * 7, 0], [-24, 0, 0]
        halves.append(played(
            part('st_half_ball', BALL, UPRIGHT_EYE, turn=turn, steps=steps),
            d=[[0, apart], [.5, apart], [HALVES_MEET, together], [HALVES_GO_IN, together], [HALVES_ARE_IN, NOWHERE]],
            a=[[BALL_TURNS, 0], [BALL_IN_LINE, QUARTER_TURN]], ax=[list(UPRIGHT_EYE), list(UP)]))
    return link + [halves[0], labeled(halves[1], 'half balls')]


def _posts_on_the_bench(number):
    steps = [number]
    return (shown_in([RIGHT_POST], steps, label='right post, two arms') + shown_in([LEFT_POST], steps, label='left post')
            + shown_in(POST_BEARINGS, steps, (0, 0, BEARING_COMES_FROM), 'bearing 10 × 20 × 6'))


def _posts_and_bar(number):
    """The bar fits once the front arms' holes stand right. Seen from above."""
    steps = [number]
    holes = [(side * POST_FRONT_ARM_BALL[0], POST_FRONT_ARM_BALL[1], POST_ARM_TOP_Z) for side in (LEFT, RIGHT)]
    return (shown_in(as_context([STEERING_BASE]) + SHAFT_THROUGH_BASE, steps)
            + shown_in([RIGHT_POST, LEFT_POST] + POST_BEARINGS, steps, POSTS_COME_FROM)
            + [named('front arm', add(hole, (0, -6, 0)), steps, POSTS_COME_FROM) for hole in holes]
            + [dict(measure('line_posts', *holes, '91 mm', steps), ex=list(POSTS_COME_FROM))]
            + shown_in([BAR], steps, (0, 0, 60), 'bar'))


def _cover_plate_goes_on(number):
    steps = [number]
    return (shown_in(as_context([STEERING_BASE] + POSTS_AND_BAR) + POST_BEARINGS + SHAFT_THROUGH_BASE, steps)
            + shown_in([COVER_PLATE], steps, (0, 0, 26), 'cover plate'))


def _on_right(side, label):
    """The left side mirrors the right, so only the right side's pieces carry labels."""
    return label if side == RIGHT else None


def _link_under_its_post(side, steps):
    """The link comes in from outside, past the hub's arm. The tall spacer comes up the post's leaning screw."""
    from_outside = (side * 24, -24, 0)
    axis = post_screw_axis(side)
    link_with_balls = WHEEL_LINK[side] + BALL_AT_POST[side] + BALL_AT_HUB[side]
    return (shown_in(link_with_balls, steps, from_outside, _on_right(side, 'wheel link with its balls'))
            + shown_in([SPACER_ABOVE_POST_BALL[side]], steps, from_outside, _on_right(side, 'spacer'))
            + shown_in([SPACER_BELOW_POST_BALL[side]], steps, along(NOWHERE, axis, -38),
                       _on_right(side, 'tall spacer')))


def _links_under_the_posts(number):
    steps = [number]
    return (shown_in(BASE_AND_COVER + FRONT_END + SHAFT_THROUGH_BASE, steps)
            + shown_in([RIGHT_POST], steps, label='right post, front arm')
            + shown_in([LEFT_POST, BAR], steps)
            + _link_under_its_post(RIGHT, steps)
            + _link_under_its_post(LEFT, steps))


def _link_onto_its_hub(side, steps):
    """The link swings down from its post onto the hub's arm; the spacers are drawn apart up the hub's leaning screw."""
    axis = hub_screw_axis(side)
    swing = [post_ball(side), [0, -side, 0], 24]
    return (shown_in(WHEEL_LINK[side] + BALL_AT_HUB[side], steps, None, _on_right(side, 'wheel link'), swing)
            + shown_in([SPACER_BELOW_HUB_BALL[side]], steps, along(NOWHERE, axis, 8), _on_right(side, 'tall spacer'))
            + shown_in([SPACER_ABOVE_HUB_BALL[side]], steps, along(NOWHERE, axis, 42), _on_right(side, 'spacer')))


def _links_on_the_hubs(number):
    steps = [number]
    return (shown_in(BASE_AND_COVER + POSTS_AND_BAR + as_context(FRONT_ARMS) + ALL_POST_SPACERS + BALLS_AT_POSTS
                     + SHAFT_THROUGH_BASE, steps)
            + shown_in(HUB[RIGHT], steps, label='hub’s arm, raised ring on top')
            + shown_in(HUB[LEFT], steps)
            + _link_onto_its_hub(RIGHT, steps)
            + _link_onto_its_hub(LEFT, steps))


def _servo_goes_on(number):
    steps = [number]
    return (shown_in(BASE_AND_COVER + as_context(POSTS_AND_BAR) + SHAFT_THROUGH_BASE, steps)
            + shown_in([SERVO_BODY], steps, (40, 0, 0), 'servo'))


WHOLE_SERVO_LINK = SERVO_LINK + SERVO_LINK_BALL_AT_POST + SERVO_LINK_BALL_AT_ARM


def _servo_is_centered(number):
    steps = [number]
    return (shown_in(as_context([STEERING_BASE, RIGHT_POST]) + POST_BEARINGS[:1] + SHAFT_THROUGH_BASE, steps) + shown_in([SERVO_BODY], steps, label='servo')
            + shown_in([SERVOS_ARM], steps, (26, 0, 0), 'servo’s arm, straight up'))


def _servo_link_at_the_post(number):
    steps = [number]
    return (shown_in(BASE_AND_COVER + [SERVO_BODY, SERVOS_ARM] + FRONT_END + BOTH_WHEEL_LINKS + ALL_POST_SPACERS
                     + ALL_HUB_SPACERS + BALLS_AT_POSTS + BALLS_AT_HUBS + SHAFT_THROUGH_BASE, steps)
            + shown_in([RIGHT_POST], steps, label='right post, outer arm')
            + shown_in([LEFT_POST, BAR], steps)
            + shown_in(WHOLE_SERVO_LINK, steps, (0, 0, 17), 'servo link, plain side up')
            + shown_in([SPACER_ON_POSTS_OUTER_ARM], steps, (0, 0, 8), 'spacer'))


def _servo_link_at_the_servo(number):
    """Close up: the ball, the spacer and the servo's arm on one screw."""
    steps = [number]
    shaft = (MEASURED_BESIDE_ARM_X, SERVO_SHAFT_Y, SERVO_SHAFT_Z)
    return (shown_in(as_context([STEERING_BASE, RIGHT_POST]) + POST_BEARINGS[:1] + SHAFT_THROUGH_BASE + [SERVO_BODY], steps)
            + shown_in([SERVOS_ARM], steps, label='servo’s arm')
            + shown_in(WHOLE_SERVO_LINK + [SPACER_ON_POSTS_OUTER_ARM], steps)
            + [named('upright eye', add(SERVO_LINK_AT_ARM, (-2.9, 0, 5.4)), steps)]
            + shown_in([SPACER_AT_SERVOS_ARM], steps, (0, 0, 16), 'spacer')
            + [measure('line_arm_hole', shaft, (MEASURED_BESIDE_ARM_X, *SERVO_LINK_AT_ARM[1:]), '24 mm', steps, up=TO_RIGHT)])


def _finished(number):
    """Everything fitted. These copies follow the steering when the page turns it."""
    steers = ([STEERING_BASE, COVER_PLATE, SERVO_BODY, SERVOS_ARM] + POSTS_AND_BAR + BOTH_HUBS + BOTH_WHEEL_LINKS
              + SERVO_LINK + SERVO_LINK_SPACERS + ALL_POST_SPACERS + ALL_HUB_SPACERS + ALL_BALLS + WHEELS)
    return following_steering(shown_in(steers, [number])) + following_suspension(shown_in(FRONT_ARMS, [number]))


BAR_HARDWARE = ['st_bar', 'po_ins']
BAR_SCREWS, POST_INSERTS = ['st_bar'], ['po_ins']
COVER_PLATE_HARDWARE = ['sb_top', 'sb_nutR', 'sb_nutL']
KINGPINS = ['st_king', 'st_king2']      # the screws the front hubs turn on
POST_JOINTS = ['st_arm', 'st_armn', 'st_armL', 'st_armnL']
HUB_JOINTS = ['st_hub', 'st_hubn', 'st_hubL', 'st_hubnL']
OVERVIEW_SCREWS = ['st_bar', 'sb_top', 'st_arm', 'st_armL', 'st_hub', 'st_hubL']      # without their nuts: the picture is full
SERVO_LINK_JOINTS = ['st_srv', 'st_srvn', 'st_horn', 'st_hornn']
BUILT_SO_FAR = BAR_HARDWARE + ['sb_top'] + KINGPINS

STEERING = chapter(
    'steering', 'Steering',
    parts=(_overview(0) + _wheel_link_on_the_bench(1) + _posts_on_the_bench(2) + _posts_and_bar(3)
           + _cover_plate_goes_on(4) + _links_under_the_posts(5) + _links_on_the_hubs(6) + _servo_goes_on(7)),
    steps=[
        step((-58, 36), OVERVIEW_SCREWS, fit=around([0, 118, 40], 146), old=[], overview=True),
        step((-50, 36), fit=around([0, 0, 2], 44), old=[], at=LOOSE_LINKS_AT),
        step((-60, 34), POST_INSERTS, fit=around([0, 106, 40], 86), old=[], alone=True),
        step((-90, 70), BAR_SCREWS, fit=around([0, 110, 40], 74), old=[], rides=(POST_INSERTS, POSTS_COME_FROM)),
        step((-34, 28), COVER_PLATE_HARDWARE, fit=around([0, 98, 40], 84), old=BAR_HARDWARE),
        step((-28, 8), POST_JOINTS, fit=around([64, 124, 16], 52), old=BUILT_SO_FAR),
        step((-56, 22), HUB_JOINTS, fit=around([86, 130, 20], 56), old=BUILT_SO_FAR + POST_JOINTS),
        step((-34, 26), fit=around([42, 58, 18], 72), old=BAR_HARDWARE + ['sb_top']),
    ])

SERVO_LINK_CHAPTER = chapter(
    'servo', 'Servo link',
    parts=(_servo_link_on_the_bench(0) + _half_balls_go_in(1) + _servo_is_centered(2) + _servo_link_at_the_post(3)
           + _servo_link_at_the_servo(4) + _finished(5)),
    steps=[
        step((-50, 36), fit=around([0, 0, 4], 46), old=[], at=LOOSE_LINKS_AT),
        step((-150, 34), fit=around([-10, 15, 4], 50), old=[], at=LOOSE_LINKS_AT, play=dict(len=HALF_BALL_STEP_ENDS, caps=[
            [0, 'Hold two halves together, wide sides touching'],
            [HALVES_GO_IN, 'On edge, push them into the slot'],
            [BALL_TURNS, 'Turn the ball until its hole lines up with the eye'],
        ])),
        step((-22, 20), fit=around([58, 46, 20], 54), old=[]),
        step((-38, 28), SERVO_LINK_JOINTS[:2], fit=around([56, 60, 38], 68), old=BUILT_SO_FAR + POST_JOINTS + HUB_JOINTS),
        step((-28, 30), SERVO_LINK_JOINTS[2:], fit=around([60, 38, 32], 32), old=SERVO_LINK_JOINTS[:2]),
        step((-52, 30), fit=around([0, 120, 22], 128),
             old=BUILT_SO_FAR + POST_JOINTS + HUB_JOINTS + SERVO_LINK_JOINTS),
    ])
