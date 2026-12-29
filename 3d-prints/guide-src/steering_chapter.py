# The steering as the guide draws it: the chapter that builds it, and the later one that joins it to the servo.
# In the car's axes. steering.py places the pieces these pictures show.
from chassis import FRONT_ARMS
from chassis import as_context
from drawing import BALL
from drawing import PRINTED
from drawing import around
from drawing import chapter
from drawing import labeled
from drawing import part
from drawing import shown_in
from drawing import step
from geometry import Y_DOWN_Z_TO_FRONT
from geometry import Y_UP_Z_TO_REAR
from geometry import add
from geometry import along
from spec import CAR_ORIGIN
from spec import LEFT
from spec import RIGHT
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
NOWHERE = [0, 0, 0]


def _link_set(side):
    return (WHEEL_LINK[side] + BALL_AT_POST[side] + BALL_AT_HUB[side] + POST_SPACERS[side] + HUB_SPACERS[side])


def _overview(number):
    steps = [number]
    return (shown_in(FRONT_END, steps)
            + shown_in([STEERING_BASE], steps, label='steering base')
            + shown_in([SERVO_BODY], steps, (30, 0, 0), 'servo')
            + shown_in([COVER_PLATE], steps, (0, 0, 88), 'cover plate')
            + shown_in([RIGHT_POST], steps, (0, 0, 34), 'post')
            + shown_in([LEFT_POST], steps, (0, 0, 34), 'post')
            + shown_in([BAR], steps, (0, 0, 62), 'bar')
            + shown_in(_link_set(RIGHT), steps, (14, 0, 34), 'wheel link')
            + shown_in(_link_set(LEFT), steps, (-14, 0, 34), 'wheel link'))


def _wheel_link_on_the_bench(number):
    steps = [number]
    return [
        labeled(part('st_wheel_link', PRINTED, (0, 0, -FLAT_EYE_HEIGHT), steps=steps), 'wheel link'),
        labeled(part('st_ball_in', BALL, (0, -WHEEL_LINK_BALL_Y, 0), steps=steps), 'ball, printed in'),
        labeled(part('st_ball_in', BALL, (0, WHEEL_LINK_BALL_Y, 0), steps=steps), 'ball, printed in'),
    ]


def _servo_link_on_the_bench(number):
    """Its upright eye gets the two halves of a loose ball."""
    steps = [number]
    half_ball_at = (0, SERVO_LINK_RUN / 2, UPRIGHT_EYE_HEIGHT - FLAT_EYE_HEIGHT)
    return [
        labeled(part('st_servo_link', PRINTED, (0, 0, -FLAT_EYE_HEIGHT), steps=steps), 'servo link'),
        labeled(part('st_ball_in', BALL, (0, -SERVO_LINK_RUN / 2, 0), steps=steps), 'ball, printed in'),
        labeled(part('st_half_ball', BALL, half_ball_at, turn=Y_UP_Z_TO_REAR, apart=(-22, 0, 0), steps=steps),
                'two halves on edge, wide sides together'),
        part('st_half_ball', BALL, half_ball_at, turn=Y_DOWN_Z_TO_FRONT, apart=(-22, 0, 0), steps=steps),
    ]


def _base_goes_on(number):
    return shown_in([STEERING_BASE], [number], (0, 0, 40), 'steering base')


def _posts_and_bar(number):
    steps = [number]
    return (shown_in(as_context([STEERING_BASE]), steps)
            + shown_in([RIGHT_POST], steps, (0, 0, 16), 'right post, two arms')
            + shown_in([LEFT_POST], steps, (0, 0, 16), 'left post')
            + shown_in([BAR], steps, (0, 0, 46), 'bar'))


def _cover_plate_goes_on(number):
    steps = [number]
    return (shown_in(as_context([STEERING_BASE] + POSTS_AND_BAR), steps)
            + shown_in([COVER_PLATE], steps, (0, 0, 26), 'cover plate'))


def _on_right(side, label):
    """The left side mirrors the right, so only the right side's pieces carry labels."""
    return label if side == RIGHT else None


def _link_under_its_post(side, steps):
    """The link and its spacers, drawn apart down the post's leaning screw."""
    axis = post_screw_axis(side)
    link_with_balls = WHEEL_LINK[side] + BALL_AT_POST[side] + BALL_AT_HUB[side]
    return (shown_in(link_with_balls, steps, along(NOWHERE, axis, -24), _on_right(side, 'wheel link with its balls'))
            + shown_in([SPACER_ABOVE_POST_BALL[side]], steps, along(NOWHERE, axis, -9), _on_right(side, 'spacer'))
            + shown_in([SPACER_BELOW_POST_BALL[side]], steps, along(NOWHERE, axis, -38),
                       _on_right(side, 'tall spacer')))


