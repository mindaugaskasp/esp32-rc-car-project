# Every screw, insert, nut and washer the guide draws, each in its chapter's own axes, and the kinds of hardware to buy.
# The chapters name their hardware by the keys of HARDWARE; the page gets the table as it stands, in this order.
from chassis import CLAMP_BARS_TOP_Z
from chassis import CLAMP_BAR_MM
from chassis import CLAMP_BAR_RECESS_MM
from chassis import FRONT
from chassis import FRONT_TO_REAR_Y
from chassis import GEARBOX_BOTTOMS_ON_THE_BENCH
from chassis import LOWER
from chassis import MOTOR_STOP_ON_CAR
from chassis import REAR
from chassis import SHOCK_MOUNT_SCREWS_Y
from chassis import SIDES
from chassis import UPPER
from chassis import at_end
from chassis import on_arm
from geometry import add
from geometry import along
from geometry import from_to
from geometry import negated
from geometry import rounded
from spec import ARM_HINGE_X
from spec import BAR_Y
from spec import BAR_Z
from spec import BOX_BOSS_TOP
from spec import BOX_INSERT_FROM_END
from spec import BOX_MOTOR_END_Y
from spec import BOX_ON_BRACE_Y
from spec import BOX_SCREW_MOTOR_END_Y
from spec import BOX_SCREW_STEERING_END_Y
from spec import BOX_SCREW_X
from spec import BOX_STEERING_END_Y
from spec import BRACE_TOP
from spec import BUMPER_HOLES_X
from spec import DOWN
from spec import ESC_HOLDER_ON_BRACE_Y
from spec import ESC_HOLDER_SCREWS
from spec import GEARBOX_ON_CAR
from spec import HAND_SCREW
from spec import HUB_X
from spec import HUB_Y
from spec import HUB_Z
from spec import KNOB_UNDERSIDE
from spec import LEFT
from spec import LID_LUG_TOP
from spec import LOWER_ARM_HINGE_Z
from spec import PHONE_FOOT_TOP
from spec import PHONE_HINGE_Y
from spec import PHONE_HINGE_Z
from spec import PLOW_HINGE
from spec import POST_OUTER_ARM_END
from spec import POST_X
from spec import POST_Y
from spec import RIGHT
from spec import SERVO_LINK_AT_ARM
from spec import STAND_KNOB_HEAD_SEAT
from spec import TO_FRONT
from spec import TO_LEFT
from spec import TO_REAR
from spec import TO_RIGHT
from spec import UP
from spec import UPPER_ARM_HINGE_Z
from spec import hub_ball
from spec import hub_screw_axis
from spec import post_ball
from spec import post_screw_axis

GUARD_SCREWS_X = (-47, 47)

# kind: its length in mm as drawn
LENGTH_MM = {
    's_m2x6': 6,
    's_m3x8': 8,
    's_m3x12': 12,
    's_m3x16': 16,
    's_m3x20': 20,
    's_m3x25': 25,
    's_m3x25cap': 25,
    's_m4x8': 8,
    's_m4x10': 10,
    's_m4x12': 12,
    's_m4x16': 16,
    's_m4x20': 20,
    's_m4x25': 25,
    's_m4x30': 30,
    's_m4x35': 35,
    's_wood45x50': 50,
    'w_m4': .8,
    'i_m3': 5.7,
    'i_m4': 8.1,
    'n_m3': 4,
    'n_m4': 5,
    'w_m3': .8,
    'clamp': 0,
}

# kind: its color in the pictures and in the screw table
COLOR = {
    's_m2x6': '#7c3aed',
    's_m3x8': '#b4bcc6',
    's_m3x12': '#1f6feb',
    's_m3x16': '#0b8f4d',
    's_m3x20': '#6d28d9',
    's_m3x25': '#b91c1c',
    's_m3x25cap': '#7f1d1d',
    's_m3x25csk': '#e0245e',
    's_m4x8': '#c026d3',
    's_m4x10': '#78350f',
    's_m4x12': '#0e7490',
    's_m4x20': '#be185d',
    's_m4x16': '#c2410c',
    's_m4x25': '#1e3a8a',
    's_m4x30': '#0f766e',
    's_m4x35': '#4d7c0f',
    's_wood45x50': '#57606a',
    'w_m4': '#94a3b8',
    'i_m3': '#c8962e',
    'i_m4': '#a16207',
    'n_m3': '#64748b',
    'n_m4': '#475569',
    'w_m3': '#94a3b8',
    'clamp': '#7b8794',
}

# the rows of the screw table: (kind, name, note)
TO_BUY = [
    ('i_m3', 'M3 heat insert, 5.7 mm long', 'Ruthex RX-M3x5.7'),
    ('i_m4', 'M4 heat insert, 8.1 mm long', 'Ruthex RX-M4x8.1'),
    ('s_m4x8', 'M4×8 screw', ''),
    ('s_m4x10', 'M4×10 screw', 'Two with low round heads, one with a cap head'),
    ('s_m4x12', 'M4×12 screw', ''),
    ('s_m4x16', 'M4×16 screw', ''),
    ('s_m4x20', 'M4×20 screw', ''),
    ('s_m4x25', 'M4×25 screw', ''),
    ('s_m4x30', 'M4×30 screw', ''),
    ('s_m4x35', 'M4×35 screw', ''),
    ('s_m3x8', 'M3×8 screw', ''),
    ('s_m3x12', 'M3×12 screw', ''),
    ('s_m3x16', 'M3×16 screw', ''),
    ('s_m3x20', 'M3×20 screw', ''),
    ('s_m3x25', 'M3×25 screw', ''),
    ('s_wood45x50', 'Wood screw 4.5 × 50 mm, countersunk', 'With a plug that suits the wall'),
    ('n_m3', 'M3 lock nut with nylon ring', 'DIN 985'),
    ('n_m4', 'M4 lock nut with nylon ring', 'DIN 985'),
    ('w_m3', 'M3 large washer, 9 mm across', 'DIN 9021, or the printed ones from plate 15'),
    ('w_m4', 'M4 washer, metal, 9 mm across', ''),
]

