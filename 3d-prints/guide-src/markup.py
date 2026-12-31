# The pieces of HTML and SVG that build.py puts into the page's template: table rows, hardware icons, the printable guide, the data block.
# Every function takes plain values and returns text. Nothing here knows the car.
import html
import json
import math

ICON_PX_PER_MM = 6
ICON_MIDLINE_PX = 26
ICON_MARGIN_PX = 4
THREAD_MARK_EVERY_PX = 5
NUT_ACROSS_FLATS_MM = 5.5


def escape(text):
    return html.escape(text, quote=False)


def attribute(text):
    return html.escape(text, quote=True)


def one_line(text):
    return escape(text).replace('\n', ' ')


# ---- hardware icons, drawn to scale from the side (nut and washer from above)

def hardware_icon(kind, length_mm, color):
    """kind is the hardware's mesh name: s_m3x16 a screw, i_m4 an insert, n_m3 a nut, w_m3 a washer."""
    is_m4 = 'm4' in kind
    if kind[0] == 's':
        return _screw_icon(length_mm, color, is_m4)
    if kind[0] == 'i':
        return _insert_icon(length_mm, color, is_m4)
    if kind[0] == 'n':
        return _nut_icon(color)
    return _washer_icon(color)


def _screw_icon(length_mm, color, is_m4):
    scale, middle, left = ICON_PX_PER_MM, ICON_MIDLINE_PX, ICON_MARGIN_PX
    shank_length = length_mm * scale
    shank_radius = (2 if is_m4 else 1.5) * scale
    head_radius, head_length = (3.5 * scale, 4 * scale) if is_m4 else (2.75 * scale, 3 * scale)
    head = 'M4 %g h%g v%g h-%g Z' % (middle - head_radius, head_length, 2 * head_radius, head_length)
    shank = ' M%g %g h%g v%g h-%g Z' % (left + head_length, middle - shank_radius, shank_length,
                                        2 * shank_radius, shank_length)
    width = left + head_length + shank_length + 4
    thread_marks = ''.join(
        '<path d="M%g %g v%g" stroke="#fff" stroke-opacity=".35"/>'
        % (left + head_length + 6 + mark * THREAD_MARK_EVERY_PX, middle - shank_radius, 2 * shank_radius)
        for mark in range(int((shank_length - 14) / THREAD_MARK_EVERY_PX)))
    return ('<svg width="%d" height="52" viewBox="0 0 %d 52" aria-hidden="true"><path d="%s" fill="%s"/>%s</svg>'
            % (width, width, head + shank, color, thread_marks))


def _insert_icon(length_mm, color, is_m4):
    scale, middle, left = ICON_PX_PER_MM, ICON_MIDLINE_PX, ICON_MARGIN_PX
    length = length_mm * scale
    radius = (3.15 if is_m4 else 2.3) * scale
    width = length + 8
    knurled, plain = length * .62, length * .38
    return ('<svg width="%d" height="52" viewBox="0 0 %d 52" aria-hidden="true">'
            '<rect x="4" y="%g" width="%g" height="%g" fill="%s"/>'
            '<path d="M%g %g h%g M%g %g h%g" stroke="#0005" stroke-width="3" stroke-dasharray="2 2" transform="translate(0,0)"/>'
            '<rect x="%g" y="%g" width="%g" height="%g" fill="%s"/></svg>'
            % (width, width, middle - radius, knurled, 2 * radius, color,
               left, middle - radius * .5, knurled, left, middle + radius * .5, knurled,
               left + knurled, middle - radius * .86, plain, 2 * radius * .86, color))


def _nut_icon(color):
    scale, middle = ICON_PX_PER_MM, ICON_MIDLINE_PX
    corner_radius = NUT_ACROSS_FLATS_MM / 2 * scale / .866
    corners = ' '.join(
        '%g,%g' % (middle + corner_radius * math.cos(math.pi / 3 * corner),
                   middle + corner_radius * math.sin(math.pi / 3 * corner))
        for corner in range(6))
    return ('<svg width="52" height="52" viewBox="0 0 52 52" aria-hidden="true"><polygon points="%s" fill="%s"/>'
            '<circle cx="26" cy="26" r="%g" fill="#dbeafe"/><circle cx="26" cy="26" r="%g" fill="#475569"/></svg>'
            % (corners, color, 2.3 * scale, 1.5 * scale))


