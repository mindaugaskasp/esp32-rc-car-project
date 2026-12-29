# Every screw, insert, nut and washer the guide draws, each in its chapter's own axes, and the kinds of hardware to buy.
# The chapters name their hardware by the keys of HARDWARE; the page gets the table as it stands, in this order.
from geometry import along
from geometry import negated
from geometry import rounded
from rear import FRONT_TO_REAR_Y
from rear import NEW_MOUNT_SCREWS_Y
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
from spec import HAND_SCREW
from spec import HUB_X
from spec import HUB_Y
from spec import HUB_Z
from spec import KNOB_UNDERSIDE
from spec import LEFT
from spec import LID_LUG_TOP
from spec import PHONE_FOOT_TOP
from spec import PHONE_HINGE_Y
from spec import PHONE_HINGE_Z
from spec import PLOW_HINGE
from spec import POST_OUTER_ARM_END
from spec import POST_X
from spec import RIGHT
from spec import SERVO_LINK_AT_ARM
from spec import TO_FRONT
from spec import TO_LEFT
from spec import TO_REAR
from spec import TO_RIGHT
from spec import UP
from spec import hub_ball
from spec import hub_screw_axis
from spec import post_ball
from spec import post_screw_axis

# kind: its length in mm as drawn
LENGTH_MM = {
    's_m3x8': 8,
    's_m3x12': 12,
    's_m3x16': 16,
    's_m3x18': 18,
    's_m3x20': 20,
    's_m3x25': 25,
    's_m3x25cap': 25,
    's_m4x12': 12,
    's_m4x20': 20,
    's_m4x16': 16,
    's_m4x35': 35,
    'w_m4': .8,
    'i_m3': 5.7,
    'i_m4': 8.1,
    'n_m3': 4,
    'w_m3': .8,
    'clamp': 0,
}

# kind: its color in the pictures and in the screw table
COLOR = {
    's_m3x8': '#111827',
    's_m3x12': '#1f6feb',
    's_m3x16': '#0b8f4d',
    's_m3x18': '#c026d3',
    's_m3x20': '#6d28d9',
    's_m3x25': '#b91c1c',
    's_m3x25cap': '#7f1d1d',
    's_m3x25csk': '#e0245e',
    's_m4x12': '#0e7490',
    's_m4x20': '#be185d',
    's_m4x16': '#c2410c',
    's_m4x35': '#4d7c0f',
    'w_m4': '#94a3b8',
    'i_m3': '#c8962e',
    'i_m4': '#a16207',
    'n_m3': '#64748b',
    'w_m3': '#94a3b8',
    'clamp': '#7b8794',
}