# kind: its name when it is clicked in the picture
NAME = {
    **{kind: name for kind, name, _ in TO_BUY},
    's_m2x6': 'M2×6 screw for plastic',
    's_m3x25cap': 'M3×25 screw',
    's_m3x25csk': 'M3×25 screw, countersunk',
    'clamp': 'Cable ties',
}

# how far a piece stands off its hole while a step shows it going in, beyond its own length
INSERT_STANDS_OFF_MM = 14
OTHERS_STAND_OFF_MM = 12


def hardware(kind, places, direction, label=None, stands_off=None, comes_from=None, **more):
    """Like pieces that go in together, as the page reads them.

    typ    the kind, a key of LENGTH_MM
    pos    where each piece ends up
    dir    the way it points when it is in
    frm    the side it comes in from. Left out: against dir
    out    how far it stands off while the step shows it going in. Left out: its length and a little more
    lab    its label in the picture
    more:  at     where a piece that sits in no hole is drawn
           first  1 when only the first piece carries the label
           ways   the side each place's piece comes in from, where they differ
           early  True where it goes into its part before the step's parts come together
           into   how the name of the part it goes into begins, where another part lies closer
           hole   how far a piece first backs straight out of its hole, where comes_from leads aside
           mv     the group it follows when the car's steering or suspension moves
           mvs    one such group for each piece
    """
    if comes_from is None:
        comes_from = negated(direction)
    if stands_off is None:
        stands_off = LENGTH_MM[kind] + (INSERT_STANDS_OFF_MM if kind[0] == 'i' else OTHERS_STAND_OFF_MM)
    return dict(
        typ=kind,
        pos=[rounded(place, 3) for place in places],
        dir=[round(float(coordinate), 4) for coordinate in direction],
        frm=[round(float(coordinate), 4) for coordinate in comes_from],
        out=stands_off,
        lab=label,
        at=more.get('at'),
        first=more.get('first'),
        ways=more.get('ways') and [rounded(way, 4) for way in more['ways']],
        hole=more.get('hole'),
        early=more.get('early'),
        into=more.get('into'),
        mv=more.get('mv'),
        mvs=more.get('mvs'),
    )


def _on_axis(point, axis, distance):
    """One place on a leaning screw's line, a distance from the ball it goes through."""
    return [rounded(along(point, axis, distance), 4)]


def _axis(direction):
    return rounded(direction, 4)


BOX_INSERTS_Y = (BOX_STEERING_END_Y + BOX_INSERT_FROM_END, BOX_MOTOR_END_Y - BOX_INSERT_FROM_END)
BRACE_END_SCREWS_X = (-10, 10)
MOTOR_MOUNT_SCREWS = ((-14.2, -78.5), (5, -78.5), (-14.2, -43.5), (5, -43.5))      # the last one is under the motor
MOTOR_SCREWS_HEAD_Z = CLAMP_BARS_TOP_Z - CLAMP_BAR_MM - LENGTH_MM['w_m3']
MOTOR_LAST_SCREW_HEAD_Z = MOTOR_SCREWS_HEAD_Z + CLAMP_BAR_RECESS_MM      # its washer lies in the bar's recess
MOTOR_STOP_MM = 8.6
BOTTOM_PLATE_SEAT_Z = -5.6         # M4 heads sit 4.4 deep in the bottom plate's underside
RAIL_FLOOR_SCREWS_Y = (-67, -17, 23, 73)
RAIL_WALL_INSERTS_Y = (48, -42)
REAR_POST = (-41.5, -74.6)
PHONE_JAW_SCREWS_X = (-15, 15)
PHONE_JAW_SCREWS_Z = PHONE_HINGE_Z + 65
PHONE_HINGE_HOLES_Z = (PHONE_HINGE_Z, PHONE_HINGE_Z + 14)
SERVO_ARM_HOLE = SERVO_LINK_AT_ARM[1:]
KINGPIN_FROM_AXLE = 28.8
BUMPER_WASHER_Y = 190.2
BUMPER_SCREW_Y = 191
BUMPER_HOLES_Z = 15
PLOW_INSERTS_X = (-25.973, 25.973)
PLOW_BLADE_SCREWS_X = (-105, -15, 15, 105)
PLOW_HINGE_LINE = PLOW_HINGE[1:]
PLOW_HEIGHT_SCREW_Y = 247.6
# ---- the structure at the car's front end. The rear end is the same, turned half round
GEARBOX_MIDDLE_Y = GEARBOX_ON_CAR[1]
SEAM_Z = GEARBOX_ON_CAR[2]
INSERT_FACE_FROM_MIDDLE = 30
INSERTS_BELOW_SEAM = -10
HALVES_SCREWS_X = (-20, 20)
HALVES_SCREWS_FROM_MIDDLE = 22.95   # where the slanted screws cross the seam
HALVES_SCREW_HEAD_MM = 5            # their heads sit this far above the seam, along the screw
SPOILER_END_HEAD_MM = 4.5           # at the rear gearbox's end face
SLANT = 2 ** -.5
UPPER_HINGE_HEAD_FROM_MIDDLE = 20.3
LOWER_HINGE_END_HEAD_Y = 178
LOWER_HINGE_INNER_HEAD_Y = 132.4
MOUNT_SCREWS_X = (-15, 15)
MOUNT_SCREW_SEAT_Z = 76         # its head sits deep in the mount, on 16 mm of plastic
SHOCK_SCREWS_X = (-30, 30)
SHOCK_SCREWS_Z = 80
SHOCK_SCREW_HEAD_Y = 187        # on the front of the shock's eye
SHOCK_NUT_Y = 168.85            # the nut's seat, 9.9 mm behind the mount's front face
# in the right arm's own axes, as chassis.on_arm() takes them. The rear arms carry their shocks on the other face
SHOCK_LOWER_HEAD = {FRONT: (45.48, 28.25, -1.8), REAR: (44.97, -28.25, -1.85)}
SHOCK_LOWER_NUT = {FRONT: (45.48, 10.1, -1.8), REAR: (44.97, -10.1, -1.85)}
HUB_SCREW_HEAD = {UPPER: (77.5, -11, 0), LOWER: (78.97, -11, -2.5)}
HUB_SCREW_NUT = {UPPER: (77.5, 8.8, 0), LOWER: (78.97, 9.2, -2.5)}
# the rear upper arms are one part, turned half round for the left side: there the screw goes in from the front
FROM_THE_REAR = [(LOWER, RIGHT), (LOWER, LEFT), (UPPER, RIGHT)]
FROM_THE_FRONT = [(UPPER, LEFT)]
STEERING_BASE_M4_X = (37, -37)
STEERING_BASE_M3_X = (45, -45)
STEERING_BASE_SCREWS_Y = POST_Y + .2


