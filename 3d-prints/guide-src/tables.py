# What both guides are made of: a guide's parts for build.py, the rows of its tables, and its steps as printed text.
import re
from collections import namedtuple

import acc
import bought
import hardware
import markup

TPU_MARK = 'TPU 95A'
SCREW_ARROW = 'turn_arrow'      # the mesh app.js draws at every screw that goes in
MATERIALS = ('PETG', TPU_MARK)

# title, thing: what the page calls itself and what it builds · pages: its written pages as HTML
# printed: its steps as text, for paper · data: what app.js reads · parts: its rows of the Parts List, by marker
Guide = namedtuple('Guide', 'title thing scenes pages printed data parts')


# ---- the table of screws, inserts, nuts and washers

def shown_plate_name(name):
    """A plate's name as the page shows it. Bambu Studio takes no colon in a name, so the file has a dash there."""
    return re.sub(r'^(Fit test \d+) - ', r'\1: ', name).replace(' - ', ', ')


def chapter_of_each_hardware(scenes):
    """The first chapter that puts each piece of hardware in."""
    chapter_of = {}
    for key, scene in scenes.items():
        for a_step in scene['steps']:
            for hardware_key in a_step['hw']:
                chapter_of.setdefault(hardware_key, key)
    return chapter_of


def places_of(kind, chapter_of, used):
    """How many pieces of this kind each chapter takes, by the chapter's key. used: every group of hardware, by its key."""
    places = {}
    for key, pieces in used.items():
        if pieces['typ'] == kind and key not in hardware.NOT_COUNTED:
            chapter = chapter_of[key]
            places[chapter] = places.get(chapter, 0) + len(pieces['pos'])
    return places


def hardware_note(note, count, needed):
    if needed == count:
        optional = ''
    elif not needed:
        optional = 'Only for optional parts'
    else:
        optional = '%d without the optional parts' % needed
    return '. '.join(filter(None, [note, optional]))


def hardware_row(kind, name, note, scenes, chapter_of, used):
    places = places_of(kind, chapter_of, used)
    count = sum(places.values())
    needed = sum(used for chapter, used in places.items() if not scenes[chapter]['opt'])
    icon = markup.hardware_icon(kind, hardware.LENGTH_MM[kind], hardware.COLOR[kind])
    return markup.hardware_row(count, icon, name, hardware_note(note, count, needed),
                               [(chapter, scenes[chapter]['name'], places[chapter]) for chapter in scenes if chapter in places])


def hardware_rows(scenes, used, to_buy):
    chapter_of = chapter_of_each_hardware(scenes)
    return markup.rows(hardware_row(kind, name, note, scenes, chapter_of, used) for kind, name, note in to_buy)


# ---- the plates

def numbers_in(text):
    return {int(number) for number in re.findall(r'\d+', text)}


def plate_rows(named_plates, scenes):
    return markup.rows(
        markup.plate_row(plate.number, shown_plate_name(plate.name), plate.time, plate.grams,
                         [(chapter, scenes[chapter]['name']) for chapter in plate.chapters])
        for plate in named_plates)


def plate_total_row(name, which, counted):
    hours, minutes = divmod(sum(acc.minutes_of(plate.time) for plate in counted), 60)
    grams = {material: sum(plate.grams for plate in counted if (TPU_MARK in plate.name) == (material == TPU_MARK))
             for material in MATERIALS}
    rolls = [(bought.spools(material_grams), material) for material, material_grams in grams.items() if material_grams]
    return markup.plate_total_row(name, which, hours, minutes, sum(grams.values()), rolls)


# ---- the steps as text

def printed_chapter(number, scene):
    nuts_and_more = ', '.join(words for words in (scene['nut'], scene['extra'])
                              if words and not (words == 'None' and scene['extra']))
    steps = [(a_step['t'], a_step['d'], a_step['warn'], a_step.get('more', '')) for a_step in scene['steps']]
    return markup.printed_chapter(number, scene['name'], scene['opt'] or scene['note'], scene['plate'], scene['ins'], scene['scr'],
                                  nuts_and_more, steps)


def printed_guide(start, scenes, finished, speed=''):
    return '\n'.join([markup.printed_note(*start)]
                     + [printed_chapter(number + 1, scene) for number, scene in enumerate(scenes.values())]
                     + [markup.printed_note(finished[0], finished[1], speed)])
