# The Bought parts table. Names, counts and prices are read from ../../parts.txt; each row's links and notes are here.
# car_guide.py calls bought() with the grams of filament the plates print.
import html
import math
import os
import re

PARTS_TXT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'parts.txt')

# what the page shows of parts.txt: whole groups, single rows of other groups,
# and whether the lines outside any group ("Miscellaneous and shipping") are shown
SHOWN_GROUPS = ('CAR',)
SHOWN_ROWS = ('Voltage sensor modules 30k/7.5k, pack of 5 (1 used)',)
SHOWN_EXTRAS = False

# what the remote's guide shows of it
REMOTE_GROUP = 'REMOTE'
REMOTE_SHARED_ROWS = ('Resistor assortment kit',)

# Everything below is keyed by a part's name exactly as parts.txt writes it, without a closing "(N needed)".
# Names and prices are never copied here.
GEAR_ROW = 'Spur gear (64T used)'       # this row's name in parts.txt, in one place because it may change
BOARD = 'ESP32-S3-DevKitC-1 board (WROOM-1U) with antenna'
POWER = '3650 3900KV brushless motor + 60A ESC set'
SERVO = 'Steering servo, 25 kg'
BATTERY = '2S-3S LiPo battery'
DIFFERENTIALS = 'Differentials, front and rear (2)'
PINIONS = 'Pinion gear set'
DRIVE_SHAFTS = 'Wheel drive shafts (dog bones 89.5 mm) with stub axles, set of 4'
WHEELS = 'Wheels and rims 130 mm, set of 4'
COUPLERS = 'Shaft couplers 5 mm to 5 mm, pack (2 used)'
BALL_HEADS = 'Ball heads (rod ends) M3, aluminum, pack of 10 (4 used)'
M3_ROD = 'M3 threaded steel rod, 2 pieces of 42 mm'
M3_NUTS = 'M3 plain nuts (4 used)'
ROD = 'Carbon rod 5 mm (center shaft), pack of 5 (1 used)'
M4_LOCK_NUTS = 'M4 lock nuts (4 used)'
HEX_ADAPTERS = 'Wheel hex adapters 12 mm, set of 4'
POST_BEARINGS = 'Ball bearings MR2010ZZ, 10 x 20 x 6 mm, set'
SHOCKS = 'Shock absorbers, front and rear, set of 4'
SMALL_BEARING = 'Ball bearings MR105-2RS, 5 x 10 x 4 mm, pack of 10'
BIG_BEARING = 'Ball bearings 6700-2RS, 10 x 15 x 4 mm, pack of 10'
LED_KIT = '5 mm LED light kit, 4 white and 4 red'
PETG_SPOOL = 'PETG filament, SUNLU 1.75 mm, 1 kg spool'
TPU_SPOOL = 'TPU 95A filament, SUNLU 1.75 mm, 1 kg spool'

# Filament rows: parts.txt prices the spools it says are needed, "(N needed)", or one. The page counts the spools
# from the grams of the plates that print in each material, and warns when parts.txt says another number.
SPOOLS = {PETG_SPOOL: 'PETG', TPU_SPOOL: 'TPU 95A'}
SPOOL_GRAMS = 1000
SPOOL_SPARE = .1        # a total within this share of a full spool takes one more


def amazon(product):
    return [('Amazon', 'https://www.amazon.de/dp/' + product)]


def aliexpress(item):
    return [('AliExpress', 'https://www.aliexpress.com/item/%s.html' % item)]


LINKS = {
    BOARD: amazon('B0GZGYJWK5'),
    POWER: amazon('B08GY2L7LL'),
    SERVO: amazon('B0G7GKDVB7'),
    DIFFERENTIALS: aliexpress('32747412687'),
    PINIONS: aliexpress('1005013582258249'),
    GEAR_ROW: aliexpress('32852070235'),
    DRIVE_SHAFTS: aliexpress('1005006387187568'),
    WHEELS: aliexpress('1005005124836140'),
    HEX_ADAPTERS: amazon('B097C5C4CQ'),
    COUPLERS: aliexpress('4000196552485'),
    ROD: aliexpress('1005004399707115'),
    SHOCKS: amazon('B08GLZMC23'),
    SMALL_BEARING: amazon('B0DNJTWMMX'),
    BIG_BEARING: amazon('B0DNKJ53FB'),
    POST_BEARINGS: amazon('B08HXRWQ6H'),
    PETG_SPOOL: amazon('B07TJDTJZD'),
    TPU_SPOOL: amazon('B0BXP11SYL'),
}