def _halves_screws(end, toward_end, head_mm):
    """The two slanted screws on one side of a gearbox. toward_end: 1 at the car's end, -1 toward its middle.
    Returns their heads' places and their direction."""
    from_middle = toward_end * (HALVES_SCREWS_FROM_MIDDLE + head_mm * SLANT)
    heads = [at_end(end, (x, GEARBOX_MIDDLE_Y + from_middle, SEAM_Z + head_mm * SLANT)) for x in HALVES_SCREWS_X]
    toward_front = toward_end if end == FRONT else -toward_end
    return heads, (0, -toward_front * SLANT, -SLANT)


def _hinge_screws(end, head_y, z):
    return [at_end(end, (x, head_y, z)) for x in (-ARM_HINGE_X, ARM_HINGE_X)]


def _on_arms(end, level, point):
    return [on_arm(end, level, side, point) for side in SIDES]


def _up_from_arms(end, level):
    return [from_to(on_arm(end, level, side, (0, 0, 0)), on_arm(end, level, side, (0, 0, 1))) for side in SIDES]


def _on_hub_screws(places, arms):
    return [on_arm(REAR, level, side, places[level]) for level, side in arms]


HARDWARE = {
    # ---- brace
    'br_ins_box': hardware(
        'i_m4',
        [(-BOX_SCREW_X, BOX_ON_BRACE_Y + BOX_SCREW_MOTOR_END_Y, BRACE_TOP),
         (BOX_SCREW_X, BOX_ON_BRACE_Y + BOX_SCREW_STEERING_END_Y, BRACE_TOP)],
        DOWN, 'M4 insert'),
    'br_ins_esc': hardware(
        'i_m4',
        [(x, ESC_HOLDER_ON_BRACE_Y + y, BRACE_TOP) for x, y in ESC_HOLDER_SCREWS],
        DOWN, 'M4 insert'),
    'br_bolt_m': hardware(
        's_m3x16', [(x, y, 9.6) for x in BRACE_END_SCREWS_X for y in (5, 15)], DOWN, '4 × M3×16'),
    'br_bolt_s': hardware(
        's_m3x16', [(x, y, 9.6) for x in BRACE_END_SCREWS_X for y in (249, 259)], DOWN, '4 × M3×16'),

    # ---- ESP32 box and its lid
    'bx_ins': hardware('i_m3', [(0, y, BOX_BOSS_TOP) for y in BOX_INSERTS_Y], DOWN, 'M3 insert'),
    'bx_scr': hardware(
        's_m4x12',
        [(-BOX_SCREW_X, BOX_SCREW_MOTOR_END_Y, 4), (BOX_SCREW_X, BOX_SCREW_STEERING_END_Y, 4)],
        DOWN, 'M4×12'),
    'ld_scr': hardware('s_m3x12', [(0, y, LID_LUG_TOP) for y in BOX_INSERTS_Y], DOWN, 'M3×12'),

    # ---- ESC holder
    'es_scr': hardware('s_m4x12', [(x, y, 5) for x, y in ESC_HOLDER_SCREWS], DOWN, 'M4×12'),

    # ---- battery rail
    'ra_ins_low': hardware('i_m3', [(-55, y, 0) for y in RAIL_FLOOR_SCREWS_Y], UP, 'M3 insert'),
    'ra_ins_top': hardware('i_m3', [(-70.5, y, 37.6) for y in RAIL_WALL_INSERTS_Y], DOWN, 'M3 insert'),
    'ra_nut': hardware('n_m3', [(*REAR_POST, 19)], UP, 'lock nut', stands_off=22, comes_from=TO_REAR),
    'ra_post': hardware('s_m3x20', [(*REAR_POST, 3.3)], UP, 'M3×20'),
    'ra_edge': hardware('s_m3x12', [(-72, y, -7) for y in (-44, 6, 20, 65)], UP, 'M3×12'),
    'ra_floor': hardware('s_m3x12', [(-55, y, -6.4) for y in RAIL_FLOOR_SCREWS_Y], UP, 'M3×12'),
    'ra_cover': hardware('s_m3x12', [(-78.1, y, 5.4) for y in (-53, -12, 28, 56)], TO_RIGHT, 'M3×12'),

    # ---- battery frame
    'fr_scr': hardware('s_m3x12', [(-70.5, y, 6.2) for y in RAIL_WALL_INSERTS_Y], DOWN, 'M3×12'),

    # ---- motor mount
    'mo_nut_rear': hardware(
        'n_m3', [(x, y, 4) for x, y in MOTOR_MOUNT_SCREWS[:2]], UP, 'lock nut', stands_off=14, comes_from=TO_REAR),
    'mo_nut_side': hardware(
        'n_m3', [(*MOTOR_MOUNT_SCREWS[2], 4)], UP, 'lock nut', stands_off=18, comes_from=TO_LEFT),
    'mo_nut_low': hardware(
        'n_m3', [(*MOTOR_MOUNT_SCREWS[3], 3)], UP, 'lock nut', stands_off=20, comes_from=UP),
    'mo_face': hardware('s_m3x8', [(-12.5, -79, 25.5), (12.5, -79, 25.5)], TO_FRONT, 'M3×8, into the motor'),
    'mo_slot16': hardware(
        's_m3x16', [(x, y, MOTOR_SCREWS_HEAD_Z) for x, y in MOTOR_MOUNT_SCREWS[:3]], UP, 'M3×16', stands_off=40),
    'mo_slot12': hardware(
        's_m3x12', [(*MOTOR_MOUNT_SCREWS[3], MOTOR_LAST_SCREW_HEAD_Z)], UP, 'M3×12, under the motor', stands_off=40),
    'mo_wash': hardware(
        'w_m3', [(x, y, MOTOR_SCREWS_HEAD_Z) for x, y in MOTOR_MOUNT_SCREWS[:3]]
        + [(*MOTOR_MOUNT_SCREWS[3], MOTOR_LAST_SCREW_HEAD_Z)], UP, stands_off=26),
    'mo_clamp': hardware('clamp', [(0, 0, 0)], UP, '2 cable ties', stands_off=0, at=(6, -52, 45)),

    # ---- gear gap
    'gap_stop_ins': hardware(
        'i_m3', [add(MOTOR_STOP_ON_CAR, (0, 0, MOTOR_STOP_MM))], DOWN, 'M3 insert', stands_off=30),
    'gap_stop': hardware('s_m3x12', [add(MOTOR_STOP_ON_CAR, (0, 0, -6))], UP, 'M3×12'),

    # ---- side guards
    'gu_nut': hardware(
        'n_m3',
        [(72, -44, 10.9), (72, 6, 10.9), (72, 65, 10.9), (55, -67, 10.9), (55, -17, 10.9)],
        UP, 'lock nut', stands_off=26, comes_from=UP),
    'gu_adjnut': hardware('n_m3', [(61, -58.5, 7)], TO_LEFT, 'lock nut', stands_off=26, comes_from=UP),
    'gu_adj': hardware('s_m3x25', [(68.65, -58.5, 7)], TO_LEFT, 'M3×25, adjuster'),
    'gu_edge': hardware('s_m3x25', [(72, -44, -7), (72, 6, -7), (72, 65, -7)], UP, 'M3×25'),
    'gu_floor': hardware('s_m3x20', [(55, -67, -5), (55, -17, -5)], UP, 'M3×20'),

    # ---- phone stand
    'ph_ins': hardware('i_m3', [(*HAND_SCREW, 8.6)], DOWN, 'M3 insert'),
    'ph_base': hardware(
        's_m3x25', [(x, y, 5.4) for x in BRACE_END_SCREWS_X for y in (5, 15)], DOWN, '4 × M3×25'),
    'ph_knut': hardware('n_m3', [(*HAND_SCREW, PHONE_FOOT_TOP)], UP, 'lock nut', stands_off=14, comes_from=DOWN, early=True),
    'ph_lock': hardware('s_m3x16', [(*HAND_SCREW, KNOB_UNDERSIDE + STAND_KNOB_HEAD_SEAT)], DOWN, 'M3×16', stands_off=30, early=True),
    'ph_jnut': hardware(
        'n_m3', [(x, PHONE_HINGE_Y + 4 + 5.7, PHONE_JAW_SCREWS_Z) for x in PHONE_JAW_SCREWS_X],
        TO_REAR, 'lock nut', stands_off=24, comes_from=TO_REAR),
    'ph_jaw': hardware(
        's_m3x12', [(x, PHONE_HINGE_Y + 12 + 5.5, PHONE_JAW_SCREWS_Z) for x in PHONE_JAW_SCREWS_X],
        TO_REAR, 'M3×12'),
    'ph_hin1': hardware('s_m3x16', [(19.1, PHONE_HINGE_Y, z) for z in PHONE_HINGE_HOLES_Z], TO_LEFT, 'M3×16'),
    'ph_hin2': hardware('s_m3x16', [(-19.1, PHONE_HINGE_Y, z) for z in PHONE_HINGE_HOLES_Z], TO_RIGHT, 'M3×16'),
    'ph_hnut1': hardware(
        'n_m3', [(7.4, PHONE_HINGE_Y, z) for z in PHONE_HINGE_HOLES_Z],
        TO_LEFT, 'lock nut', stands_off=5, comes_from=TO_LEFT),
    'ph_hnut2': hardware(
        'n_m3', [(-7.4, PHONE_HINGE_Y, z) for z in PHONE_HINGE_HOLES_Z],
        TO_RIGHT, stands_off=5, comes_from=TO_RIGHT),

    # ---- steering: the bar, then the joints on the car's right, which carry the labels
    'st_bar': hardware('s_m3x12', [(x, BAR_Y, 40.6) for x in (-POST_X, POST_X)], DOWN, 'M3×12', stands_off=62),
    'st_arm': hardware(
        's_m3x25', _on_axis(post_ball(RIGHT), post_screw_axis(RIGHT), -4.5), _axis(post_screw_axis(RIGHT)),
        'M3×25 from below', stands_off=46, mv='postR'),
    'st_armn': hardware(
        'n_m3', _on_axis(post_ball(RIGHT), post_screw_axis(RIGHT), 14.4), _axis(post_screw_axis(RIGHT)),
        'lock nut in its pocket', stands_off=14, comes_from=_axis(post_screw_axis(RIGHT)), mv='postR'),
    'st_hub': hardware(
        's_m3x25', _on_axis(hub_ball(RIGHT), hub_screw_axis(RIGHT), 4.5), _axis(negated(hub_screw_axis(RIGHT))),
        'M3×25 from above', stands_off=50, mv='hubR'),
    'st_srv': hardware('s_m3x20', [(*POST_OUTER_ARM_END, 42.5)], DOWN, 'M3×20', stands_off=42, mv='postR'),
    'st_srvn': hardware(
        'n_m3', [(*POST_OUTER_ARM_END, 29)], DOWN, 'lock nut', stands_off=12, comes_from=DOWN, mv='postR'),
    'st_horn': hardware('s_m3x16', [(56.7, *SERVO_ARM_HOLE)], TO_RIGHT, 'M3×16', stands_off=30, mv='horn'),
    'st_hornn': hardware(
        'n_m3', [(67.2, *SERVO_ARM_HOLE)], TO_RIGHT, 'lock nut', stands_off=14, comes_from=TO_RIGHT, mv='horn'),

    # ---- the screws the front hubs turn on, from above and from below
    'st_king': hardware(
        's_m3x16', [(x, HUB_Y, HUB_Z + KINGPIN_FROM_AXLE) for x in (HUB_X, -HUB_X)],
        DOWN, 'M3×16', stands_off=26, first=1, mvs=['hubR', 'hubL']),
    'st_king2': hardware(
        's_m3x16', [(x, HUB_Y, HUB_Z - KINGPIN_FROM_AXLE) for x in (HUB_X, -HUB_X)],
        UP, 'M3×16', stands_off=26, first=1, mvs=['hubR', 'hubL']),

    # ---- front quick connect
    'qc_ins': hardware('i_m3', [(0, 192, 26.6)], DOWN, 'M3 insert'),
    'qc_wash': hardware('w_m4', [(x, 188, 15) for x in BUMPER_HOLES_X], TO_FRONT, 'M4 washer', stands_off=52, comes_from=TO_FRONT),
    'qc_scr': hardware('s_m4x16', [(x, 188.8, 15) for x in BUMPER_HOLES_X], TO_REAR, 'M4×16', stands_off=66),
    'qc_nut': hardware('n_m3', [(0, 192, 36)], UP, 'lock nut', stands_off=16, comes_from=DOWN),
    'qc_hand': hardware('s_m3x25', [(0, 192, 43)], DOWN, 'M3×25'),
    # two in each accessory's adapter, in the accessory's own place
    **{key + '_ains': hardware('i_m4', [(x, 183, 15) for x in BUMPER_HOLES_X], TO_REAR, 'M4 insert')
       for key in ('bu', 'or', 'sv', 'pl')},

    # ---- wall bracket, with the car's front up
    'wa_scr': hardware('s_wood45x50', [(x, 76, 192) for x in (-50, 50)], TO_FRONT, 'wood screw, 4.5 × 50'),

    # ---- bumper: washer and screw drop into the open cell, then go in from the front
    'bu_wash': hardware(
        'w_m4', [(x, BUMPER_WASHER_Y, BUMPER_HOLES_Z) for x in BUMPER_HOLES_X],
        TO_FRONT, 'M4 washer', stands_off=44, comes_from=UP, hole=18),
    'bu_scr': hardware(
        's_m4x16', [(x, BUMPER_SCREW_Y, BUMPER_HOLES_Z) for x in BUMPER_HOLES_X],
        TO_REAR, 'M4×16', stands_off=44, comes_from=UP, hole=18),

    # ---- off-road bumper: its own two screws hang in the open cell from below, and the guard's screws go in from the front
    'or_wash': hardware(
        'w_m4', [(x, BUMPER_WASHER_Y, BUMPER_HOLES_Z) for x in BUMPER_HOLES_X],
        TO_FRONT, 'M4 washer', stands_off=44, comes_from=DOWN, hole=18),
    'or_scr': hardware(
        's_m4x16', [(x, BUMPER_SCREW_Y, BUMPER_HOLES_Z) for x in BUMPER_HOLES_X],
        TO_REAR, 'M4×16', stands_off=44, comes_from=DOWN, hole=18),
    'or_gwash': hardware('w_m3', [(x, 259, 31) for x in GUARD_SCREWS_X], TO_FRONT, 'large washer', stands_off=16, comes_from=TO_FRONT),
    'or_gscr': hardware('s_m3x16', [(x, 259.8, 31) for x in GUARD_SCREWS_X], TO_REAR, 'M3×16', stands_off=30),
    'or_gnut': hardware('n_m3', [(x, 246.75, 31) for x in GUARD_SCREWS_X], TO_FRONT, 'lock nut', stands_off=40, comes_from=DOWN, hole=8),

    # ---- V snow shovel: the same two holes as the bumper. Each screw carries a printed knob
    'sv_wash': hardware(
        'w_m4', [(x, BUMPER_WASHER_Y, BUMPER_HOLES_Z) for x in BUMPER_HOLES_X],
        TO_FRONT, 'M4 washer', stands_off=44, comes_from=UP, hole=18),
    'sv_scr': hardware(
        's_m4x16', [(x, BUMPER_SCREW_Y, BUMPER_HOLES_Z) for x in BUMPER_HOLES_X],
        TO_REAR, 'M4×16', stands_off=44, comes_from=UP, hole=18),

    # ---- snow plow, in the bumper's place. The swivel and the push frame share one origin, the hinge
    'pl_ins': hardware('i_m3', [(x, 252.756, -26.5) for x in PLOW_INSERTS_X], DOWN, 'M3 insert'),
    'pl_ton': hardware(
        's_m3x20', [(x, 304.6, -32.6) for x in PLOW_BLADE_SCREWS_X], DOWN, 'M3×20', stands_off=34),
    'pl_tonn': hardware(
        'n_m3', [(x, 304.6, -46) for x in PLOW_BLADE_SCREWS_X], DOWN, 'lock nut', stands_off=14, comes_from=DOWN),
    'pl_hin1': hardware('s_m3x20', [(39.3, *PLOW_HINGE_LINE)], TO_LEFT, 'M3×20', stands_off=34),
    'pl_hin2': hardware('s_m3x20', [(-39.3, *PLOW_HINGE_LINE)], TO_RIGHT, 'M3×20', stands_off=34),
    'pl_hnut1': hardware(
        'n_m3', [(25.9, *PLOW_HINGE_LINE)], TO_LEFT, 'lock nut', stands_off=7, comes_from=TO_LEFT),
    'pl_hnut2': hardware('n_m3', [(-25.9, *PLOW_HINGE_LINE)], TO_RIGHT, stands_off=7, comes_from=TO_RIGHT),
    'pl_wash': hardware(
        'w_m4', [(x, BUMPER_WASHER_Y, BUMPER_HOLES_Z) for x in BUMPER_HOLES_X],
        TO_FRONT, 'M4 washer', stands_off=30, comes_from=TO_FRONT),
    'pl_scr': hardware(
        's_m4x16', [(x, BUMPER_SCREW_Y, BUMPER_HOLES_Z) for x in BUMPER_HOLES_X], TO_REAR, 'M4×16', stands_off=44),
    'pl_ang': hardware('s_m3x12', [(x, 214.444, -16.3) for x in PLOW_INSERTS_X], DOWN, 'M3×12', stands_off=30),
    # the same two screws again, in the two holes on the car's left
    'pl_ang_r': hardware(
        's_m3x12', [(-25.973, 214.444, -16.3), (-73.051, 236.398, -16.3)], DOWN, 'M3×12', stands_off=30),
    # the height screw hangs in the swivel's tab by its head, and its lock nut slides into the push frame's slot
    # from the blade's side. Drawn with the head touching the tab
    'pl_hnut': hardware(
        'n_m3', [(0, PLOW_HEIGHT_SCREW_Y, -34.65)], DOWN, 'lock nut', stands_off=16, comes_from=TO_FRONT),
    'pl_hscr': hardware('s_m3x20', [(0, PLOW_HEIGHT_SCREW_Y, -21.3)], DOWN, 'M3×20', stands_off=34),
    # the same screw again, with the blade turned to the car's right
    'pl_hscr_r': hardware('s_m3x20', [(-35.5, 255.47, -21.3)], DOWN, 'height screw', stands_off=0),

    # ---- bottom plate: the halves
    'bp_join': hardware('s_m4x10', [(-20, 48, 0), (-20, -22, 0), (20, -22, 0)], DOWN, 'M4×10', stands_off=46),
    'bp_join8': hardware('s_m4x8', [(20, 48, -2)], DOWN, 'M4×8, sunk', stands_off=46),

    # ---- gearboxes: inserts on the bench, the bottoms, then the slanted screws, two at each end of each gearbox
    'gb_ins': hardware(
        'i_m4', [add(middle, (x, INSERT_FACE_FROM_MIDDLE, INSERTS_BELOW_SEAM))
                 for middle in GEARBOX_BOTTOMS_ON_THE_BENCH for x in BUMPER_HOLES_X], TO_REAR, '4 × M4 insert'),
    'gb_low': hardware(
        's_m4x16', [at_end(end, (x, GEARBOX_MIDDLE_Y + y, BOTTOM_PLATE_SEAT_Z)) for end in (FRONT, REAR)
                    for x in (10, -10) for y in (-20, 20)], UP, 'M4×16', first=1),
    'gb_end': hardware('s_m4x30', *_halves_screws(FRONT, 1, HALVES_SCREW_HEAD_MM), 'M4×30'),
    'gb_mid': hardware('s_m4x30', *_halves_screws(FRONT, -1, HALVES_SCREW_HEAD_MM), 'M4×30'),
    'gbr_end': hardware('s_m4x30', *_halves_screws(REAR, 1, SPOILER_END_HEAD_MM), 'M4×30'),
    'gbr_mid': hardware('s_m4x30', *_halves_screws(REAR, -1, HALVES_SCREW_HEAD_MM), 'M4×30'),

    # ---- suspension arms: each hinge has a screw from the car's end and one from its middle. Front, then rear
    'ar_low_end': hardware(
        's_m4x25', _hinge_screws(FRONT, LOWER_HINGE_END_HEAD_Y, LOWER_ARM_HINGE_Z), TO_REAR, 'M4×25'),
    'ar_low_mid': hardware(
        's_m4x20', _hinge_screws(FRONT, LOWER_HINGE_INNER_HEAD_Y, LOWER_ARM_HINGE_Z), TO_FRONT, 'M4×20', stands_off=22),
    'ar_up_end': hardware(
        's_m4x20', _hinge_screws(FRONT, GEARBOX_MIDDLE_Y + UPPER_HINGE_HEAD_FROM_MIDDLE, UPPER_ARM_HINGE_Z),
        TO_REAR, 'M4×20', stands_off=34),
    'ar_up_mid': hardware(
        's_m4x20', _hinge_screws(FRONT, GEARBOX_MIDDLE_Y - UPPER_HINGE_HEAD_FROM_MIDDLE, UPPER_ARM_HINGE_Z),
        TO_FRONT, 'M4×20', stands_off=34),
    'arr_low_end': hardware(
        's_m4x25', _hinge_screws(REAR, LOWER_HINGE_END_HEAD_Y, LOWER_ARM_HINGE_Z), TO_FRONT, 'M4×25'),
    'arr_low_mid': hardware(
        's_m4x20', _hinge_screws(REAR, LOWER_HINGE_INNER_HEAD_Y, LOWER_ARM_HINGE_Z), TO_REAR, 'M4×20', stands_off=20),
    'arr_up_end': hardware(
        's_m4x20', _hinge_screws(REAR, GEARBOX_MIDDLE_Y + UPPER_HINGE_HEAD_FROM_MIDDLE, UPPER_ARM_HINGE_Z),
        TO_FRONT, 'M4×20', stands_off=34),
    'arr_up_mid': hardware(
        's_m4x20', _hinge_screws(REAR, GEARBOX_MIDDLE_Y - UPPER_HINGE_HEAD_FROM_MIDDLE, UPPER_ARM_HINGE_Z),
        TO_REAR, 'M4×20', stands_off=34),
    'arr_hub': hardware('s_m4x25', _on_hub_screws(HUB_SCREW_HEAD, FROM_THE_REAR), TO_FRONT, 'M4×25'),
    'arr_hubn': hardware(
        'n_m4', _on_hub_screws(HUB_SCREW_NUT, FROM_THE_REAR), TO_FRONT, 'M4 lock nut', stands_off=22, comes_from=TO_FRONT),
    'arr_hub2': hardware('s_m4x25', _on_hub_screws(HUB_SCREW_HEAD, FROM_THE_FRONT), TO_REAR, 'M4×25'),
    'arr_hubn2': hardware(
        'n_m4', _on_hub_screws(HUB_SCREW_NUT, FROM_THE_FRONT), TO_REAR, stands_off=22, comes_from=TO_REAR),

    # ---- shocks: the mount, the upper screws, the lower screws. Front, then rear
    'sm_m4': hardware(
        's_m4x35', [(x, SHOCK_MOUNT_SCREWS_Y, MOUNT_SCREW_SEAT_Z) for x in MOUNT_SCREWS_X], DOWN, 'M4×35'),
    'sm_scr': hardware(
        's_m3x25', [(x, SHOCK_SCREW_HEAD_Y, SHOCK_SCREWS_Z) for x in SHOCK_SCREWS_X], TO_REAR, 'M3×25', stands_off=62),
    'sm_nut': hardware(
        'n_m3', [(x, SHOCK_NUT_Y, SHOCK_SCREWS_Z) for x in SHOCK_SCREWS_X], TO_REAR, 'lock nut', stands_off=22,
        comes_from=TO_REAR),
    'sm_low': hardware(
        's_m3x25', _on_arms(FRONT, LOWER, SHOCK_LOWER_HEAD[FRONT]), TO_REAR, 'M3×25', stands_off=62),
    'sm_lown': hardware(
        'n_m3', _on_arms(FRONT, LOWER, SHOCK_LOWER_NUT[FRONT]), TO_REAR, 'lock nut', stands_off=22, ways=_up_from_arms(FRONT, LOWER)),
    'smr_m4': hardware(
        's_m4x35', [(x, FRONT_TO_REAR_Y - SHOCK_MOUNT_SCREWS_Y, MOUNT_SCREW_SEAT_Z) for x in MOUNT_SCREWS_X],
        DOWN, 'M4×35'),
    'smr_scr': hardware(
        's_m3x25', [(x, FRONT_TO_REAR_Y - SHOCK_SCREW_HEAD_Y, SHOCK_SCREWS_Z) for x in SHOCK_SCREWS_X],
        TO_FRONT, 'M3×25', stands_off=40),
    'smr_nut': hardware(
        'n_m3', [(x, FRONT_TO_REAR_Y - SHOCK_NUT_Y, SHOCK_SCREWS_Z) for x in SHOCK_SCREWS_X], TO_FRONT, 'lock nut',
        stands_off=22, comes_from=TO_FRONT),
    'smr_low': hardware(
        's_m3x25', _on_arms(REAR, LOWER, SHOCK_LOWER_HEAD[REAR]), TO_FRONT, 'M3×25', stands_off=40),
    'smr_lown': hardware(
        'n_m3', _on_arms(REAR, LOWER, SHOCK_LOWER_NUT[REAR]), TO_FRONT, 'lock nut', stands_off=22, ways=_up_from_arms(REAR, LOWER)),

    # ---- steering base: inserts and screws from below, then the cover plate's two screws from above
    'sb_ins4': hardware('i_m4', [(x, STEERING_BASE_SCREWS_Y, 0) for x in STEERING_BASE_M4_X], UP, 'M4 insert', first=1),
    'sb_ins3': hardware('i_m3', [(x, STEERING_BASE_SCREWS_Y, 0) for x in STEERING_BASE_M3_X], UP, 'M3 insert', first=1),
    'sb_m4': hardware(
        's_m4x16', [(x, STEERING_BASE_SCREWS_Y, BOTTOM_PLATE_SEAT_Z) for x in STEERING_BASE_M4_X], UP, 'M4×16', first=1),
    'sb_m3': hardware(
        's_m3x16', [(x, STEERING_BASE_SCREWS_Y, -7) for x in STEERING_BASE_M3_X], UP, 'M3×16', first=1),
    'sb_top': hardware('s_m3x25', [(x, POST_Y, 39.1) for x in (POST_X, -POST_X)], DOWN, 'M3×25', stands_off=50),
    'sb_nutR': hardware(
        'n_m3', [(POST_X, POST_Y, 18.55)], DOWN, 'lock nut', stands_off=30, comes_from=TO_RIGHT),
    'sb_nutL': hardware('n_m3', [(-POST_X, POST_Y, 18.55)], DOWN, 'lock nut', stands_off=30, comes_from=TO_LEFT),

    # ---- rear quick connect: the adapter's inserts and nut, the knob's screw, the socket, the spoiler and the bumper
    'tl_ains': hardware(
        'i_m4', [(-20, -176.35, 15), (20, -176.35, 15), (-40, -208, 21), (40, -208, 21)], TO_FRONT, '4 × M4 insert'),
    'tl_anut': hardware('n_m3', [(0, -166, 30.4)], UP, 'lock nut', stands_off=30, comes_from=UP),
    'tl_hnut': hardware('n_m3', [(0, -166, 17.8)], UP, 'lock nut', stands_off=16, comes_from=UP),
    'tl_hand': hardware('s_m3x20', [(0, -166, 15)], UP, 'M3×20', stands_off=44),
    'tl_wash': hardware('w_m4', [(x, -162, 15) for x in BUMPER_HOLES_X], TO_REAR, 'M4 washer', stands_off=52, comes_from=TO_REAR),
    'tl_scr': hardware('s_m4x16', [(x, -162.8, 15) for x in BUMPER_HOLES_X], TO_FRONT, 'M4×16', stands_off=66),
    'tl_spw': hardware('w_m4', [(x, -183.55, 15) for x in BUMPER_HOLES_X], TO_REAR, 'M4 washer', stands_off=30, comes_from=TO_REAR),
    'tl_sps': hardware('s_m4x16', [(x, -184.35, 15) for x in BUMPER_HOLES_X], TO_FRONT, 'M4×16', stands_off=44),
    'tl_buw': hardware('w_m4', [(x, -215.2, 21) for x in (-40, 40)], TO_REAR, 'M4 washer', stands_off=30, comes_from=TO_REAR),
    'tl_bus': hardware('s_m4x16', [(x, -216, 21) for x in (-40, 40)], TO_FRONT, 'M4×16', stands_off=44),

    # ---- rear spoiler
    'sp_wash': hardware('w_m4', [(x, -164.2, 15) for x in BUMPER_HOLES_X], TO_REAR, 'M4 washer', stands_off=30, comes_from=TO_REAR),
    'sp_scr': hardware('s_m4x16', [(x, -165, 15) for x in BUMPER_HOLES_X], TO_FRONT, 'M4×16', stands_off=44),

    # ---- steering: the bar's inserts, the right hub's nut, and the left side, which carries no labels
    'po_ins': hardware(
        'i_m3', [(x, BAR_Y, BAR_Z) for x in (POST_X, -POST_X)], DOWN, 'M3 insert', stands_off=30, first=1, early=True, into='st_post'),
    'st_hubn': hardware(
        'n_m3', _on_axis(hub_ball(RIGHT), hub_screw_axis(RIGHT), -13.7), _axis(negated(hub_screw_axis(RIGHT))),
        'lock nut in its pocket', stands_off=14, comes_from=_axis(negated(hub_screw_axis(RIGHT))), mv='hubR'),
    'st_armL': hardware(
        's_m3x25', _on_axis(post_ball(LEFT), post_screw_axis(LEFT), -4.5), _axis(post_screw_axis(LEFT)),
        stands_off=46, mv='postL'),
    'st_armnL': hardware(
        'n_m3', _on_axis(post_ball(LEFT), post_screw_axis(LEFT), 14.4), _axis(post_screw_axis(LEFT)),
        stands_off=14, comes_from=_axis(post_screw_axis(LEFT)), mv='postL'),
    'st_hubL': hardware(
        's_m3x25', _on_axis(hub_ball(LEFT), hub_screw_axis(LEFT), 4.5), _axis(negated(hub_screw_axis(LEFT))),
        stands_off=50, mv='hubL'),
    'st_hubnL': hardware(
        'n_m3', _on_axis(hub_ball(LEFT), hub_screw_axis(LEFT), -13.7), _axis(negated(hub_screw_axis(LEFT))),
        stands_off=14, comes_from=_axis(negated(hub_screw_axis(LEFT))), mv='hubL'),
}

# Drawn, but not bought again: the phone holder's four M3×16 come out of the brace,
# the plow's turned blade shows screws that an earlier step has counted, and the spoiler brings its own two to the adapter.
NOT_COUNTED = ('ph_hin1', 'ph_hin2', 'pl_ang_r', 'pl_hscr_r', 'tl_spw', 'tl_sps', 'jt_scr')