def _washer_icon(color):
    scale = ICON_PX_PER_MM
    return ('<svg width="58" height="58" viewBox="0 0 58 58" aria-hidden="true">'
            '<circle cx="29" cy="29" r="%g" fill="none" stroke="%s" stroke-width="%g"/></svg>'
            % (3.05 * scale, color, 2.9 * scale))


# ---- table rows

def hardware_row(count, icon, name, note, places):
    """One row of the screws-and-nuts table. places: (chapter id, chapter name, how many go there)."""
    note_line = '<br><span class="dim">%s</span>' % escape(note) if note else ''
    links = ', '.join(
        '<a href="#%s" style="color:inherit">%s</a>&nbsp;(%d)' % (chapter_id, escape(chapter_name), used)
        for chapter_id, chapter_name, used in places)
    return ('<tr><td class="n">%d</td><td>%s</td><td><b>%s</b>%s</td><td>%s</td></tr>'
            % (count, icon, escape(name), note_line, links))


def plate_row(number, name, time, grams, chapters):
    """One row of the Print files table. chapters: (chapter id, chapter name) of each chapter that uses the plate."""
    links = ', '.join('<a href="#%s">%s</a>' % chapter for chapter in chapters)
    return ('<tr id="plate-%d"><td class="n">%d</td><td>%s</td><td>%s,<br>%d g</td><td>%s</td></tr>'
            % (number, number, escape(name), time, grams, links))


def plate_total_row(name, which, hours, minutes, grams, rolls):
    """A line under the Print files table. rolls: (count, material) of each filament it takes."""
    rolls_words = ' and '.join('%d %s' % roll for roll in rolls)
    return ('<tr class="total"><td class="n"></td><td><b>%s</b><br><span class="dim">%s</span></td>'
            '<td>%d h %d min,<br>%d g</td><td>1 kg rolls: %s</td></tr>'
            % (escape(name), escape(which), hours, minutes, grams, escape(rolls_words)))


def rows(row_list):
    return '\n'.join(row_list)


def speed_table(title, head, body, notes):
    """The top-speed table. It also travels inside the data block, so it stays on one line."""
    head_cells = ''.join('<th scope="col">%s</th>' % escape(cell) for cell in head)
    body_rows = ''.join('<tr>%s</tr>' % ''.join('<td>%s</td>' % escape(cell) for cell in row) for row in body)
    note_lines = ''.join('<p>%s</p>' % escape(note) for note in notes)
    return ('<h3>%s</h3><div class="scroll"><table class="speed"><thead><tr>%s</tr></thead><tbody>%s</tbody></table></div>%s'
            % (escape(title), head_cells, body_rows, note_lines))


# ---- the weight map: the car from above, front at the top. Its viewBox is in mm of the car, with y turned over

MAP_LEFT, MAP_TOP, MAP_WIDTH, MAP_HEIGHT = -172, -262, 344, 452
FLOOR_OUTLINE = [(-28, 178), (28, 178), (28, 126), (75, 67), (75, -72), (28, -100), (28, -152), (-28, -152), (-28, -100),
                 (-75, -72), (-75, 67), (-28, 126)]
CIRCLE_MM_PER_ROOT_GRAM = 1.25     # so a circle's area goes with its weight


def _grams(value):
    return '%.0f g' % value


def _percent(share):
    return '%.0f %%' % (100 * share)