METAL_LINKS_ONLY = 'Only for the optional metal wheel links.'
NOTES = {
    GEAR_ROW: 'Choose the size to suit your gearing.',
    POWER: 'Any motor and ESC that fit the mounts will do.',
    COUPLERS: 'They join the center shaft to the front differential and to the big gear’s shaft.',
    SMALL_BEARING: 'One goes into each hub, two into each gearbox.',
    BIG_BEARING: 'One goes into each hub, two into each gearbox.',
    POST_BEARINGS: 'One goes into each steering post.',
    BALL_HEADS: METAL_LINKS_ONLY,
    M3_ROD: METAL_LINKS_ONLY,
    M3_NUTS: METAL_LINKS_ONLY,
    LED_KIT: 'Only for the lamps of the optional off-road and rear bumpers.',
    'Analog joystick modules, pack of 5 (2 used)': 'HW-504 modules, also sold as KY-023.',
    '1S Li-ion charger and step-up module': 'Drawn as Adafruit 6106: bq25185 charger with a 5 V output, 29.2 × 19.1 mm.',
    'Hook-up wire': 'About 20 cm for each signal, with JST XH plugs for the sticks and the ESP32. 0.25 to 0.5 mm² for the power.',
    '1S LiPo battery PKCELL LP785060, 2500 mAh': 'At most 62.5 × 50.5 × 8.1 mm, with a protection circuit and a 2-pin JST PH plug.',
    '2.4 GHz antenna with SMA jack and lead': 'Only for a board with an antenna socket.',
    SHOWN_ROWS[0]: 'Optional. It shows the car battery’s charge on the remote.',
    'Resistor assortment kit': 'Two of 100 kΩ for the battery reading, one of 330 Ω for the green light.',
}

# rows whose counts stand in another table of the same page: (that table's id, the words of the link)
IN_SCREW_TABLE = ('screws', 'See the screw table')
IN_ALSO_NEEDED = ('also', 'See Also needed')
SEE = {
    'M3 cap-head screw assortment': IN_SCREW_TABLE,
    'M4 cap-head screw assortment': IN_SCREW_TABLE,
    'Heat inserts Ruthex RX-M3x5.7 and RX-M4x8.1': IN_SCREW_TABLE,
    'M4 cap-head screws, 25 to 35 mm': IN_SCREW_TABLE,
    'M3 lock nuts': IN_SCREW_TABLE,
    M4_LOCK_NUTS: IN_SCREW_TABLE,
    'M3 and M4 washers': IN_SCREW_TABLE,
    'Hook-and-loop straps': IN_ALSO_NEEDED,
    'Cable ties': IN_ALSO_NEEDED,
    'Foam tape, 1 mm': IN_ALSO_NEEDED,
}

# which row a drawn bought part belongs to, by the name of its mesh in the 3D guide. Printed parts have no entry
DRAWN = {
    'board': BOARD,
    'jack': BOARD,
    'antenna': BOARD,
    'antenna_nut': BOARD,
    'esc': POWER,
    'motor': POWER,
    'battery': BATTERY,
    'sx_servo': SERVO,
    'sx_servo_arm': SERVO,
    'spur': GEAR_ROW,
    'pinion': PINIONS,
    'lock_screw': PINIONS,
    'dr_diff': DIFFERENTIALS,
    'dr_gear': DIFFERENTIALS,
    'dr_input': DIFFERENTIALS,
    'dr_bone': DRIVE_SHAFTS,
    'sx_axle': DRIVE_SHAFTS,
    'dr_tire': WHEELS,
    'dr_rim': WHEELS,
    'sx_wheel': WHEELS,
    'wheel_nut': WHEELS,
    'dr_hex': HEX_ADAPTERS,
    'axle_pin': HEX_ADAPTERS,
    'dr_shaft': ROD,
    'coupler': COUPLERS,
    'sh_rod': SHOCKS,
    'sh_body': SHOCKS,
    'sh_spring': SHOCKS,
    'sx_big': BIG_BEARING,
    'sx_small': SMALL_BEARING,
    'post_bearing': POST_BEARINGS,
    'ml_head': BALL_HEADS,
    'ml_ball': BALL_HEADS,
    'ml_rod': M3_ROD,
    'ml_nut': M3_NUTS,
    **{mesh: LED_KIT for mesh in ('led_lens', 'led_collar', 'led_joint', 'wires_bumper_red', 'wires_bumper_black',
                                  'wires_bumper_sleeves', 'wires_car_red', 'wires_car_black',
                                  'rear_wires_bumper_red', 'rear_wires_bumper_black', 'rear_wires_bumper_sleeves',
                                  'rear_wires_car_red', 'rear_wires_car_black')},
}