def _links_under_the_posts(number):
    steps = [number]
    return (shown_in(BASE_AND_COVER + FRONT_END, steps)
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
    return (shown_in(BASE_AND_COVER + POSTS_AND_BAR + as_context(FRONT_ARMS) + ALL_POST_SPACERS + BALLS_AT_POSTS, steps)
            + shown_in(HUB[RIGHT], steps, label='hub’s arm, collar on top')
            + shown_in(HUB[LEFT], steps)
            + _link_onto_its_hub(RIGHT, steps)
            + _link_onto_its_hub(LEFT, steps))


def _servo_goes_on(number):
    steps = [number]
    return (shown_in(BASE_AND_COVER + as_context(POSTS_AND_BAR), steps)
            + shown_in([SERVO_BODY], steps, (40, 0, 0), 'servo'))


def _servo_link_goes_on(number):
    steps = [number]
    return (shown_in(BASE_AND_COVER + [SERVO_BODY] + FRONT_END + BOTH_WHEEL_LINKS + ALL_POST_SPACERS
                     + ALL_HUB_SPACERS + BALLS_AT_POSTS + BALLS_AT_HUBS, steps)
            + shown_in([RIGHT_POST], steps, label='right post, outer arm')
            + shown_in([LEFT_POST, BAR], steps)
            + shown_in([SERVOS_ARM], steps, (9, 0, 0), 'servo’s arm')
            + shown_in(SERVO_LINK + SERVO_LINK_BALL_AT_POST + SERVO_LINK_BALL_AT_ARM, steps, (0, 0, 17),
                       'servo link, plain side up')
            + shown_in([SPACER_ON_POSTS_OUTER_ARM], steps, (0, 0, 8), 'spacer')
            + shown_in([SPACER_AT_SERVOS_ARM], steps, (5, 0, 8), 'spacer'))


def _finished(number):
    """Everything fitted. These copies follow the steering when the page turns it."""
    steers = ([STEERING_BASE, COVER_PLATE, SERVO_BODY, SERVOS_ARM] + POSTS_AND_BAR + BOTH_HUBS + BOTH_WHEEL_LINKS
              + SERVO_LINK + SERVO_LINK_SPACERS + ALL_POST_SPACERS + ALL_HUB_SPACERS + ALL_BALLS + WHEELS)
    return following_steering(shown_in(steers, [number])) + following_suspension(shown_in(FRONT_ARMS, [number]))


BASE_SCREWS = ['sb_m4', 'sb_m3']
BAR_HARDWARE = ['st_bar', 'po_ins']
COVER_PLATE_HARDWARE = ['sb_top', 'sb_nutR', 'sb_nutL']
KINGPINS = ['st_king', 'st_king2']      # the screws the front hubs turn on
POST_JOINTS = ['st_arm', 'st_armn', 'st_armL', 'st_armnL']
HUB_JOINTS = ['st_hub', 'st_hubn', 'st_hubL', 'st_hubnL']
SERVO_LINK_JOINTS = ['st_srv', 'st_srvn', 'st_horn', 'st_hornn']
BUILT_SO_FAR = BAR_HARDWARE + ['sb_top'] + KINGPINS

STEERING = chapter(
    'steering', 'Steering',
    parts=(_overview(0) + _wheel_link_on_the_bench(1) + shown_in([STEERING_BASE], [2], label='steering base')
           + _base_goes_on(3) + _posts_and_bar(4) + _cover_plate_goes_on(5) + _links_under_the_posts(6)
           + _links_on_the_hubs(7) + _servo_goes_on(8)),
    steps=[
        step((-58, 36), fit=around([0, 118, 40], 146), old=[]),
        step((-50, 36), fit=around([0, 0, 2], 44), old=[], at=LOOSE_LINKS_AT),
        step((-62, -34), ['sb_ins4', 'sb_ins3'], fit=around([0, 98, 8], 66), old=[]),
        step((-48, -26), BASE_SCREWS, fit=around([0, 98, 10], 74), old=[]),
        step((-60, 30), BAR_HARDWARE, fit=around([0, 108, 52], 78), old=[]),
        step((-34, 28), COVER_PLATE_HARDWARE, fit=around([0, 98, 40], 84), old=BAR_HARDWARE),
        step((-28, 8), POST_JOINTS, fit=around([64, 124, 16], 52), old=BUILT_SO_FAR),
        step((-56, 22), HUB_JOINTS, fit=around([86, 130, 20], 56), old=BUILT_SO_FAR + POST_JOINTS),
        step((-34, 26), fit=around([42, 58, 18], 72), old=BAR_HARDWARE + ['sb_top']),
    ])

SERVO_LINK_CHAPTER = chapter(
    'servo', 'Servo link',
    parts=_servo_link_on_the_bench(0) + _servo_link_goes_on(1) + _finished(2),
    steps=[
        step((-50, 36), fit=around([0, 0, 4], 46), old=[], at=LOOSE_LINKS_AT),
        step((-38, 28), SERVO_LINK_JOINTS, fit=around([56, 60, 38], 68),
             old=BUILT_SO_FAR + POST_JOINTS + HUB_JOINTS),
        step((-52, 30), fit=around([0, 120, 22], 128),
             old=BUILT_SO_FAR + POST_JOINTS + HUB_JOINTS + SERVO_LINK_JOINTS),
    ])
