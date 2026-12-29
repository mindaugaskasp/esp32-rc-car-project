# The improved steering's chapter as the guide draws it: its pictures step by step, from loose parts to finished front.
# In the car's axes. steering.py places the pieces these pictures show.
from drawing import ALUMINUM
from drawing import AXLE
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
from steering import BIG_BEARING_X
from steering import BOTH_HUBS
from steering import BOTH_WHEEL_LINKS
from steering import CARS_OWN
from steering import CARS_OWN_WITHOUT_ARM
from steering import CARS_OWN_WITHOUT_PLATE
from steering import FLAT_EYE_HEIGHT
from steering import HUB
from steering import HUB_SPACERS
from steering import LEFT_POST
from steering import POSTS_AND_BAR
from steering import POST_SPACERS
from steering import RIGHT_POST
from steering import SERVOS_ARM
from steering import SERVO_LINK
from steering import SERVO_LINK_BALL_AT_ARM
from steering import SERVO_LINK_BALL_AT_POST
from steering import SERVO_LINK_RUN
from steering import SERVO_LINK_SPACERS
from steering import SMALL_BEARING_X
from steering import SPACER_ABOVE_HUB_BALL
from steering import SPACER_ABOVE_POST_BALL
from steering import SPACER_AT_SERVOS_ARM
from steering import SPACER_BELOW_HUB_BALL
from steering import SPACER_BELOW_POST_BALL
from steering import SPACER_ON_POSTS_OUTER_ARM
from steering import UPRIGHT_EYE_HEIGHT
from steering import WHEELS
from steering import WHEEL_LINK
from steering import WHEEL_LINK_BALL_Y
from steering import Z_ALONG_X
from steering import following_steering
from suspension import FRONT_ARMS

# where the chapter shows the loose links and the loose hub
LOOSE_LINKS_AT = add(CAR_ORIGIN, (0, 215, 80))
LOOSE_HUB_AT = add(CAR_ORIGIN, (0, 215, 90))
BENCH_X = 18                    # the two kinds of link lie side by side, this far from the middle
NOWHERE = [0, 0, 0]


def _link_set(side):
    return (WHEEL_LINK[side] + BALL_AT_POST[side] + BALL_AT_HUB[side] + POST_SPACERS[side] + HUB_SPACERS[side])


def _overview(number):
    steps = [number]
    return (shown_in(CARS_OWN, steps)
            + shown_in(FRONT_ARMS[:1], steps, label='suspension arm')
            + shown_in(FRONT_ARMS[1:], steps)
            + shown_in([RIGHT_POST], steps, (0, 0, 34), 'post')
            + shown_in([LEFT_POST], steps, (0, 0, 34), 'post')
            + shown_in([BAR], steps, (0, 0, 62), 'bar')
            + shown_in(_link_set(RIGHT), steps, (14, 0, 34), 'wheel link')
            + shown_in(_link_set(LEFT), steps, (-14, 0, 34), 'wheel link')
            + shown_in(SERVO_LINK + SERVO_LINK_BALL_AT_POST + SERVO_LINK_BALL_AT_ARM + SERVO_LINK_SPACERS,
                       steps, (0, 0, 46), 'servo link')
            + shown_in(HUB[RIGHT], steps, (46, 0, 0), 'hub')
            + shown_in(HUB[LEFT], steps, (-46, 0, 0), 'hub'))


def _links_on_the_bench(number):
    """The printed balls are freed, and the servo link's upright eye gets its two halves."""
    steps = [number]
    ball_rise = UPRIGHT_EYE_HEIGHT - FLAT_EYE_HEIGHT
    half_ball_at = (BENCH_X, SERVO_LINK_RUN / 2, ball_rise)
    return [
        labeled(part('st_wheel_link', PRINTED, (-BENCH_X, 0, -FLAT_EYE_HEIGHT), steps=steps), 'wheel link'),
        labeled(part('st_ball_in', BALL, (-BENCH_X, -WHEEL_LINK_BALL_Y, 0), steps=steps), 'ball, printed in'),
        part('st_ball_in', BALL, (-BENCH_X, WHEEL_LINK_BALL_Y, 0), steps=steps),
        labeled(part('st_servo_link', PRINTED, (BENCH_X, 0, -FLAT_EYE_HEIGHT), steps=steps), 'servo link'),
        part('st_ball_in', BALL, (BENCH_X, -SERVO_LINK_RUN / 2, 0), steps=steps),
        labeled(part('st_half_ball', BALL, half_ball_at, turn=Y_UP_Z_TO_REAR, apart=(-22, 0, 0), steps=steps),
                'two halves on edge, wide sides together'),
        part('st_half_ball', BALL, half_ball_at, turn=Y_DOWN_Z_TO_FRONT, apart=(-22, 0, 0), steps=steps),
    ]


