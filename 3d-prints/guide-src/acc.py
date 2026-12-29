# The Accessories page: one entry for each optional add-on in the print file.
# build.py calls accessories() once the chapters' scenes and the plates exist.
from collections import namedtuple

# chapter   the chapter that fits it
# view      where its picture is taken from, as (turn, height) in degrees
# shown     the chapter's printed pieces that belong to it
# step      the step whose pieces are drawn, where the chapter's last step would be wrong
# hardware  the hardware drawn with them, where all the chapter's hardware would be wrong
# either    True where each plate is another version, and only one of them is printed
Accessory = namedtuple('Accessory', 'chapter name what material plates view shown step hardware either',
                       defaults=(None, None, False))

ACCESSORIES = [
    Accessory(
        chapter='phone',
        name='Phone stand',
        what='Holds a phone for filming. The stand slides out of the rail on the brace.',
        material='PETG',
        plates=[17, 9],
        view=(-52, 24),
        shown=['acc_rail', 'phone_base', 'knob', 'phone_holder', 'phone_jaw']),
    Accessory(
        chapter='shocks',
        name='Shock mounts',
        what='Stronger upper mounts for the shocks, in one piece or on risers that set the ride height.',
        material='PETG',
        plates=[23, 24],
        view=(150, 24),
        shown=['shock_mount_one', 'shock_mount', 'shock_riser'],
        step=0,
        hardware=[],
        either=True),
    Accessory(
        chapter='spoiler',
        name='Rear spoiler',
        what='A wing on the rear gearbox.',
        material='PETG',
        plates=[16],
        view=(-58, 22),
        shown=['spoiler']),
    Accessory(
        chapter='bumper',
        name='Front bumper',
        what='Folds up in a crash and springs back. Its ends reach past the front tires.',
        material='TPU 95A',
        plates=[15],
        view=(128, 38),
        shown=['bumper']),
    Accessory(
        chapter='shovel',
        name='V snow shovel',
        what='Parts snow to both sides. Goes on in place of the front bumper.',
        material='TPU 95A',
        plates=[19],
        view=(128, 26),
        shown=['shovel_v', 'screw_knob']),
    Accessory(
        chapter='plow',
        name='Snow plow',
        what='Clears a strip of fresh snow, straight or to either side. Goes on in place of the front bumper.',
        material='PETG and TPU 95A',
        plates=[20, 21, 22],
        view=(128, 26),
        shown=['plough_mount', 'plough_swivel', 'plough_frame', 'plough_blade', 'plough_edge'],
        step=7,
        hardware=['pl_wash', 'pl_scr', 'pl_ton', 'pl_tonn', 'pl_hin1', 'pl_hin2', 'pl_hnut1', 'pl_hnut2',
                  'pl_hnut', 'pl_hscr', 'pl_ang']),
]


def accessories(scenes, plates):
    """The page's entry for each accessory.

    scenes: the chapters as the page reads them. plates: what plates.named_plates() returns.
    """
    plate_by_number = {plate.number: plate for plate in plates}
    return [_entry(accessory, scenes[accessory.chapter], plate_by_number) for accessory in ACCESSORIES]


def _entry(accessory, scene, plate_by_number):
    numbers = sorted(accessory.plates)
    its_plates = [plate_by_number[number] for number in numbers]
    assert all(accessory.chapter in plate.chapters for plate in its_plates), accessory.chapter
    return dict(
        id=accessory.chapter,
        name=accessory.name,
        what=accessory.what,
        az=accessory.view[0],
        el=accessory.view[1],
        parts=_drawn_parts(accessory, scene),
        hw=[key for step in scene['steps'] for key in step['hw']] if accessory.hardware is None else accessory.hardware,
        facts='%s · %s' % (accessory.material, _time_and_grams(its_plates, accessory.either)),
        plate=_plate_words(numbers, accessory.either),
        rows=numbers,
    )


def _drawn_parts(accessory, scene):
    step = len(scene['steps']) - 1 if accessory.step is None else accessory.step
    parts = [dict(m=part['m'], c=part['c'], t=part['t'], r=part['r'])
             for part in scene['parts']
             if part['m'] in accessory.shown and (part['steps'] is None or step in part['steps'])]
    assert {part['m'] for part in parts} == set(accessory.shown), (accessory.chapter, [part['m'] for part in parts])
    return parts


def _time_and_grams(plates, either):
    if either:
        return ' or '.join('%s, %d g' % (plate.time, plate.grams) for plate in plates)
    minutes = sum(_minutes(plate.time) for plate in plates)
    return '%s · %d g' % (_time_span(minutes), sum(plate.grams for plate in plates))


def _minutes(time):
    """'2 h 46 min' or '51 min' as minutes."""
    hours, minutes = time.split(' h ') if ' h ' in time else ('0', time)
    return int(hours) * 60 + int(minutes.split(' ')[0])


def _time_span(minutes):
    if minutes >= 60:
        return '%d h %d min' % divmod(minutes, 60)
    return '%d min' % minutes


def _plate_words(numbers, either):
    if len(numbers) == 1:
        return 'Plate %d' % numbers[0]
    word, joined_by = ('Plate', 'or') if either else ('Plates', 'and')
    return '%s %s %s %d' % (word, ', '.join(str(number) for number in numbers[:-1]), joined_by, numbers[-1])