PRICED = re.compile(r'^(.*\S)\s+(\d+\.\d\d|-)(\s*\*)?\s*$')
COUNTED = re.compile(r'\s*\((\d+)\)$')
NEEDED = re.compile(r'\s*\((\d+) needed\)$')
SAME_SUM = .005         # two sums of prices this close are the same


def row_id(name):
    return 'part-' + re.sub(r'[^a-z0-9]+', '-', name.lower()).strip('-')


# ---- reading parts.txt

def read_parts(path=PARTS_TXT):
    """Returns (currency, rows, lines not understood).

    A row is a part, a line outside any group, a subtotal or the total.
    """
    lines = open(path).read().splitlines()
    currency = re.search(r'\(([A-Z]{3})\b', lines[0]).group(1)
    rows = []
    unparsed = []
    group = None
    for line in lines[1:]:
        if not line.strip():
            continue
        priced = PRICED.match(line)
        if not priced:
            if _is_group_heading(line):
                group = line.strip()
            else:
                unparsed.append(line)
            continue
        name = priced.group(1)
        price = None if priced.group(2) == '-' else priced.group(2)
        is_estimate = bool(priced.group(3))
        if name == 'Subtotal':
            rows.append(dict(kind='sum', price=price, group=group))
            group = None
        elif name.upper() == 'TOTAL':
            rows.append(dict(kind='total', price=price))
        elif group is None:
            rows.append(dict(kind='extra', name=name, price=price, star=is_estimate))
        else:
            rows.append(_part_row(name, price, is_estimate, group))
    return currency, rows, unparsed


def currency():
    return read_parts()[0]


def _is_group_heading(line):
    return line.strip().isupper() and line == line.strip()


def _part_row(written_name, price, is_estimate, group):
    needed = NEEDED.search(written_name)
    key = NEEDED.sub('', written_name)
    counted = COUNTED.search(key)
    if counted:
        count = int(counted.group(1))
    else:
        count = 1 if price else None
    return dict(
        kind='part',
        key=key,
        id=row_id(key),
        name=COUNTED.sub('', key),
        count=count,
        needed=int(needed.group(1)) if needed else 1,
        price=price,
        star=is_estimate,
        links=LINKS.get(key, []),
        group=group,
        note=NOTES.get(key),
        see=SEE.get(key),
    )


def check_sums(rows):
    """What is wrong with the subtotals and the total of parts.txt, as a list of sentences."""
    wrong = []
    group_sum = 0
    subtotals = 0
    extras = 0
    for row in rows:
        if row['kind'] == 'part':
            group_sum += _price(row)
        if row['kind'] == 'extra':
            extras += _price(row)
        if row['kind'] == 'sum':
            if abs(group_sum - float(row['price'])) > SAME_SUM:
                wrong.append('%s subtotal %s, rows add up to %.2f' % (row['group'], row['price'], group_sum))
            subtotals += float(row['price'])
            group_sum = 0
        if row['kind'] == 'total' and abs(subtotals + extras - float(row['price'])) > SAME_SUM:
            wrong.append('total %s, subtotals and extras add up to %.2f' % (row['price'], subtotals + extras))
    return wrong


def _price(row):
    return float(row['price'] or 0)


# ---- filament: the spools are counted from the plates

def spools(grams):
    count = max(1, math.ceil(grams / SPOOL_GRAMS))
    if grams > count * SPOOL_GRAMS * (1 - SPOOL_SPARE):
        return count + 1
    return count


