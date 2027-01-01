# The guide of the handheld remote, read from remote/, and its rows of the Parts List.
#   remote/texts.json     every word of the steps, by chapter
#   remote/drawings.json  what each step shows and where it stands, exported from the remote's CAD model
#   remote/meshes.json    the shapes, packed as mesh.py packs them
#   remote/paint.json     the parts that can be painted, the ready-made designs and the palette
#   remote/pages.html     the Print files page
import json
import os
from collections import namedtuple

import bought
import hardware
import markup
import mesh
import numpy as np
import resistors
import screw_cylinders
import soldering
import surroundings
import tables
import usb_cable
from threemf import ThreeMF

HERE = os.path.dirname(os.path.abspath(__file__))
FOLDER = os.path.join(HERE, 'remote')
PRINT_FILE = os.path.join(HERE, '..', 'esp32-rc-remote.3mf')

Plate = namedtuple('Plate', 'number name time grams chapters')

# (plate number, print time, grams, chapters), time and grams from the slice
PLATE_FACTS = [
    ( 1, '1 h 6 min',     20, ['fit']),
    ( 2, '1 h 6 min',     18, ['fit', 'inserts']),
    ( 3, '2 h 24 min',    39, ['fit']),
    ( 4, '6 h 41 min',   144, ['inserts']),
    ( 5, '2 h 47 min',    43, ['sticks']),
    ( 6, '1 h 40 min',    45, ['antenna', 'boards', 'battery', 'qr']),
    ( 7, '2 h 1 min',     50, ['grips']),
    ( 8, '1 h 28 min',    21, ['screen', 'antenna']),
    ( 9, '24 min',         4, ['grips', 'caps']),
    (10, '16 min',         2, ['pixels']),
    (11, '11 min',         1, ['pixels']),
    (12, '9 min',          1, ['pixels']),
    (13, '9 min',          1, ['pixels']),
    (14, '26 min',         7, ['qr']),
]

FRONT_MESH = 'front_0'
LONG_SCREWS = ('s_m3x25', 's_m4x25')        # in the two screw cylinders
M2_SCREW = ('s_m2x6', 'M2×6 screw for plastic', 'Self-tapping, small round head. A plain M2×6 also cuts its way in')


def read(name):
    with open(os.path.join(FOLDER, name)) as file:
        return json.load(file)


def shows_front(scene, step_number):
    return any(part['m'] == FRONT_MESH and not part['g'] and not part['r'] and (part['steps'] is None or step_number in part['steps'])
               for part in scene['parts'])


def show_earlier_hardware(scenes):
    """Every step that shows the front, not faint and not turned over, also shows the inserts and screws fitted before it.
    out: the ones that this step takes out and shows itself."""
    fitted = []
    for scene in scenes.values():
        for number, a_step in enumerate(scene['steps']):
            if shows_front(scene, number):
                a_step['old'] = [key for key in fitted if key not in a_step.get('out', [])]
                fitted += a_step['hw']


def with_expected_result(step_words):
    """A step that is a test holds 'expect': good, as [result, words], and bad, a list of [wrong result, what to do]."""
    if 'expect' not in step_words:
        return step_words
    words = dict(step_words)
    expected = words.pop('expect')
    words['more'] = markup.expected_result(expected['good'], expected['bad']) + (words.get('more') or '')
    return words


def scenes_of(texts, drawings):
    """Every chapter by its key: the drawings of drawings.json with the words of texts.json."""
    scenes = {}
    for key, words in texts['chapters'].items():
        drawn = drawings['scene ' + key]
        assert len(words['steps']) == len(drawn['steps']), (key, len(words['steps']), len(drawn['steps']))
        steps = [{**drawn_step, **with_expected_result(step_words)} for drawn_step, step_words in zip(drawn['steps'], words['steps'])]
        scenes[key] = {**words, 'at': drawn['at'], 'hide': drawn['hide'], 'parts': drawn['parts'], 'steps': steps}
    show_earlier_hardware(scenes)
    return scenes


def named_plates(print_file, scenes):
    """Every plate with its name in the print file. Each chapter must name exactly the plates it uses."""
    assert [row[0] for row in PLATE_FACTS] == sorted(plate.number for plate in print_file.plates), 'PLATE_FACTS'
    plates = [Plate(number, print_file.plate(number).name, time, grams, chapters)
              for number, time, grams, chapters in PLATE_FACTS]
    for key, scene in scenes.items():
        its_plates = {plate.number for plate in plates if key in plate.chapters}
        assert tables.numbers_in(scene['plate']) == its_plates, (key, scene['plate'], its_plates)
    return plates


def grams_of(plates, is_tpu):
    return str(sum(plate.grams for plate in plates if (tables.TPU_MARK in plate.name) == is_tpu))


def all_meshes():
    """The remote's own shapes, those it shares with the car, and what is drawn for its pictures."""
    of_the_car = mesh.meshes()
    shared = {name: of_the_car[name] for name in (tables.SCREW_ARROW, *LONG_SCREWS, *soldering.INSERTS)}
    drawn = {name: mesh.packed(np.array(draw(), float))
             for name, draw in {**soldering.IRON, **resistors.RESISTORS, **screw_cylinders.MESHES, 'usb_cable_0': usb_cable.usb_cable}.items()}
    return {**read('meshes.json'), **shared, **drawn}


def read_guide():
    """The remote's guide, ready for build.py."""
    texts, drawings = read('texts.json'), read('drawings.json')
    scenes = scenes_of(texts, drawings)
    surroundings.add_surroundings(scenes, drawings['car'])
    plates = named_plates(ThreeMF(PRINT_FILE), scenes)
    bought_table, bought_rows = bought.remote_rows()
    rows_missing = set(drawings['drawn'].values()) - {row['id'] for row in bought_rows}
    assert not rows_missing, ('drawings.json: no such row in the Parts List', rows_missing)
    kinds_used = {pieces['typ'] for pieces in drawings['hw'].values()}
    to_buy = [row for row in [M2_SCREW] + hardware.TO_BUY if row[0] in kinds_used]
    return tables.Guide(
        title='RC remote assembly',
        thing='remote',
        scenes=scenes,
        pages=markup.fill(open(os.path.join(FOLDER, 'pages.html')).read(), dict(
            PLATE_COUNT=str(len(plates)),
            PLATES=tables.plate_rows(plates, scenes),
            PLATE_TOTALS=tables.plate_total_row('All %d plates' % len(plates), 'Every plate once', plates))),
        printed=tables.printed_guide(texts['start'], scenes, texts['finished']),
        data=dict(
            page=dict(finished=texts['finished_name'], tips=texts['tips'], framing=drawings['framing']),
            start=texts['start'], finished=texts['finished'], speed='',
            bought=bought_rows, drawn=drawings['drawn'], mesh=all_meshes(), acc=[],
            scenes=scenes, order=list(scenes), car=drawings['car'], onCar=[], hw=drawings['hw'],
            drive=[], move={}, sus=None, paint=read('paint.json'), ch=[0, 0, 0],
            col=hardware.COLOR, len=hardware.LENGTH_MM, names=hardware.NAME, crash=[]),
        parts=dict(
            REMOTE_BOUGHT=bought_table,
            REMOTE_SCREWS=tables.hardware_rows(scenes, drawings['hw'], to_buy),
            REMOTE_PETG=grams_of(plates, is_tpu=False),
            REMOTE_TPU=grams_of(plates, is_tpu=True)))
