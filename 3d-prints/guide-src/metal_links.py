# The optional metal wheel links: bought M3 ball heads on threaded rod, in place of the two printed ones.
# The servo link stays printed: it breaks first in a hit and protects the servo.
# Their pieces placed on the car and the chapter's pictures. In the car's axes. The ball heads' sizes are read off photos.
from math import atan2
from math import degrees

from chassis import FRONT_ARMS
from chassis import as_context
from drawing import ALUMINUM
from drawing import SHAFT_STEEL
from drawing import SPACER
from drawing import STEEL
from drawing import TALL_SPACER
from drawing import THREADED_ROD
from drawing import around
from drawing import chapter
from drawing import labeled
from drawing import part
from drawing import shown_in
from drawing import step
from geometry import add
from geometry import along
from geometry import axes_with_x_along
from geometry import axes_with_z_along
from geometry import cross
from geometry import dot
from geometry import from_to
from geometry import negated
from geometry import unit
from hardware import COLOR
from moving import played
from picture_aids import BALL_HEADS_APART
from picture_aids import TILT_ASIDE
from picture_aids import TILT_MEASURED_AT
from picture_aids import measure
from spec import CAR_ORIGIN
from spec import DOWN
from spec import LEFT
from spec import RIGHT
from spec import UP
from spec import hub_ball
from spec import hub_screw_axis
from spec import post_ball
from spec import post_screw_axis
from steering import ALL_BALLS
from steering import BASE_AND_SERVO
from steering import BOTH_HUBS
from steering import POSTS_AND_BAR
from steering import SERVO_LINK
from steering import SERVO_LINK_BALL_AT_ARM
from steering import SERVO_LINK_BALL_AT_POST
from steering import SERVO_LINK_SPACERS
from steering_chapter import BAR_HARDWARE
from steering_chapter import KINGPINS
from steering_chapter import SERVO_LINK_JOINTS

HEAD_LENGTH = 15.5              # from the ball's middle to the shank's end, where the jam nut sits
PLAIN_SPACER_SEAT = 4.5         # the ball is 6 wide: 3 and a 1.5 mm spacer
TALL_SPACER_SEAT = 5            # 3 and a 2 mm spacer
LOOSE_LINK_AT = add(CAR_ORIGIN, (0, 215, 80))
ROD_ENDS_COME_FROM = 26
NUTS_COME_FROM = 10
MEASURED_ABOVE_LINK = 14


def _axes(x_axis, near_z):
    """The rotation that lays a piece's own x along x_axis, with its own z as near as it can be to near_z."""
    x_axis = unit(x_axis)
    z_axis = unit(along(near_z, x_axis, -dot(near_z, x_axis)))
    y_axis = cross(z_axis, x_axis)
    return [[x_axis[row], y_axis[row], z_axis[row]] for row in range(3)]


class MetalLink:
    """A link between two balls' middles. Each head's eye stands as square to its screw as the link allows."""

    def __init__(self, start, end, start_screw, end_screw):
        self.way = unit(from_to(start, end))
        back = negated(self.way)
        self.heads = [part('ml_head', ALUMINUM, start, turn=_axes(self.way, start_screw)),
                      part('ml_head', ALUMINUM, end, turn=_axes(back, end_screw))]
        self.balls = [part('ml_ball', SHAFT_STEEL, start, turn=axes_with_z_along(start_screw)),
                      part('ml_ball', SHAFT_STEEL, end, turn=axes_with_z_along(end_screw))]
        middle = [(first + second) / 2 for first, second in zip(start, end)]
        self.rod = part('ml_rod', THREADED_ROD, middle, turn=_axes(self.way, start_screw))
        self.nuts = [part('ml_nut', STEEL, along(start, self.way, HEAD_LENGTH), turn=_axes(self.way, start_screw)),
                     part('ml_nut', STEEL, along(end, back, HEAD_LENGTH), turn=_axes(back, end_screw))]
        self.pieces = self.heads + self.balls + [self.rod] + self.nuts


WHEEL_LINK = {side: MetalLink(post_ball(side), hub_ball(side), post_screw_axis(side), hub_screw_axis(side))
              for side in (RIGHT, LEFT)}
PRINTED_SERVO_LINK = SERVO_LINK + SERVO_LINK_BALL_AT_POST + SERVO_LINK_BALL_AT_ARM
BENCH_LINK = MetalLink([-BALL_HEADS_APART / 2, 0, 0], [BALL_HEADS_APART / 2, 0, 0], UP, UP)


def _spacer(mesh, color, ball, axis, seat):
    """A spacer on a joint's screw, narrow side to the ball. seat: how far its wide side stands from the ball's middle."""
    toward_ball = negated(axis) if seat > 0 else axis
    return part(mesh, color, along(ball, axis, seat), turn=axes_with_z_along(toward_ball))


def _plain(ball, axis, way):
    return _spacer('sx_spacers', SPACER, ball, axis, way * PLAIN_SPACER_SEAT)


def _tall(ball, axis, way):
    return _spacer('st_spacer_tall', TALL_SPACER, ball, axis, way * TALL_SPACER_SEAT)


ABOVE, BELOW = 1, -1
# the plain spacer lies against the printed arm, the tall one under the screw's head
POST_SPACERS = {side: [_plain(post_ball(side), post_screw_axis(side), ABOVE),
                       _tall(post_ball(side), post_screw_axis(side), BELOW)] for side in (RIGHT, LEFT)}