def _count_spools(parts, filament):
    """Sets each filament row's count, name and price from the grams printed. Returns what parts.txt has wrong."""
    wrong = []
    for row in parts:
        if row['key'] not in SPOOLS:
            continue
        grams = filament[SPOOLS[row['key']]]
        count = spools(grams)
        if count != row['needed']:
            wrong.append('%s: the plates need %d, the row prices %d' % (row['key'], count, row['needed']))
        row.update(
            count=count,
            name='%s (about %d g used)' % (row['name'], grams),
            price='%.2f' % (float(row['price']) / row['needed'] * count),
        )
    return wrong


# ---- the table

def _check_names(parts):
    names = [row['key'] for row in parts]
    kept_here = list(LINKS) + list(NOTES) + list(SEE) + list(SHOWN_ROWS) + list(DRAWN.values()) + list(SPOOLS)
    missing = [name for name in kept_here if name not in names]
    assert not missing, ('parts.txt has no row named', missing)
    assert len({row['id'] for row in parts}) == len(parts)


def _shown_rows(rows, parts):
    shown = [row for row in parts if row['group'] in SHOWN_GROUPS or row['key'] in SHOWN_ROWS]
    if SHOWN_EXTRAS:
        shown += [row for row in rows if row['kind'] == 'extra']
    return shown


def _money(row):
    if row['price'] is None:
        return ''
    return row['price'] + (' *' if row['star'] else '')


def _row_html(row):
    if row['kind'] == 'extra':
        return '<tr><td>%s</td><td></td><td class="p">%s</td><td></td></tr>' % (html.escape(row['name']), _money(row))
    small_lines = [html.escape(row['note'])] if row['note'] else []
    if row['see']:
        small_lines.append('<a href="#%s">%s</a>' % row['see'])
    small = ''.join('<small>%s</small>' % line for line in small_lines)
    links = ', '.join(
        '<a href="%s" target="_blank" rel="noopener">%s</a>' % (html.escape(url), html.escape(shop))
        for shop, url in row['links'])
    return ('<tr id="%s"><td>%s%s</td><td>%s</td><td class="p">%s</td><td>%s</td></tr>'
            % (row['id'], html.escape(row['name']), small, row['count'] or '', _money(row), links))


def _total_html(shown):
    return ('<tr class="total"><td>Total</td><td></td><td class="p">%.2f</td><td></td></tr>'
            % sum(_price(row) for row in shown))


def _print_summary(listed):
    with_link = sum(1 for row in listed if row['links'])
    without_price = sum(1 for row in listed if row['price'] is None)
    print('parts list: %d rows shown, %d with a link, %d without, %d without a price'
          % (len(listed), with_link, len(listed) - with_link, without_price))


def _bubble_rows(listed):
    """The rows as the 3D guide's bubble shows them."""
    return [dict(id=row['id'], name=row['name'], links=[list(link) for link in row['links']]) for row in listed]


def remote_rows():
    """The remote's bought parts: the table's rows as HTML, and the rows as data for the bubble."""
    _, rows, _ = read_parts()
    listed = [row for row in rows
              if row['kind'] == 'part' and (row['group'] == REMOTE_GROUP or row['key'] in REMOTE_SHARED_ROWS)]
    return '\n'.join([_row_html(row) for row in listed] + [_total_html(listed)]), _bubble_rows(listed)


def bought(filament):
    """filament: grams printed in each material.

    Returns the table's rows as HTML, the shown rows as data for the 3D guide's bubble,
    and the row each drawn mesh belongs to.
    """
    _, rows, unparsed = read_parts()
    parts = [row for row in rows if row['kind'] == 'part']
    wrong = check_sums(rows)        # the sums of parts.txt as written, before the spools are counted
    wrong += _count_spools(parts, filament)
    _check_names(parts)
    shown = _shown_rows(rows, parts)
    table = [_row_html(row) for row in shown] + [_total_html(shown)]
    warnings = ['parts.txt line not understood: ' + line for line in unparsed]
    warnings += ['parts.txt: ' + line for line in wrong]
    for warning in warnings:
        print('WARNING', warning)
    listed = [row for row in shown if row['kind'] == 'part']
    id_of_row = {row['key']: row['id'] for row in listed}
    hidden = [mesh for mesh, row_name in DRAWN.items() if row_name not in id_of_row]
    assert not hidden, ('drawn parts whose row the page does not show', hidden)
    _print_summary(listed)
    data = _bubble_rows(listed)
    drawn = {mesh: id_of_row[row_name] for mesh, row_name in DRAWN.items()}
    return '\n'.join(table), data, drawn