def _map_circle(number, group, balance_x, balance_y):
    x, y = group.middle[0], -group.middle[1]
    radius = CIRCLE_MM_PER_ROOT_GRAM * group.grams ** .5
    under_the_cross = abs(x - balance_x) < radius / 2 and abs(y - balance_y) < radius / 2
    return ('<circle cx="%.0f" cy="%.0f" r="%.1f"/><text x="%.0f" y="%.0f" dy=".35em">%d</text>'
            % (x, y, radius, x + (radius / 2 if under_the_cross else 0), y + (radius / 2 if under_the_cross else 0), number))


def _map_wheel(middle, load):
    x, y = middle[0], -middle[1]
    return ('<rect x="%.1f" y="%.1f" width="67" height="130" rx="14"/><text x="%.1f" y="%.1f" dy=".35em">%s</text>'
            % (x - 33.5, y - 65, x, y, _grams(load)))


def weight_map(title, lines, groups, rest, balance, wheels):
    """It also travels inside the data block, so it stays on one line. wheels: (middle, grams it carries)."""
    outline = ' '.join('%d,%d' % (x, -y) for x, y in FLOOR_OUTLINE)
    balance_x, balance_y = balance.middle[0], -balance.middle[1]
    picture = (
        '<svg class="weight-map" viewBox="%d %d %d %d" role="img" aria-label="%s">'
        '<polygon points="%s"/><g class="map-wheels">%s</g><g class="map-parts">%s</g>'
        '<path class="map-balance" d="M%.0f %.0fh22m-11-11v22"/></svg>'
        % (MAP_LEFT, MAP_TOP, MAP_WIDTH, MAP_HEIGHT, escape('The car from above, front at the top. ' + lines[0]), outline,
           ''.join(_map_wheel(middle, load) for middle, load in wheels),
           ''.join(_map_circle(number, group, balance_x, balance_y) for number, group in enumerate(groups, 1)),
           balance_x - 11, balance_y))
    rows = ''.join('<li>%s <b>%s</b></li>' % (escape(group.name), _grams(group.grams)) for group in groups)
    return ('<h3>%s</h3>%s<ol class="map-key">%s</ol><p>%s: %s. The four wheels: %s.</p>%s'
            % (escape(title), picture, rows, escape(rest.name), _grams(rest.grams),
               _grams(balance.grams - rest.grams - sum(group.grams for group in groups)),
               ''.join('<p>%s</p>' % escape(line) for line in lines)))


def crash_list(title, rows, notes):
    """rows: (crash, what gives first, what comes next). It travels inside the data block, so it stays on one line."""
    items = ''.join('<dt>%s</dt>%s' % (escape(name), ''.join(
        '<dd>%s%s</dd>' % ('<b>First:</b> ' if part in first else '', escape(part)) for part in first + later))
                    for name, first, later in rows)
    return '<h3>%s</h3><dl class="crash-list">%s</dl>%s' % (escape(title), items, ''.join('<p>%s</p>' % escape(note) for note in notes))


# ---- the Wiring page

def _wire_row(wire):
    does = '<small>%s</small>' % escape(wire['does']) if wire.get('does') else ''
    at = '<b>%s</b>' % escape(wire['at']) if wire['at'] else ''
    return ('<li class="wire-row wire-%s"><b>%s</b><i aria-hidden="true"></i><span>%s%s%s</span></li>'
            % (wire['kind'], escape(wire['from']), escape(wire['to']), ' ' + at if at else '', does))


def _wired_part(part):
    note = '<p>%s</p>' % escape(part['note']) if part.get('note') else ''
    warning = '<p class="wire-warning">%s</p>' % escape(part['warn']) if part.get('warn') else ''
    return ('<section data-wired="%s" hidden><h3>%s</h3><p>%s</p><ul>%s</ul>%s%s</section>'
            % (part['id'], escape(part['name']), escape(part['what']), ''.join(map(_wire_row, part['wires'])), note, warning))