HUB_SPACERS = {side: [_plain(hub_ball(side), hub_screw_axis(side), BELOW),
                      _tall(hub_ball(side), hub_screw_axis(side), ABOVE)] for side in (RIGHT, LEFT)}


def _link_on_the_bench(number):
    steps = [number]
    link = BENCH_LINK
    outward = [(-ROD_ENDS_COME_FROM, 0, 0), (ROD_ENDS_COME_FROM, 0, 0)]
    nuts_outward = [(-NUTS_COME_FROM, 0, 0), (NUTS_COME_FROM, 0, 0)]
    pieces = shown_in([link.rod], steps, label='M3 rod, 42 mm')
    for index in (0, 1):
        words = ('rod end', 'plain M3 nut') if index == 0 else (None, None)
        pieces += shown_in([link.heads[index], link.balls[index]], steps, outward[index], words[0])
        pieces += shown_in([link.nuts[index]], steps, nuts_outward[index], words[1])
    ends = [(side * BALL_HEADS_APART / 2, 0, MEASURED_ABOVE_LINK) for side in (LEFT, RIGHT)]
    return pieces + [measure('line_link', *ends, '58 mm', steps)]


# the first rod end's test: its ball clamped on a screw, the rod tilted to both sides
TEST_ROD_AT = (HEAD_LENGTH - 6 + 21, 0, 0)      # screwed 6 mm into the rod end
TILT_DEGREES = degrees(atan2(TILT_ASIDE, TILT_MEASURED_AT))
TILT_UP, IS_UP, TILT_DOWN, IS_DOWN, TILT_BACK, TEST_ENDS = 1.4, 2.6, 4.2, 6, 7.6, 8.8
TILTS = [[TILT_UP, 0], [IS_UP, -TILT_DEGREES], [TILT_DOWN, -TILT_DEGREES], [IS_DOWN, TILT_DEGREES], [TILT_BACK, TILT_DEGREES],
         [TEST_ENDS, 0]]
MEASURED_BESIDE_ROD_Y = -8
SCREW_HEAD_OVER_BALL = PLAIN_SPACER_SEAT


def _tilt_test(number):
    steps = [number]
    ball = (0, 0, 0)
    tilting = [part('ml_head', ALUMINUM, ball, steps=steps), labeled(part('ml_rod', THREADED_ROD, TEST_ROD_AT, steps=steps), 'rod')]
    beside = (TILT_MEASURED_AT, MEASURED_BESIDE_ROD_Y, 0)
    aside = [played(measure('line_tilt', beside, (beside[0], beside[1], side * TILT_ASIDE), 'at least 16 mm', steps, up=(1, 0, 0)), on=[span])
             for side, span in ((1, [IS_UP, TILT_DOWN]), (-1, [IS_DOWN, TILT_BACK]))]
    still = [labeled(part('ml_ball', SHAFT_STEEL, ball), 'ball'), _plain(ball, UP, ABOVE), _plain(ball, UP, BELOW),
             part('s_m3x25', COLOR['s_m3x25'], (0, 0, SCREW_HEAD_OVER_BALL), turn=axes_with_z_along(DOWN)),
             part('ml_nut', STEEL, (0, 0, -SCREW_HEAD_OVER_BALL), turn=axes_with_x_along(DOWN, (0, 1, 0)))]
    return ([played(piece, a=TILTS, ax=[list(ball), [0, 1, 0]]) for piece in tilting] + aside
            + [dict(piece, steps=steps) for piece in still]
            + [measure('line_tilt_at', (0, *beside[1:]), beside, '40 mm', steps)])


def _wheel_links_go_on(number):
    steps = [number]
    pieces = shown_in(BASE_AND_SERVO + POSTS_AND_BAR + as_context(FRONT_ARMS) + BOTH_HUBS + PRINTED_SERVO_LINK
                      + SERVO_LINK_SPACERS, steps)
    for side in (RIGHT, LEFT):
        labels = ('wheel link', 'tall spacer', 'spacer on the hub') if side == RIGHT else (None, None, None)
        pieces += shown_in(WHEEL_LINK[side].pieces, steps, (side * 20, -20, 0), labels[0])
        pieces += shown_in(POST_SPACERS[side], steps)
        plain, tall = HUB_SPACERS[side]
        pieces += shown_in([tall], steps, (0, 0, 32), labels[1])
        pieces += shown_in([plain], steps, (0, 0, 7), labels[2])
    return pieces


PRINTED_LINKS = sorted({ball['m'] for ball in ALL_BALLS} | {'st_wheel_link', 'st_servo_link', 'sx_spacers',
                                                            'st_spacer_tall'})

CHAPTER = chapter(
    'metal', 'Metal wheel links',
    hidden=PRINTED_LINKS,
    parts=(_tilt_test(0) + _link_on_the_bench(1) + _wheel_links_go_on(2)),
    steps=[
        step((-78, 14), fit=around([20, 0, -4], 38), old=[], at=LOOSE_LINK_AT, play=dict(len=TEST_ENDS, caps=[
            [0, 'Clamp the ball between two spacers'],
            [TILT_UP, 'Tilt the rod to one side'],
            [TILT_DOWN, 'And to the other side'],
        ])),
        step((-20, 38), fit=around([0, 0, 0], 46), old=[], at=LOOSE_LINK_AT),
        step((-50, 26), fit=around([76, 128, 18], 60), old=BAR_HARDWARE + KINGPINS + SERVO_LINK_JOINTS),
    ])