def _posts_and_bar(number):
    steps = [number]
    return (shown_in(CARS_OWN_WITHOUT_PLATE, steps)
            + shown_in([RIGHT_POST], steps, (0, 0, 16), 'right post, two arms')
            + shown_in([LEFT_POST], steps, (0, 0, 16), 'left post')
            + shown_in([BAR], steps, (0, 0, 52), 'bar'))


def _bearings(number):
    """The right hub alone, in its own axes."""
    steps = [number]
    return [
        labeled(part('st_hub_right', PRINTED, steps=steps), 'right hub'),
        labeled(part('sx_small', ALUMINUM, (SMALL_BEARING_X, 0, 0), turn=Z_ALONG_X, apart=(-26, 0, 0), steps=steps),
                'small bearing'),
        labeled(part('sx_big', ALUMINUM, (BIG_BEARING_X, 0, 0), turn=Z_ALONG_X, apart=(-40, 0, 0), steps=steps),
                'big bearing'),
        labeled(part('sx_axle', AXLE, (0, 0, 0), apart=(-60, 0, 0), steps=steps), 'wheel axle'),
    ]


def _hubs_on_the_arms(number):
    steps = [number]
    return (shown_in(CARS_OWN + POSTS_AND_BAR, steps)
            + shown_in(FRONT_ARMS[:1], steps, label='upper arm')
            + shown_in(FRONT_ARMS[1:2], steps)
            + shown_in(FRONT_ARMS[2:3], steps, label='lower arm')
            + shown_in(FRONT_ARMS[3:], steps)
            + shown_in(HUB[RIGHT], steps, (44, 0, 0), 'hub with its bearings')
            + shown_in(HUB[LEFT], steps, (-44, 0, 0)))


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
    return (shown_in(CARS_OWN, steps)
            + shown_in([RIGHT_POST], steps, label='right post, front arm')
            + shown_in([LEFT_POST, BAR], steps)
            + shown_in(FRONT_ARMS + BOTH_HUBS, steps)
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
    return (shown_in(CARS_OWN + POSTS_AND_BAR + FRONT_ARMS + ALL_POST_SPACERS + BALLS_AT_POSTS, steps)
            + shown_in(HUB[RIGHT], steps, label='hub’s arm, collar on top')
            + shown_in(HUB[LEFT], steps)
            + _link_onto_its_hub(RIGHT, steps)
            + _link_onto_its_hub(LEFT, steps))


def _servo_link_goes_on(number):
    steps = [number]
    return (shown_in(CARS_OWN_WITHOUT_ARM + FRONT_ARMS + BOTH_HUBS + BOTH_WHEEL_LINKS + ALL_POST_SPACERS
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
    everything = (CARS_OWN + POSTS_AND_BAR + FRONT_ARMS + BOTH_HUBS + BOTH_WHEEL_LINKS + SERVO_LINK + SERVO_LINK_SPACERS
                  + ALL_POST_SPACERS + ALL_HUB_SPACERS + ALL_BALLS + WHEELS)
    return following_steering(shown_in(everything, [number]))


BAR_HARDWARE = ['st_bar', 'po_ins']
KINGPINS = ['st_king', 'st_king2']
POST_JOINTS = ['st_arm', 'st_armn', 'st_armL', 'st_armnL']
HUB_JOINTS = ['st_hub', 'st_hubn', 'st_hubL', 'st_hubnL']
SERVO_LINK_JOINTS = ['st_srv', 'st_srvn', 'st_horn', 'st_hornn']

CHAPTER = chapter(
    'steering', 'Improved steering',
    parts=(_overview(0) + _links_on_the_bench(1) + _posts_and_bar(2) + _bearings(3) + _hubs_on_the_arms(4)
           + _links_under_the_posts(5) + _links_on_the_hubs(6) + _servo_link_goes_on(7) + _finished(8)),
    steps=[
        step((-58, 36), fit=around([0, 120, 26], 146), old=[]),
        step((-50, 36), fit=around([0, 0, 4], 56), old=[], at=LOOSE_LINKS_AT),
        step((-60, 30), ['po_ins', 'st_bar'], fit=around([0, 108, 52], 78), old=[]),
        step((-140, 24), fit=around([-22, 0, 0], 50), old=[], at=LOOSE_HUB_AT),
        step((-40, 20), KINGPINS, fit=around([92, 146, 20], 66), old=BAR_HARDWARE),
        step((-28, 8), POST_JOINTS, fit=around([64, 124, 16], 52), old=BAR_HARDWARE + KINGPINS),
        step((-56, 22), HUB_JOINTS, fit=around([86, 130, 20], 56), old=BAR_HARDWARE + KINGPINS + POST_JOINTS),
        step((-38, 28), SERVO_LINK_JOINTS, fit=around([56, 60, 38], 68),
             old=BAR_HARDWARE + KINGPINS + POST_JOINTS + HUB_JOINTS),
        step((-52, 30), fit=around([0, 120, 22], 128),
             old=BAR_HARDWARE + KINGPINS + POST_JOINTS + HUB_JOINTS + SERVO_LINK_JOINTS),
    ])
