# What gives first in a crash: how hard each kind of crash may hit before each part in its way gives.
# crash_scenes.py plays each crash with them. python3 crash.py prints the order.
import math
from collections import namedtuple

# ---- how much each part holds, in N of the load named beside it. Calculated in the CAD model with the print settings of
# the part's plate, for a short load. A part that changes there changes here
LANDING_N = {'arm_front': 208, 'arm_rear': 216, 'top_front': 272, 'top_rear': 234, 'mount': 169,
             'plate_front': 324, 'plate_rear': 348}                 # the shock's push
CURB_N = {'plate_front': 156, 'plate_rear': 147, 'lower_front': 188, 'lower_rear': 204,
          'upper_front': 165, 'upper_rear': 192}                    # on one arm, along the car
SIDE_LOWER_N = {'lower_front': 1104, 'lower_rear': 816, 'plate_front': 1176, 'plate_rear': 1110}    # along the lower arm
SIDE_UPPER_N = {'top_front': 753, 'top_rear': 735}                  # along the upper arm
HUB_CURB_N = {'rear': 206, 'front': 214}                            # at the wheel
HUB_SIDE_N = {'rear': 115, 'front': 120}                            # at the tire's foot
SERVO_LINK_N = 146                                                  # along its length, at its waist
SERVO_HOLDS_N = 102                                                 # 25 kg cm on its 24 mm arm
ANTENNA_TIP_N = 22                                                  # standing up
SPOILER_TIP_N = 136
REAR_INSERTS_N = 260                                                # at the spoiler's tip
# at the bumper's end
ADAPTER_N, FRONT_INSERTS_N = 125, 184

# ---- how a hit at the wheel reaches each part, from the places of the balls, the hinges and the links
SHOCK_N_PER_WHEEL_N = {'front': 400 / 196, 'rear': 400 / 210}
ARM_SHARE_AT_AXLE = .5              # a curb as high as the axle: half on each arm
LOWER_ARM_SHARE_AT_FOOT = 1.81      # at the tire's foot the lower arm takes more than the whole push
UPPER_ARM_SHARE_AT_FOOT = .81       # and the upper arm is pulled
SERVO_LINK_SHARE = 1.2

# ---- how fast the car has to be going for such a push. Rough: a third more or less either way
# a fall on one wheel: (cm, the shock's push in N) from a simulated fall of that corner, 28 mm of shock stroke, no bump stop
SHOCK_N_BY_DROP_CM = {
    'front': [(10, 51), (15, 121), (20, 171), (25, 214), (30, 242), (40, 267), (50, 288), (60, 327), (70, 382), (80, 442)],
    'rear': [(10, 46), (15, 111), (20, 165), (25, 207), (30, 232), (40, 257), (50, 287), (60, 338), (70, 398), (80, 459)],
}
# a hit stopped by a spring: how stiff the tire or the spoiler is (N/mm, assumed for the tire), and how much of the car
# the hit has to stop (kg), as the rest turns about it
SPRING_AND_MASS = {'curb': (15, 1.77), 'sideways': (10, .93), 'roll_over': (21, .67)}
BUMPER_END_KMH_PER_N = 6 / 184      # a narrower bumper of this shape, simulated: 184 N from 5 to 8 km/h
KMH_PER_M_S = 3.6
GRAVITY = 9.81
ROUND_CM = 5

FIRST_TOGETHER = 1.15               # parts this close to the weakest count as first with it
SHOWN_PARTS = 4
ROUND_N = 10

# what the page calls a part, and the meshes that draw it: at which end of the car (None: both), and only the right one
Part = namedtuple('Part', 'name meshes end right bought', defaults=(None, False, False))
PARTS = {
    'arm_front': Part('Lower arm', ['arm_front_low_right'], 'front', right=True),
    'arm_rear': Part('Lower arm', ['arm_rear_low_right'], 'rear', right=True),
    'lower_front': Part('Lower arm', ['arm_front_low_right'], 'front', right=True),
    'lower_rear': Part('Lower arm', ['arm_rear_low_right'], 'rear', right=True),
    'upper_front': Part('Upper arm', ['arm_front_up'], 'front', right=True),
    'upper_rear': Part('Upper arm', ['arm_rear_up'], 'rear', right=True),
    'top_front': Part('Gearbox top', ['gearbox_top'], 'front'),
    'top_rear': Part('Gearbox top', ['gearbox_top_rear'], 'rear'),
    'mount': Part('Shock mount', ['shock_mount_one']),        # at the end that is hit
    'plate_front': Part('Bottom plate', ['floor_front']),
    'plate_rear': Part('Bottom plate', ['floor_rear']),
    'hub_front': Part('Front hub', ['st_hub_right'], 'front', right=True),
    'hub_rear': Part('Rear hub', ['rear_hub'], 'rear', right=True),
    'servo_link': Part('Servo link', ['st_servo_link']),
    'servo': Part('Servo', ['sx_servo', 'sx_servo_arm'], bought=True),
    'antenna': Part('Antenna’s seat', ['lid', 'antenna']),
    'spoiler': Part('Rear spoiler', ['spoiler']),
    'inserts': Part('Gearbox bottom', ['gearbox_bottom'], 'rear'),
    'bumper': Part('Front bumper', ['bumper']),
    'adapter': Part('Front adapter', ['front_adapter']),
    'bottom_front': Part('Gearbox bottom', ['gearbox_bottom'], 'front'),
}

# kind: how crash_scenes.py plays it. end: the end of the car that is hit. limits: part to N at the wheel, or where the car
# is hit. push: that force in words. shown: the part up to which the scene breaks the car, which sets the speed it shows
Crash = namedtuple('Crash', 'kind end name limits push shown bends', defaults=((),))


