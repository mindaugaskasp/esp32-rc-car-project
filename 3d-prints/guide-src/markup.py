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
    return ('<tr id="plate-%d"><td class="n">%d</td><td>%s</td><td>%s, %d g</td><td>%s</td></tr>'
            % (number, number, escape(name), time, grams, links))


def rows(row_list):
    return '\n'.join(row_list)


def speed_table(title, head, body, notes):
    """The top-speed table. It also travels inside the data block, so it stays on one line."""
    head_cells = ''.join('<th scope="col">%s</th>' % escape(cell) for cell in head)
    body_rows = ''.join('<tr>%s</tr>' % ''.join('<td>%s</td>' % escape(cell) for cell in row) for row in body)
    note_lines = ''.join('<p>%s</p>' % escape(note) for note in notes)
    return ('<h3>%s</h3><div class="scroll"><table class="speed"><thead><tr>%s</tr></thead><tbody>%s</tbody></table></div>%s'
            % (escape(title), head_cells, body_rows, note_lines))


# ---- the guide as plain text, for printing

def printed_note(title, text, more_html=''):
    return '<section>\n<h2>%s</h2>\n<p>%s</p>%s\n</section>' % (escape(title), one_line(text), more_html)


def printed_chapter(number, name, intro_html, plates, inserts, screws, nuts_and_more, steps):
    """steps: (title, text, warning or None). plates: '4', or '11, 12 and 13'."""
    plate_word = 'plates ' if ' and ' in plates else 'plate '
    step_items = '\n'.join(
        '<li><b>%s.</b> %s%s</li>' % (escape(title), one_line(text), ' <i>%s</i>' % escape(warning) if warning else '')
        for title, text, warning in steps)
    return ('<section>\n<h2>%d. %s</h2>\n%s<p>Print %s. Inserts: %s. Screws: %s. Nuts and more: %s</p>\n<ol>\n%s\n</ol>\n</section>'
            % (number, escape(name), intro_html, plate_word + plates, escape(inserts), escape(screws),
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


def fill(template, values):
    """Puts each value in place of its %%NAME%% marker, which the template must hold exactly once."""
    for name, value in values.items():
        marker = '%%' + name + '%%'
        if template.count(marker) != 1:
            raise SystemExit('The template must hold %s once, and holds it %d times.' % (marker, template.count(marker)))
        template = template.replace(marker, value)
    return template
