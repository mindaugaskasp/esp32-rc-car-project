# The optional metal steering links: bought M3 ball heads on threaded rod, in place of the three printed links.
# Their pieces placed on the car and the chapter's pictures. In the car's axes. The ball heads' sizes are read off photos.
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
from drawing import part
from drawing import shown_in
from drawing import step
from geometry import add
from geometry import along
from geometry import axes_with_z_along
from geometry import cross
from geometry import dot
from geometry import from_to
from geometry import negated
from geometry import unit
from spec import CAR_ORIGIN
from spec import LEFT
from spec import RIGHT
from spec import SERVO_LINK_AT_ARM
from spec import SERVO_LINK_AT_POST
from spec import TO_RIGHT
from spec import UP
from spec import hub_ball
from spec import hub_screw_axis
from spec import post_ball
from spec import post_screw_axis
from steering import ALL_BALLS
from steering import BASE_AND_SERVO
from steering import BOTH_HUBS
from steering import POSTS_AND_BAR
from steering import SERVO_LINK_SPACERS
from steering_chapter import BAR_HARDWARE
from steering_chapter import HUB_JOINTS
from steering_chapter import KINGPINS
from steering_chapter import POST_JOINTS
from steering_chapter import SERVO_LINK_JOINTS

HEAD_LENGTH = 15.5              # from the ball's middle to the shank's end, where the jam nut sits
PLAIN_SPACER_SEAT = 4.5         # the ball is 6 wide: 3 and a 1.5 mm spacer
TALL_SPACER_SEAT = 5            # 3 and a 2 mm spacer
LOOSE_LINK_AT = add(CAR_ORIGIN, (0, 215, 80))
ROD_ENDS_COME_FROM = 26
NUTS_COME_FROM = 10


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
SERVO_LINK = MetalLink(list(SERVO_LINK_AT_POST), list(SERVO_LINK_AT_ARM), UP, TO_RIGHT)
BENCH_LINK = MetalLink([-29.15, 0, 0], [29.15, 0, 0], UP, UP)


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
    return pieces


def _what_it_looks_like(number):
    steps = [number]
    return (shown_in(BASE_AND_SERVO + POSTS_AND_BAR + as_context(FRONT_ARMS) + BOTH_HUBS, steps)
            + shown_in(WHEEL_LINK[RIGHT].pieces, steps, label='metal wheel link')
            + shown_in(WHEEL_LINK[LEFT].pieces, steps)
            + shown_in(SERVO_LINK.pieces, steps, label='metal servo link')
            + shown_in(SERVO_LINK_SPACERS + POST_SPACERS[RIGHT] + POST_SPACERS[LEFT] + HUB_SPACERS[RIGHT]
                       + HUB_SPACERS[LEFT], steps))


def _wheel_links_go_on(number):
    steps = [number]
    pieces = shown_in(BASE_AND_SERVO + POSTS_AND_BAR + as_context(FRONT_ARMS) + BOTH_HUBS, steps)
    for side in (RIGHT, LEFT):
        labels = ('wheel link', 'tall spacer', 'spacer on the hub') if side == RIGHT else (None, None, None)
        pieces += shown_in(WHEEL_LINK[side].pieces, steps, (0, 0, 20), labels[0])
        pieces += shown_in(POST_SPACERS[side], steps)
        plain, tall = HUB_SPACERS[side]
        pieces += shown_in([tall], steps, (0, 0, 32), labels[1])
        pieces += shown_in([plain], steps, (0, 0, 7), labels[2])
    return pieces


def _servo_link_goes_on(number):
    steps = [number]
    return (shown_in(BASE_AND_SERVO + POSTS_AND_BAR + as_context(FRONT_ARMS) + BOTH_HUBS + WHEEL_LINK[RIGHT].pieces
                     + WHEEL_LINK[LEFT].pieces + POST_SPACERS[RIGHT] + POST_SPACERS[LEFT] + HUB_SPACERS[RIGHT]
                     + HUB_SPACERS[LEFT] + SERVO_LINK_SPACERS, steps)
            + shown_in(SERVO_LINK.pieces, steps, (0, 0, 17), 'servo link'))


POSTS_AND_HUBS_FITTED = BAR_HARDWARE + KINGPINS + POST_JOINTS + HUB_JOINTS
PRINTED_LINKS = sorted({ball['m'] for ball in ALL_BALLS} | {'st_wheel_link', 'st_servo_link', 'sx_spacers',
                                                            'st_spacer_tall'})

CHAPTER = chapter(
    'metal', 'Metal steering links',
    hidden=PRINTED_LINKS,
    parts=(_what_it_looks_like(0) + _link_on_the_bench(1) + _wheel_links_go_on(2) + _servo_link_goes_on(3)),
    steps=[
        step((-58, 36), fit=around([0, 112, 26], 118), old=POSTS_AND_HUBS_FITTED + SERVO_LINK_JOINTS),
        step((-20, 38), fit=around([0, 0, 0], 46), old=[], at=LOOSE_LINK_AT),
        step((-50, 26), fit=around([76, 128, 18], 60), old=BAR_HARDWARE + KINGPINS),
        step((-38, 28), fit=around([56, 60, 38], 62), old=POSTS_AND_HUBS_FITTED),
    ])
