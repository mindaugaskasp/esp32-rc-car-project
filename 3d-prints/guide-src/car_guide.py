# The car's guide: its pages, the data its 3D view draws, and its rows of the Parts List.
import os
import re

import acc
import bought
import car
import chapters
import crash
import crash_scenes
import drivetrain
import fitted
import hardware
import markup
import mesh
import motion
import plates
import printfile
import steering
import surroundings
import tables
import texts
import weights
from spec import CAR_ORIGIN
from threemf import ThreeMF

HERE = os.path.dirname(os.path.abspath(__file__))
PAGES = os.path.join(HERE, 'pages.html')
# what the camera shows of the finished car
WHOLE_CAR_FRAMING = dict(center=[0, 136, -14], halfHeight=205, halfWidth=232, azimuth=-38, elevation=34)

# filament by material: every plate once. Plate 2 is printed instead of 1, and 10 instead of 11
PLATES_NOT_COUNTED = (2, 10)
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
    if drawn.get('alone'):
        as_page['alone'] = 1
    if drawn.get('rides'):
        keys, apart = drawn['rides']
        as_page['rides'] = dict(keys=list(keys), ex=list(apart))
    if drawn.get('play'):
        as_page['play'] = drawn['play']
    if drawn.get('inPlay'):
        as_page['inPlay'] = list(drawn['inPlay'])
    if drawn.get('overview'):
        as_page['overview'] = 1
    if drawn.get('hide'):
        as_page['hide'] = list(drawn['hide'])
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
    optional = [bool(texts.CHAPTERS[drawn['id']].optional) for drawn in chapters.CHAPTERS]
    assert optional == sorted(optional), 'an optional chapter stands before one that the car needs'
    return {drawn['id']: page_chapter(drawn, texts.CHAPTERS[drawn['id']]) for drawn in chapters.CHAPTERS}


# ---- the plates: the print file names them, plates.py adds what only a slice or the guide knows

def is_needed(plate, scenes):
    return any(not scenes[chapter]['opt'] for chapter in plate.chapters)


def split_by_need(named_plates, scenes):
    return ([plate for plate in named_plates if is_needed(plate, scenes)],
            [plate for plate in named_plates if not is_needed(plate, scenes)])


def plate_total_rows(named_plates, scenes):
    """The line under the plates that the car needs, and the lines under the optional ones."""
    once = [plate for plate in named_plates if plate.number not in PLATES_NOT_COUNTED]
    needed, _ = split_by_need(once, scenes)
    left_out = ', '.join(str(number) for number in PLATES_NOT_COUNTED[:-1]) + ' and %d' % PLATES_NOT_COUNTED[-1]
    needed_row = tables.plate_total_row('The car without its add-ons', 'Without plates %s: each is the other version of a plate counted here' % left_out, needed)
    return needed_row, markup.rows([
        tables.plate_total_row('The car with every add-on', 'Without plates %s: each is the other version of a plate counted here' % left_out,
                        once),
        tables.plate_total_row('All %d plates' % len(named_plates), 'Every plate once', named_plates),
    ])


def check_plates_hold_parts(key, scene, print_file):
    holding = printfile.plates_of(a_part['m'] for a_part in scene['parts'])
    for number in sorted(tables.numbers_in(scene['plate'])):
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
        for number in tables.numbers_in(mention.group(1)):
            assert number in chapters_of_plate, (key, mention.group(0))
            assert not chapters_of_plate[number] or key in chapters_of_plate[number], (key, mention.group(0))


def check_chapter_plates(scenes, named_plates, print_file):
    """A chapter names exactly the plates that hold its parts."""
    chapters_of_plate = {plate.number: plate.chapters for plate in named_plates}
    for key, scene in scenes.items():
        its_plates = {number for number, keys in chapters_of_plate.items() if key in keys}
        assert tables.numbers_in(scene['plate']) == its_plates, (key, scene['plate'])
        check_plates_hold_parts(key, scene, print_file)
        check_plates_told(key, scene, chapters_of_plate)