# the rows of the screw table: (kind, name, note)
TO_BUY = [
    ('i_m3', 'M3 heat insert, 5.7 mm long', 'Ruthex RX-M3x5.7'),
    ('i_m4', 'M4 heat insert, 8.1 mm long', 'Ruthex RX-M4x8.1'),
    ('s_m4x12', 'M4×12 screw', ''),
    ('s_m4x20', 'M4×20 screw', ''),
    ('s_m4x16', 'M4×16 screw', ''),
    ('s_m4x35', 'M4×35 screw', ''),
    ('s_m3x8', 'M3×8 screw', ''),
    ('s_m3x12', 'M3×12 screw', ''),
    ('s_m3x16', 'M3×16 screw', ''),
    ('s_m3x18', 'M3×18 screw', ''),
    ('s_m3x20', 'M3×20 screw', ''),
    ('s_m3x25', 'M3×25 screw', ''),
    ('n_m3', 'M3 lock nut with nylon ring', 'DIN 985'),
    ('w_m3', 'M3 large washer, 9 mm across', 'DIN 9021, or the printed ones from plate 10'),
    ('w_m4', 'M4 washer, metal, 9 mm across', ''),
]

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
# the front shock mount. The rear one is the same, turned half round
MOUNT_SCREWS_X = (-15, 15)
MOUNT_SCREWS_Y = NEW_MOUNT_SCREWS_Y
MOUNT_SCREW_SEAT_Z = 76         # its head sits deep in the mount, on 16 mm of plastic
SHOCK_SCREWS_X = (-30, 30)
SHOCK_SCREWS_Z = 80
SHOCK_SCREW_HEAD_Y = 187        # on the front of the shock's eye
SHOCK_NUT_Y = 168.85            # the nut's seat, 9.9 mm behind the mount's front face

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
    'ra_floor': hardware('s_m3x16', [(-55, y, -10) for y in RAIL_FLOOR_SCREWS_Y], UP, 'M3×16'),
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
    'mo_slot20': hardware('s_m3x20', [(x, y, -11.6) for x, y in MOTOR_MOUNT_SCREWS[:3]], UP, 'M3×20'),
    'mo_slot18': hardware('s_m3x18', [(*MOTOR_MOUNT_SCREWS[3], -11.6)], UP, 'M3×18, under the motor'),
    'mo_wash': hardware(
        'w_m3', [(x, y, z) for x, y in MOTOR_MOUNT_SCREWS for z in (-10.8, -11.6)], UP, stands_off=8),
    'mo_clamp': hardware('clamp', [(0, 0, 0)], UP, '2 cable ties', stands_off=0, at=(6, -52, 45)),

    # ---- servo-side guard
    'gu_nut': hardware(
        'n_m3',
        [(72, -44, 10.9), (72, 6, 10.9), (72, 65, 10.9), (55, -67, 10.9), (55, -17, 10.9)],
        UP, 'lock nut', stands_off=26, comes_from=UP),
    'gu_adjnut': hardware('n_m3', [(61, -58.5, 7)], TO_LEFT, 'lock nut', stands_off=26, comes_from=UP),
    'gu_adj': hardware('s_m3x25', [(68.65, -58.5, 7)], TO_LEFT, 'M3×25, adjuster'),
    'gu_edge': hardware('s_m3x25', [(72, -44, -7), (72, 6, -7), (72, 65, -7)], UP, 'M3×25'),
    'gu_floor': hardware('s_m3x25', [(55, -67, -10), (55, -17, -10)], UP, 'M3×25'),

    # ---- phone stand
    'ph_ins': hardware('i_m3', [(*HAND_SCREW, 8.6)], DOWN, 'M3 insert'),
    'ph_base': hardware(
        's_m3x25', [(x, y, 5.4) for x in BRACE_END_SCREWS_X for y in (5, 15)], DOWN, '4 × M3×25'),
    'ph_knut': hardware('n_m3', [(*HAND_SCREW, PHONE_FOOT_TOP)], UP, 'lock nut', stands_off=14, comes_from=UP),
    'ph_lock': hardware('s_m3x16', [(*HAND_SCREW, KNOB_UNDERSIDE + 6.6)], DOWN, 'M3×16', stands_off=44),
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

    # ---- front gearbox top
    'ge_front': hardware('s_m4x20', [(x, 153 + 20.3, 45) for x in (-21, 21)], TO_REAR, 'M4×20', stands_off=34),
    'ge_rear': hardware('s_m4x20', [(x, 153 - 20.3, 45) for x in (-21, 21)], TO_FRONT, 'M4×20', stands_off=34),

    # ---- steering: the screws the hubs turn on, from above and from below
    'st_king': hardware(
        's_m3x16', [(x, HUB_Y, HUB_Z + KINGPIN_FROM_AXLE) for x in (HUB_X, -HUB_X)],
        DOWN, 'M3×16', stands_off=26, first=1, mvs=['hubR', 'hubL']),
    'st_king2': hardware(
        's_m3x16', [(x, HUB_Y, HUB_Z - KINGPIN_FROM_AXLE) for x in (HUB_X, -HUB_X)],
        UP, 'M3×16', stands_off=26, first=1, mvs=['hubR', 'hubL']),

    # ---- bumper: washer and screw drop into the open cell, then go in from the front
    'bu_wash': hardware(
        'w_m4', [(x, BUMPER_WASHER_Y, BUMPER_HOLES_Z) for x in BUMPER_HOLES_X],
        TO_FRONT, 'M4 washer', stands_off=30, comes_from=UP),
    'bu_scr': hardware(
        's_m4x16', [(x, BUMPER_SCREW_Y, BUMPER_HOLES_Z) for x in BUMPER_HOLES_X],
        TO_REAR, 'M4×16', stands_off=44, comes_from=UP),

    # ---- V snow shovel: the same two holes as the bumper. Each screw carries a printed knob
    'sv_wash': hardware(
        'w_m4', [(x, BUMPER_WASHER_Y, BUMPER_HOLES_Z) for x in BUMPER_HOLES_X],
        TO_FRONT, 'M4 washer', stands_off=44, comes_from=UP),
    'sv_scr': hardware(
        's_m4x16', [(x, BUMPER_SCREW_Y, BUMPER_HOLES_Z) for x in BUMPER_HOLES_X],
        TO_REAR, 'M4×16', stands_off=44, comes_from=UP),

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

    # ---- shock mounts, on the 10 mm riser: front, then rear
    'sm_m4': hardware('s_m4x35', [(x, MOUNT_SCREWS_Y, MOUNT_SCREW_SEAT_Z) for x in MOUNT_SCREWS_X], DOWN, 'M4×35'),
    'sm_scr': hardware(
        's_m3x25', [(x, SHOCK_SCREW_HEAD_Y, SHOCK_SCREWS_Z) for x in SHOCK_SCREWS_X], TO_REAR, 'M3×25', stands_off=62),
    'sm_nut': hardware(
        'n_m3', [(x, SHOCK_NUT_Y, SHOCK_SCREWS_Z) for x in SHOCK_SCREWS_X], TO_REAR, 'lock nut', stands_off=22,
        comes_from=TO_REAR),
    'smr_m4': hardware(
        's_m4x35', [(x, FRONT_TO_REAR_Y - MOUNT_SCREWS_Y, MOUNT_SCREW_SEAT_Z) for x in MOUNT_SCREWS_X], DOWN, 'M4×35'),
    'smr_scr': hardware(
        's_m3x25', [(x, FRONT_TO_REAR_Y - SHOCK_SCREW_HEAD_Y, SHOCK_SCREWS_Z) for x in SHOCK_SCREWS_X],
        TO_FRONT, 'M3×25', stands_off=40),
    'smr_nut': hardware(
        'n_m3', [(x, FRONT_TO_REAR_Y - SHOCK_NUT_Y, SHOCK_SCREWS_Z) for x in SHOCK_SCREWS_X], TO_FRONT, 'lock nut',
        stands_off=22, comes_from=TO_FRONT),

    # ---- rear spoiler
    'sp_wash': hardware('w_m4', [(x, -164.2, 15) for x in BUMPER_HOLES_X], TO_REAR, 'M4 washer', stands_off=30),
    'sp_scr': hardware('s_m4x16', [(x, -165, 15) for x in BUMPER_HOLES_X], TO_FRONT, 'M4×16', stands_off=44),

    # ---- steering: the bar's inserts, the right hub's nut, and the left side, which carries no labels
    'po_ins': hardware(
        'i_m3', [(x, BAR_Y, BAR_Z) for x in (POST_X, -POST_X)], DOWN, 'M3 insert', stands_off=30, first=1),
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
# and the plow's turned blade shows screws that an earlier step has counted.
NOT_COUNTED = ('ph_hin1', 'ph_hin2', 'pl_ang_r', 'pl_hscr_r')
