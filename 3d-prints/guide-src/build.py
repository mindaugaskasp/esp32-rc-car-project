# Builds ../assembly-guide.html from the files in this folder and ../../parts.txt.
# python3 build.py   (plain python3, not -I: the files here import each other. Needs numpy)
import os
import re

import acc
import bought
import car
import chapters
import crash
import crash_scenes
import drivetrain
import hardware
import markup
import mesh
import motion
import plates
import printfile
import steering
import texts
import weights
from spec import CAR_ORIGIN
from threemf import ThreeMF

HERE = os.path.dirname(os.path.abspath(__file__))
TEMPLATE = os.path.join(HERE, 'template.html')
APP = os.path.join(HERE, 'app.js')
PAGES = os.path.join(HERE, 'pages.html')
PAGE = os.path.join(HERE, '..', 'assembly-guide.html')

# what the camera shows of the finished car
WHOLE_CAR_FRAMING = dict(center=[0, 136, -14], halfHeight=205, halfWidth=232, azimuth=-38, elevation=34)
LINKS_TO_PAGES = [('#acc', 'Accessories'), ('#list', 'Parts List'), ('remote-assembly-guide.html', 'ESP32 Controller')]

# filament by material: every plate once. Plate 2 is printed instead of 1, and 10 instead of 11
PLATES_NOT_COUNTED = (2, 10)
TPU_MARK = 'TPU 95A'
MATERIALS = ('PETG', TPU_MARK)
BUMPER_CHAPTER = 'bumper'
# the chapters that print in TPU, with the words the page uses for what each prints
TPU_PRINTS = [(BUMPER_CHAPTER, 'front bumper'), ('offroad', 'off-road bumper'), ('shovel', 'V snow shovel'), ('plow', 'plow edge strips'),
              ('tail', 'rear bumper')]
PLATE_MENTION = re.compile(r'[Pp]lates? (\d+(?:, \d+)*(?: and \d+)?)')


# ---- the chapters as the page reads them: the drawings of chapters.py with the words of texts.py

def page_step(drawn, words, chapter_marks):
    as_page = dict(t=words.title, d=words.lines, warn=words.warning, cam=drawn['cam'], fit=drawn['fit'], hw=drawn['hw'],
                   marks=drawn.get('marks') or chapter_marks)
    if drawn.get('at'):
        as_page['at'] = list(drawn['at'])
    if drawn.get('play'):
        as_page['play'] = drawn['play']
    if words.more:
        as_page['more'] = words.more
    as_page['old'] = drawn['old']
    return as_page


def page_chapter(drawn, words):
    assert len(words.steps) == len(drawn['steps']), (drawn['id'], len(words.steps), len(drawn['steps']))
    steps = [page_step(drawn_step, step_words, drawn['marks'])
             for drawn_step, step_words in zip(drawn['steps'], words.steps)]
    return dict(name=drawn['name'], at=drawn['at'], parts=drawn['parts'], steps=steps, plate=words.plate,
                ins=words.inserts, scr=words.screws, nut=words.nuts, extra=words.extra, opt=words.optional, note=words.note,
                hide=drawn['hide'])


def page_chapters():
    """Every chapter by its key, in the order of the guide."""
    assert set(texts.CHAPTERS) == {drawn['id'] for drawn in chapters.CHAPTERS}, 'texts.py and chapters.py differ'
    return {drawn['id']: page_chapter(drawn, texts.CHAPTERS[drawn['id']]) for drawn in chapters.CHAPTERS}


# ---- the table of screws, inserts, nuts and washers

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


# ---- the plates: the print file names them, plates.py adds what only a slice or the guide knows

def numbers_in(text):
    return {int(number) for number in re.findall(r'\d+', text)}


def plate_rows(named_plates, scenes):
    return markup.rows(
        markup.plate_row(plate.number, plate.name.replace(' - ', ', '), plate.time, plate.grams,
                         [(chapter, scenes[chapter]['name']) for chapter in plate.chapters])
        for plate in named_plates)


def plate_total_row(name, which, counted):
    hours, minutes = divmod(sum(acc.minutes_of(plate.time) for plate in counted), 60)
    grams = {material: sum(plate.grams for plate in counted if (TPU_MARK in plate.name) == (material == TPU_MARK))
             for material in MATERIALS}
    rolls = [(bought.spools(material_grams), material) for material, material_grams in grams.items() if material_grams]
    return markup.plate_total_row(name, which, hours, minutes, sum(grams.values()), rolls)