def tpu_plate(chapter, named_plates):
    for plate in named_plates:
        if chapter in plate.chapters and tables.TPU_MARK in plate.name:
            return plate.number
    raise SystemExit('The chapter %r prints in TPU, but in the print file none of its plates has %r in its name.'
                     % (chapter, tables.TPU_MARK))


def filament_by_material(named_plates):
    counted = [plate for plate in named_plates if plate.number not in PLATES_NOT_COUNTED]
    return {material: sum(plate.grams for plate in counted if (tables.TPU_MARK in plate.name) == (material == tables.TPU_MARK))
            for material in tables.MATERIALS}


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


# ---- the page

def drawn_meshes(scenes, whole_car, crashes):
    return ({a_part['m'] for scene in scenes.values() for a_part in scene['parts']}
            | {a_part['m'] for a_part in whole_car}
            | {pieces['typ'] for pieces in hardware.HARDWARE.values()}
            | {piece['m'] for piece in drivetrain.DRIVE_TRAIN}
            | {thing['m'] for scene in crashes for thing in scene['things']}
            | {tables.SCREW_ARROW})


def page_data(scenes, whole_car, turning, on_car, packed_meshes, named_plates, finished, speed, bought_rows, bought_meshes):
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
        onCar=on_car,
        hw=hardware.HARDWARE,
        drive=turning,
        move=motion.moves_for_page(),
        sus=motion.SUSPENSION,
        ch=list(CAR_ORIGIN),
        col=hardware.COLOR,
        len=hardware.LENGTH_MM,
        names=hardware.NAME,
        crash=crashes)


def checked_plates(scenes):
    """The plates of the print file, once the print file, plates.py and the chapters agree."""
    print_file = ThreeMF(printfile.PRINT_FILE)
    named_plates = plates.named_plates(print_file)
    check_chapter_plates(scenes, named_plates, print_file)
    printfile.check_print_file(print_file, sorted(plate.number for plate in named_plates if plate.chapters))
    return named_plates


def read():
    """The car's guide, ready for build.py."""
    steering.print_report()
    motion.print_report()
    scenes = page_chapters()
    whole_car = car.whole_car(list(scenes))
    turning = car.drive_train(list(scenes))
    surroundings.add_surroundings(scenes, whole_car + turning)
    on_car = fitted.keep_fitted(scenes, whole_car, mesh.triangles_by_name())
    named_plates = checked_plates(scenes)
    packed_meshes = mesh.meshes()
    grams = {plate.number: plate.grams for plate in named_plates}
    weighed = weights.weigh(grams[tpu_plate(BUMPER_CHAPTER, named_plates)])
    finished = finished_note(weighed[2].grams)
    filament = filament_by_material(named_plates)
    bought_table, bought_rows, bought_meshes = bought.bought(filament)
    print('filament', filament)
    speed = speed_table() + weight_map(weighed) + markup.crash_list(
        texts.CRASH_TITLE, crash.rows_in_words(), texts.CRASH_NOTES)
    needed_plates, optional_plates = split_by_need(named_plates, scenes)
    needed_total, all_totals = plate_total_rows(named_plates, scenes)
    return tables.Guide(
        title='RC car assembly',
        thing='car',
        scenes=scenes,
        pages=markup.fill(open(PAGES).read(), dict(
            ORIGINAL=markup.attribute(texts.ORIGINAL_CAR_URL),
            PLATES=tables.plate_rows(needed_plates, scenes),
            PLATE_TOTAL=needed_total,
            OPTIONAL_PLATES=tables.plate_rows(optional_plates, scenes),
            OPTIONAL_PLATE_COUNT=str(len(optional_plates)),
            OPTIONAL_PLATE_TOTALS=all_totals,
            PLATE_COUNT=str(len(named_plates)))),
        printed=tables.printed_guide(texts.START, scenes, finished, speed),
        data=page_data(scenes, whole_car, turning, on_car, packed_meshes, named_plates, finished, speed, bought_rows, bought_meshes),
        parts=dict(
            CAR_BOUGHT=bought_table,
            CAR_SCREWS=tables.hardware_rows(scenes, hardware.HARDWARE, hardware.TO_BUY),
            CAR_TPU=tpu_words(named_plates, grams)))
