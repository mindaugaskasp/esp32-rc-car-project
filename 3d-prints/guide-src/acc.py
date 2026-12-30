# The Accessories page: one entry for each optional add-on in the print file.
# car_guide.py calls accessories() once the chapters' scenes and the plates exist.
from collections import namedtuple

# chapter   the chapter that fits it
# view      where its picture is taken from, as (turn, height) in degrees
# shown     the chapter's printed pieces that belong to it
# step      the step whose pieces are drawn, where the chapter's last step would be wrong
# hardware  the hardware drawn with them, where all the chapter's hardware would be wrong
Accessory = namedtuple('Accessory', 'chapter name what material view shown step hardware', defaults=(None, None))

ACCESSORIES = [
    Accessory(
        chapter='phone',
        name='Phone stand',
        what='Holds a phone for filming. The stand slides out of the rail on the brace.',
        material='PETG',
        view=(-52, 24),
        shown=['acc_rail', 'phone_base', 'stand_knob', 'phone_holder', 'phone_jaw']),
    Accessory(
        chapter='spoiler',
        name='Rear spoiler',
        what='A wing on the rear gearbox.',
        material='PETG',
        view=(-58, 22),
        shown=['spoiler']),
    Accessory(
        chapter='tail',
        name='Rear quick connect and bumper',
        what='A step bumper with four lamps for red 5 mm LEDs. Bumper and spoiler slide on together, and one knob from below locks them.',
        material='TPU 95A and PETG',
        view=(-32, 20),
        shown=['rear_bumper', 'rear_adapter', 'rear_socket', 'rear_knob', 'led_lens', 'led_collar'],
        step=10,
        hardware=[]),
    Accessory(
        chapter='quick',
        name='Front quick connect',
        what='A socket for the front gearbox. The bumpers, the V snow shovel and the snow plow slide onto it, each on its own adapter.',
        material='PETG',
        view=(52, 34),
        shown=['front_socket'],
        step=1,
        hardware=[]),
    Accessory(
        chapter='bumper',
        name='Front bumper',
        what='Folds up in a crash and springs back. Its ends reach past the front tires. Slides onto the front quick connect.',
        material='TPU 95A',
        view=(128, 38),
        shown=['bumper']),
    Accessory(
        chapter='offroad',
        name='Off-road front bumper',
        what='A truck-style bumper with a tube guard and four lamps for 5 mm LEDs. Goes on in place of the front bumper.',
        material='TPU 95A and PETG',
        view=(150, 20),
        shown=['offroad_bumper', 'grille_guard_fitted', 'led_lens', 'led_collar'],
        step=8,
        hardware=['or_gwash', 'or_gscr']),
    Accessory(
        chapter='shovel',
        name='V snow shovel',
        what='Parts snow to both sides. Goes on in place of the front bumper.',
        material='TPU 95A',
        view=(128, 26),
        shown=['shovel_v', 'screw_knob']),
    Accessory(
        chapter='plow',
        name='Snow plow',
        what='Clears a strip of fresh snow, straight or to either side. Goes on in place of the front bumper.',
        material='PETG and TPU 95A',
        view=(128, 26),
        shown=['plough_mount', 'plough_swivel', 'plough_frame', 'plough_blade', 'plough_edge'],
        step=9,
        hardware=['pl_wash', 'pl_scr', 'pl_ton', 'pl_tonn', 'pl_hin1', 'pl_hin2', 'pl_hnut1', 'pl_hnut2',
                  'pl_hnut', 'pl_hscr', 'pl_ang']),
    Accessory(
        chapter='wall',
        name='Wall bracket',
        what='Holds the car nose up on a wall, by the front quick connect’s socket.',
        material='PETG',
        view=(-58, 24),
        shown=['wall_bracket'],
        step=0,
        hardware=[]),
]


def accessories(scenes, plates):
    """The page's entry for each accessory.

    scenes: the chapters as the page reads them. plates: what plates.named_plates() returns.
    """
    return [_entry(accessory, scenes[accessory.chapter], [plate for plate in plates if accessory.chapter in plate.chapters])
            for accessory in ACCESSORIES]


def _entry(accessory, scene, its_plates):
    numbers = [plate.number for plate in its_plates]
    return dict(
        id=accessory.chapter,
        name=accessory.name,
        what=accessory.what,
        az=accessory.view[0],
        el=accessory.view[1],
        parts=_drawn_parts(accessory, scene),
        hw=[key for step in scene['steps'] for key in step['hw']] if accessory.hardware is None else accessory.hardware,
        facts='%s · %s' % (accessory.material, _time_and_grams(its_plates)),
        plate=_plate_words(numbers),
        rows=numbers,
    )


def _drawn_parts(accessory, scene):
    step = len(scene['steps']) - 1 if accessory.step is None else accessory.step
    parts = [dict(m=part['m'], c=part['c'], t=part['t'], r=part['r'])
             for part in scene['parts']
             if part['m'] in accessory.shown and (part['steps'] is None or step in part['steps'])]
    assert {part['m'] for part in parts} == set(accessory.shown), (accessory.chapter, [part['m'] for part in parts])
    return parts


def _time_and_grams(plates):
    minutes = sum(minutes_of(plate.time) for plate in plates)
    return '%s · %d g' % (_time_span(minutes), sum(plate.grams for plate in plates))


def minutes_of(time):
    """'2 h 46 min' or '51 min' as minutes."""
    hours, minutes = time.split(' h ') if ' h ' in time else ('0', time)
    return int(hours) * 60 + int(minutes.split(' ')[0])


def _time_span(minutes):
    if minutes >= 60:
        return '%d h %d min' % divmod(minutes, 60)
    return '%d min' % minutes


def _plate_words(numbers):
    if len(numbers) == 1:
        return 'Plate %d' % numbers[0]
    return 'Plates %s and %d' % (', '.join(str(number) for number in numbers[:-1]), numbers[-1])