def plate_total_rows(named_plates, scenes):
    once = [plate for plate in named_plates if plate.number not in PLATES_NOT_COUNTED]
    needed = [plate for plate in once if any(not scenes[chapter]['opt'] for chapter in plate.chapters)]
    left_out = ', '.join(str(number) for number in PLATES_NOT_COUNTED[:-1]) + ' and %d' % PLATES_NOT_COUNTED[-1]
    return markup.rows([
        plate_total_row('The car without its add-ons', 'Only the plates of chapters that are not optional', needed),
        plate_total_row('The car with every add-on', 'Without plates %s: each is the other version of a plate counted here' % left_out,
                        once),
        plate_total_row('All %d plates' % len(named_plates), 'Every plate once', named_plates),
    ])


def check_plates_hold_parts(key, scene, print_file):
    holding = printfile.plates_of(a_part['m'] for a_part in scene['parts'])
    for number in sorted(numbers_in(scene['plate'])):
        if number not in holding:
            plate = print_file.plate(number)
            raise SystemExit(
                'The chapter %r (%s) prints plate %d, but in the print file that plate holds none of the parts '
                'the chapter draws.\nPlate %d is %r and holds: %s.\n'
                'Correct the plate numbers in plates.py and in the chapter, or the rows in printfile.py.'
                % (key, scene['name'], number, number, plate.name, ', '.join(name for _, name in plate.objects)))


def check_plates_told(key, scene, chapters_of_plate):
    """A chapter's texts name only its own plates, or a plate that belongs to no chapter."""
    told = ' '.join([scene['opt'], scene['note']] + [' '.join(filter(None, (a_step['t'], a_step['d'], a_step['warn'])))
                                      for a_step in scene['steps']])
    for mention in PLATE_MENTION.finditer(told):
        for number in numbers_in(mention.group(1)):
            assert number in chapters_of_plate, (key, mention.group(0))
            assert not chapters_of_plate[number] or key in chapters_of_plate[number], (key, mention.group(0))


def check_chapter_plates(scenes, named_plates, print_file):
    """A chapter names exactly the plates that hold its parts."""
    chapters_of_plate = {plate.number: plate.chapters for plate in named_plates}
    for key, scene in scenes.items():
        its_plates = {number for number, keys in chapters_of_plate.items() if key in keys}
        assert numbers_in(scene['plate']) == its_plates, (key, scene['plate'])
        check_plates_hold_parts(key, scene, print_file)
        check_plates_told(key, scene, chapters_of_plate)


def tpu_plate(chapter, named_plates):
    for plate in named_plates:
        if chapter in plate.chapters and TPU_MARK in plate.name:
            return plate.number
    raise SystemExit('The chapter %r prints in TPU, but in the print file none of its plates has %r in its name.'
                     % (chapter, TPU_MARK))


def filament_by_material(named_plates):
    counted = [plate for plate in named_plates if plate.number not in PLATES_NOT_COUNTED]
    return {material: sum(plate.grams for plate in counted if (TPU_MARK in plate.name) == (material == TPU_MARK))
            for material in MATERIALS}


def tpu_words(named_plates, grams):
    return ', '.join('%d g for the %s' % (grams[tpu_plate(chapter, named_plates)], what)
                     for chapter, what in TPU_PRINTS)


# ---- the page's own texts

def finished_note(car_grams):
    return (texts.FINISHED_TITLE, 'The finished car weighs about %.1f kg.' % (car_grams / 1000))


def speed_table():
    # the speed table's words name the gear, the motor and the wheels of the parts list
    assert ('64T' in bought.GEAR_ROW and '64T' in texts.TOP_SPEED_HEAD[0]
            and '3900KV' in bought.POWER and '3900 KV' in texts.TOP_SPEED_NOTES[0]
            and '130 mm' in bought.WHEELS and '130 mm' in texts.TOP_SPEED_NOTES[0])
    return markup.speed_table(texts.TOP_SPEED_TITLE, texts.TOP_SPEED_HEAD, texts.TOP_SPEED, texts.TOP_SPEED_NOTES)


