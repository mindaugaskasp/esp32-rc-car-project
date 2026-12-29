# What the print file does not say about its plates: print time and grams from the slice, and the chapters using each.
# The plates' names are read from the print file.
from collections import namedtuple

Plate = namedtuple('Plate', 'number name time grams chapters')

# (plate number, print time, grams, chapters)
PLATE_FACTS = [
    ( 1, '51 min',        22, ['lid']),
    ( 2, '2 h 46 min',   106, ['brace']),
    ( 3, '1 h 49 min',    55, ['esc']),
    ( 4, '5 h 31 min',   233, ['rail', 'frame']),
    ( 5, '3 h 16 min',   123, ['guard', 'cover']),
    ( 6, '1 h 26 min',    33, ['motor']),
    ( 7, '1 h 49 min',    46, ['box']),
    ( 8, '14 h 7 min',   513, []),
    ( 9, '1 h 47 min',    58, ['phone']),
    (10, '26 min',         4, []),
    (11, '58 min',        21, ['steering']),
    (12, '1 h 33 min',    23, ['arms']),
    (13, '59 min',        10, ['servo']),
    (14, '1 h 49 min',    49, ['gear']),
    (15, '8 h 56 min',   128, ['bumper']),
    (16, '3 h 38 min',    96, ['spoiler']),
    (17, '1 h 47 min',    43, ['phone']),
    (18, '52 min',        11, ['steering', 'servo']),
    (19, '15 h 52 min',  238, ['shovel']),
    (20, '6 h 1 min',    177, ['plow']),
    (21, '12 h 36 min',  291, ['plow']),
    (22, '2 h 26 min',    35, ['plow']),
    (23, '1 h 50 min',    52, ['shocks']),
    (24, '2 h 20 min',    59, ['shocks']),
    (25, '4 h 29 min',   106, ['floor']),
    (26, '4 h 29 min',   106, ['floor']),
    (27, '4 h 59 min',   119, ['floor']),
    (28, '29 min',         5, ['floor', 'motor', 'guard']),
    (29, '4 h 23 min',   112, ['gear']),
    (30, '2 h 8 min',     51, ['gear']),
    (31, '4 h 10 min',    95, ['arms']),
    (32, '2 h 26 min',    54, ['arms']),
    (33, '1 h 9 min',     24, ['arms']),
    (34, '2 h 0 min',     39, ['steering']),
    (35, '20 min',         7, ['steering']),
]


def named_plates(print_file):
    """Every plate with the name the print file gives it. The file and PLATE_FACTS must list the same plates."""
    in_file = sorted(plate.number for plate in print_file.plates)
    listed = [row[0] for row in PLATE_FACTS]
    if in_file != listed:
        raise SystemExit(
            'plates.py lists %d plates (%s), the print file has %d (%s).\n'
            'Give plates.py one row for each plate of the print file, with its time, grams and chapters.'
            % (len(listed), ', '.join(map(str, listed)), len(in_file), ', '.join(map(str, in_file))))
    return [Plate(number, print_file.plate(number).name, time, grams, chapters)
            for number, time, grams, chapters in PLATE_FACTS]