def wiring(key, name, intro, parts, diagram, is_shown):
    """One guide's half of the page: the list of its parts, the wires of each, and the diagram."""
    buttons = ''.join('<button type="button" data-wire="%s">%s%s</button>'
                      % (part['id'], escape(part['name']), ' <small>optional</small>' if part.get('optional') else '')
                      for part in parts)
    return ('<div class="wiring" id="wiring-%s"%s>\n'
            '<div class="wiring-parts" role="group" aria-label="Parts of the %s"><button type="button" data-wire="" aria-pressed="true">All wires</button>%s</div>\n'
            '<div class="wiring-card"><section data-wired=""><h3>All wires</h3><p>%s</p><p>Press a part in the list or in the diagram to see its wires.</p></section>%s\n'
            '<p class="buttons"><button type="button" class="button wiring-next">Next part</button></p></div>\n'
            '<div class="wiring-diagram">\n%s\n</div>\n</div>'
            % (key, '' if is_shown else ' hidden', escape(name.lower()), buttons, escape(intro), ''.join(map(_wired_part, parts)), diagram.strip()))


# ---- the guide as plain text, for printing

def printed_note(title, text, more_html=''):
    return '<section>\n<h2>%s</h2>\n<p>%s</p>%s\n</section>' % (escape(title), one_line(text), more_html)


def expected_result(good, bad):
    """What a test should show, then each (wrong result, what to do)."""
    rows = [('good', '✓ ' + good[0], good[1])] + [('bad', '✗ ' + wrong, remedy) for wrong, remedy in bad]
    return '<dl class="expected">%s</dl>' % ''.join(
        '<div class="%s"><dt>%s</dt><dd>%s</dd></div>' % (kind, escape(result), escape(words)) for kind, result, words in rows)


def printed_chapter(number, name, intro_html, plates, inserts, screws, nuts_and_more, steps):
    """steps: (title, text, warning or None, more HTML). plates: '4', or '11, 12 and 13', or '' where nothing is printed."""
    to_print = 'Print %s%s. ' % ('plates ' if ' and ' in plates else 'plate ', plates) if plates else ''
    step_items = '\n'.join(
        '<li><b>%s.</b> %s%s%s</li>'
        % (escape(title), one_line(text), ' <i>%s</i>' % escape(warning) if warning else '', more_html)
        for title, text, warning, more_html in steps)
    return ('<section>\n<h2>%d. %s</h2>\n%s<p>%sInserts: %s. Screws: %s. Nuts and more: %s</p>\n<ol>\n%s\n</ol>\n</section>'
            % (number, escape(name), intro_html, to_print, escape(inserts), escape(screws),
               escape(nuts_and_more), step_items))


# ---- the data block and the template

def data_json(data):
    """The page's data as JSON: one entry on each line, and each mesh on a line of its own, so the block can be skimmed and compared."""
    def compact(value):
        return json.dumps(value, separators=(',', ':'))

    lines = []
    for key, value in data.items():
        if key == 'mesh':
            meshes = ',\n'.join('%s:%s' % (compact(name), compact(mesh)) for name, mesh in value.items())
            lines.append('"mesh":{\n%s\n}' % meshes)
        else:
            lines.append('%s:%s' % (compact(key), compact(value)))
    # "</" would end the script element that holds the block
    return ('{\n%s\n}' % ',\n'.join(lines)).replace('</', '<\\/')


def guide_link(address, name, is_open):
    """A guide in the switch between car and remote."""
    return '<a href="%s"%s>%s</a>' % (attribute(address), ' class="current" aria-current="true"' if is_open else '', escape(name))


def guide_card(address, picture, name, what):
    """One of the two guides on the page that asks which to open."""
    return ('      <a class="guide-card" href="%s"><img src="%s" alt="" width="880" height="660"><b>%s</b><span>%s</span></a>'
            % (attribute(address), picture, escape(name), escape(what)))


def fill(template, values):
    """Puts each value in place of its %%NAME%% marker, which the template must hold exactly once."""
    for name, value in values.items():
        marker = '%%' + name + '%%'
        if template.count(marker) != 1:
            raise SystemExit('The template must hold %s once, and holds it %d times.' % (marker, template.count(marker)))
        template = template.replace(marker, value)
    return template
