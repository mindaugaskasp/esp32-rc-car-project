# Builds ../remote-assembly-guide.html, the guide of the handheld remote, from remote/ and ../../parts.txt.
# python3 remote_guide.py   It shares the template, the viewer and the HTML helpers with the car's guide (build.py).
#   remote/texts.json     every word of the steps, by chapter
#   remote/drawings.json  what each step shows and where it stands, exported from the remote's CAD model
#   remote/meshes.json    the shapes, packed as mesh.py packs them
#   remote/paint.json     the parts that can be painted, the ready-made designs and the palette
#   remote/pages.html     the Print files and Parts List pages
import json
import os
from collections import namedtuple

import bought
import build
import hardware
import markup
from threemf import ThreeMF

HERE = os.path.dirname(os.path.abspath(__file__))
FOLDER = os.path.join(HERE, 'remote')
PRINT_FILE = os.path.join(HERE, '..', 'esp32-rc-remote.3mf')
PAGE = os.path.join(HERE, '..', 'remote-assembly-guide.html')
SITE_FRONT_PAGE = './'      # the car's guide, as the Pages workflow places it

Plate = namedtuple('Plate', 'number name time grams chapters')

# (plate number, print time, grams, chapters), time and grams from the slice
PLATE_FACTS = [
    ( 1, '51 min',        15, ['fit']),
    ( 2, '5 h 9 min',    114, ['inserts']),
    ( 3, '2 h 6 min',     53, ['sticks', 'antenna', 'boards', 'battery']),
    ( 4, '2 h 3 min',     49, ['sticks', 'antenna', 'grips']),
    ( 5, '24 min',         6, ['screen', 'antenna']),
    ( 6, '23 min',         4, ['grips', 'caps']),
    ( 7, '16 min',         2, ['pixels']),
    ( 8, '11 min',         1, ['pixels']),
    ( 9, '10 min',         1, ['pixels']),
    (10, '10 min',         1, ['pixels']),
]

M2_SCREW = ('s_m2x6', 'M2×6 screw for plastic', 'Self-tapping, small round head. A plain M2×6 also cuts its way in')


def read(name):
    with open(os.path.join(FOLDER, name)) as file:
        return json.load(file)


def scenes_of(texts, drawings):
    """Every chapter by its key: the drawings of drawings.json with the words of texts.json."""
    scenes = {}
    for key, words in texts['chapters'].items():
        drawn = drawings['scene ' + key]
        assert len(words['steps']) == len(drawn['steps']), (key, len(words['steps']), len(drawn['steps']))
        steps = [{**drawn_step, **step_words} for drawn_step, step_words in zip(drawn['steps'], words['steps'])]
        scenes[key] = {**words, 'at': drawn['at'], 'hide': drawn['hide'], 'parts': drawn['parts'], 'steps': steps}
    return scenes


def named_plates(print_file, scenes):
    """Every plate with its name in the print file. Each chapter must name exactly the plates it uses."""
    assert [row[0] for row in PLATE_FACTS] == sorted(plate.number for plate in print_file.plates), 'PLATE_FACTS'
    plates = [Plate(number, print_file.plate(number).name, time, grams, chapters)
              for number, time, grams, chapters in PLATE_FACTS]
    for key, scene in scenes.items():
        its_plates = {plate.number for plate in plates if key in plate.chapters}
        assert build.numbers_in(scene['plate']) == its_plates, (key, scene['plate'], its_plates)
    return plates


def build_page():
    texts, drawings = read('texts.json'), read('drawings.json')
    scenes = scenes_of(texts, drawings)
    plates = named_plates(ThreeMF(PRINT_FILE), scenes)
    bought_table, currency, bought_rows = bought.remote_rows()
    data = dict(
        page=dict(finished=texts['finished_name'], tips=texts['tips'], framing=drawings['framing']),
        start=texts['start'], finished=texts['finished'], speed='',
        bought=bought_rows, drawn=drawings['drawn'], mesh=read('meshes.json'), acc=[],
        scenes=scenes, order=list(scenes), car=drawings['car'], hw=drawings['hw'],
        drive=[], move={}, sus=None, paint=read('paint.json'), ch=[0, 0, 0], col=hardware.COLOR, len=hardware.LENGTH_MM, crash=[])
    kinds_used = {pieces['typ'] for pieces in drawings['hw'].values()}
    pages = markup.fill(open(os.path.join(FOLDER, 'pages.html')).read(), dict(
        PLATE_COUNT=str(len(plates)),
        PETG=str(sum(plate.grams for plate in plates if build.TPU_MARK not in plate.name)),
        TPU=str(sum(plate.grams for plate in plates if build.TPU_MARK in plate.name)),
        PLATES=build.plate_rows(plates, scenes),
        PLATE_TOTALS=build.plate_total_row('All %d plates' % len(plates), 'Every plate once', plates),
        BOUGHT=bought_table,
        CURRENCY=currency,
        BUY=build.hardware_rows(scenes, drawings['hw'], [row for row in [M2_SCREW] + hardware.TO_BUY if row[0] in kinds_used])))
    page = markup.fill(open(build.TEMPLATE).read(), dict(
        TITLE='RC remote assembly',
        HEADING='RC remote assembly',
        LINKS=markup.page_links([('#list', 'Parts List'), (SITE_FRONT_PAGE, 'Car')]),
        THING='remote',
        PAGES=pages,
        PRINT=build.printed_guide(texts['start'], scenes, texts['finished']),
        APP=open(build.APP).read(),
        DATA=markup.data_json(data)))
    with open(PAGE, 'w') as file:
        file.write(page)
    print(len(page) // 1024, 'KB', sum(len(scene['steps']) for scene in scenes.values()), 'steps')


if __name__ == '__main__':
    build_page()