def weight_map(weighed):
    groups, rest, whole, with_extra = weighed
    spoiler, phone = with_extra['spoiler'], with_extra['phone']
    words = dict(
        front='%.0f %%' % (100 * whole.front_share),
        rear='%.0f %%' % (100 * (1 - whole.front_share)),
        left='%.0f %%' % (100 * whole.left_share),
        right='%.0f %%' % (100 * (1 - whole.left_share)),
        height='%.0f' % whole.height,
        rear_with_spoiler='%.0f %%' % (100 * (1 - spoiler.front_share)),
        rear_with_phone='%.0f %%' % (100 * (1 - phone.front_share)),
        height_with_phone='%.0f' % phone.height,
        measured=texts.CAR_KG_WITHOUT_BUMPER,
    )
    ends_and_sides = [(end, side) for end in ('front', 'rear') for side in ('left', 'right')]
    wheels = [(wheel.middle, whole.wheels[place]) for wheel, place in zip(weights.WHEELS, ends_and_sides)]
    return markup.weight_map(texts.WEIGHT_MAP_TITLE, [line.format(**words) for line in texts.WEIGHT_MAP_LINES],
                             groups, rest, whole, wheels)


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


# ---- the page

def drawn_meshes(scenes, whole_car, crashes):
    return ({a_part['m'] for scene in scenes.values() for a_part in scene['parts']}
            | {a_part['m'] for a_part in whole_car}
            | {pieces['typ'] for pieces in hardware.HARDWARE.values()}
            | {piece['m'] for piece in drivetrain.DRIVE_TRAIN}
            | {thing['m'] for scene in crashes for thing in scene['things']})


def page_data(scenes, whole_car, packed_meshes, named_plates, finished, speed, bought_rows, bought_meshes):
    """The page's data block. app.js reads these keys."""
    crashes = crash_scenes.for_page(whole_car)
    return dict(
        page=dict(finished=texts.FINISHED_NAME, tips=texts.FINISHED_TIPS, framing=WHOLE_CAR_FRAMING),
        start=list(texts.START),
        finished=list(finished),
        speed=speed,
        bought=bought_rows,
        drawn=bought_meshes,
        mesh={name: packed_meshes[name] for name in sorted(drawn_meshes(scenes, whole_car, crashes))},
        acc=acc.accessories(scenes, named_plates),
        scenes=scenes,
        order=list(scenes),
        car=whole_car,
        hw=hardware.HARDWARE,
        drive=drivetrain.on_page(),
        move=motion.moves_for_page(),
        sus=motion.SUSPENSION,
        ch=list(CAR_ORIGIN),
        col=hardware.COLOR,
        len=hardware.LENGTH_MM,
        crash=crashes)


def checked_plates(scenes):
    """The plates of the print file, once the print file, plates.py and the chapters agree."""
    print_file = ThreeMF(printfile.PRINT_FILE)
    named_plates = plates.named_plates(print_file)
    check_chapter_plates(scenes, named_plates, print_file)
    printfile.check_print_file(print_file, sorted(plate.number for plate in named_plates if plate.chapters))
    return named_plates


def build():
    steering.print_report()
    motion.print_report()
    scenes = page_chapters()
    screw_table = hardware_rows(scenes, hardware.HARDWARE, hardware.TO_BUY)
    whole_car = car.whole_car(list(scenes))
    named_plates = checked_plates(scenes)
    packed_meshes = mesh.meshes()
    grams = {plate.number: plate.grams for plate in named_plates}
    weighed = weights.weigh(grams[tpu_plate(BUMPER_CHAPTER, named_plates)])
    finished = finished_note(weighed[2].grams)
    filament = filament_by_material(named_plates)
    bought_table, currency, bought_rows, bought_meshes = bought.bought(filament)
    print('filament', filament)
    speed = speed_table() + weight_map(weighed) + markup.crash_list(
        texts.CRASH_TITLE, crash.rows_in_words(), texts.CRASH_NOTES)
    data = page_data(scenes, whole_car, packed_meshes, named_plates, finished, speed, bought_rows, bought_meshes)
    pages = markup.fill(open(PAGES).read(), dict(
        TPU=tpu_words(named_plates, grams),
        BUY=screw_table,
        BOUGHT=bought_table,
        CURRENCY=currency,
        ORIGINAL=markup.attribute(texts.ORIGINAL_CAR_URL),
        PLATES=plate_rows(named_plates, scenes),
        PLATE_TOTALS=plate_total_rows(named_plates, scenes),
        PLATE_COUNT=str(len(named_plates))))
    page = markup.fill(open(TEMPLATE).read(), dict(
        TITLE='RC car assembly',
        HEADING='RC car assembly',
        LINKS=markup.page_links(LINKS_TO_PAGES),
        THING='car',
        PAGES=pages,
        PRINT=printed_guide(texts.START, scenes, finished, speed),
        APP=open(APP).read(),
        DATA=markup.data_json(data)))
    open(PAGE, 'w').write(page)
    print(len(page) // 1024, 'KB', sum(len(scene['steps']) for scene in scenes.values()), 'steps')


if __name__ == '__main__':
    build()