def _at_wheel(limits, share):
    return {part: newtons / share for part, newtons in limits.items()}


def _of_end(limits, end):
    own = {part: newtons for part, newtons in limits.items() if part.endswith(end)}
    return dict(own, **({'mount': limits['mount']} if 'mount' in limits else {}))


def _landing(end):
    return Crash('landing', end, 'Hard landing on a %s wheel' % end, _at_wheel(_of_end(LANDING_N, end), SHOCK_N_PER_WHEEL_N[end]),
                 'Push up on the wheel', 'mount')


def _curb(end):
    limits = _at_wheel(_of_end(CURB_N, end), ARM_SHARE_AT_AXLE)
    limits['hub_' + end] = HUB_CURB_N[end]
    if end == 'front':
        limits.update(servo_link=SERVO_LINK_N / SERVO_LINK_SHARE, servo=SERVO_HOLDS_N / SERVO_LINK_SHARE)
    if end == 'front':
        return Crash('curb', end, 'Front wheel against a curb', limits, 'Push back on the wheel', 'servo_link')
    return Crash('curb', end, 'Reversing into a curb', limits, 'Push forward on the wheel', 'hub_rear')


def _sideways(end):
    limits = _at_wheel(_of_end(SIDE_LOWER_N, end), LOWER_ARM_SHARE_AT_FOOT)
    limits.update(_at_wheel(_of_end(SIDE_UPPER_N, end), UPPER_ARM_SHARE_AT_FOOT))
    limits['hub_' + end] = HUB_SIDE_N[end]
    return Crash('sideways', end, 'Sliding sideways into a curb, %s wheel' % end, limits,
                 'Push inward at the tire’s foot', 'hub_' + end)


CRASHES = [
    *[crash(end) for crash in (_landing, _curb, _sideways) for end in ('front', 'rear')],
    Crash('head_on', 'front', 'Bumper’s end against a post', {'adapter': ADAPTER_N, 'bottom_front': FRONT_INSERTS_N},
          'Push back on the bumper’s end', 'adapter', bends=('bumper',)),
    Crash('roll_over', 'rear', 'Roll-over', {'antenna': ANTENNA_TIP_N, 'spoiler': SPOILER_TIP_N, 'inserts': REAR_INSERTS_N},
          'Push on the spoiler’s tip', 'spoiler'),
]


def order(crash):
    """[part, N, rank] from the weakest up. Parts that give together share a rank."""
    ranked = []
    for part, newtons in sorted(crash.limits.items(), key=lambda limit: limit[1])[:SHOWN_PARTS]:
        together = ranked and ranked[-1][2] == 1 and newtons <= FIRST_TOGETHER * ranked[0][1]
        ranked.append((part, newtons, 1 if together or not ranked else ranked[-1][2] + 1))
    return ranked


def _drop_cm(crash, newtons):
    pushes = SHOCK_N_BY_DROP_CM[crash.end]
    shock_n = newtons * SHOCK_N_PER_WHEEL_N[crash.end]
    for (low_cm, low_n), (high_cm, high_n) in zip(pushes, pushes[1:]):
        if low_n <= shock_n <= high_n:
            return low_cm + (high_cm - low_cm) * (shock_n - low_n) / (high_n - low_n)
    raise SystemExit('no drop height for %.0f N on the shock' % shock_n)


def _kmh(crash, newtons):
    if crash.kind == 'landing':
        return math.sqrt(2 * GRAVITY * _drop_cm(crash, newtons) / 100) * KMH_PER_M_S
    if crash.kind == 'head_on':
        return BUMPER_END_KMH_PER_N * newtons
    spring, mass = SPRING_AND_MASS[crash.kind]
    return newtons / math.sqrt(spring * 1000 * mass) * KMH_PER_M_S


def _rounded(value, step):
    return max(step, round(value / step) * step)


def _drop_words(crash, newtons):
    return '%d cm drop' % _rounded(_drop_cm(crash, newtons), ROUND_CM)


def _words(crash, key, newtons):
    part = PARTS[key]
    speed = _drop_words(crash, newtons) if crash.kind == 'landing' else '%d km/h' % _rounded(_kmh(crash, newtons), 1)
    return '%s%s · %d N · %s' % (part.name, ' forced back' if part.bought else '', _rounded(newtons, ROUND_N), speed)


def shown_test(crash):
    """The speed and the push that the scene shows."""
    newtons = _rounded(crash.limits[crash.shown], ROUND_N)
    return dict(kmh=round(_kmh(crash, newtons), 1), falls=crash.kind in ('landing', 'roll_over'),
                drop=_drop_words(crash, newtons) if crash.kind == 'landing' else '',
                push='%s: %d N, the weight of %d kg' % (crash.push, newtons, round(newtons / GRAVITY)))


def marks(crash):
    """The parts the page colors: (key, words, rank). Rank 0 only bends."""
    bending = [(key, PARTS[key].name + ', springs back', 0) for key in crash.bends]
    return bending + [(key, _words(crash, key, newtons), rank) for key, newtons, rank in order(crash)]


def rows_in_words():
    """(crash, what gives first, what comes next) in words."""
    rows = []
    for crash in CRASHES:
        words = [(rank, _words(crash, key, newtons)) for key, newtons, rank in order(crash)]
        rows.append((crash.name, [text for rank, text in words if rank == 1], [text for rank, text in words if rank > 1]))
    return rows


if __name__ == '__main__':
    for name, first, later in rows_in_words():
        print('%s\n   first: %s\n   then:  %s' % (name, '; '.join(first), '; '.join(later)))
