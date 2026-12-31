# What the print file does not say about its plates: print time and grams from the slice, and the chapters using each.
# The plates' names are read from the print file.
from collections import namedtuple

Plate = namedtuple('Plate', 'number name time grams chapters')

# (plate number, print time, grams, chapters). The plates are numbered in the order of the guide
PLATE_FACTS = [
    ( 1, '4 h 29 min',    106, ['floor']),
    ( 2, '4 h 37 min',    107, ['floor']),
    ( 3, '4 h 59 min',    119, ['floor']),
    ( 4, '4 h 16 min',    107, ['gear']),
    ( 5, '4 h 16 min',    107, ['gear']),
    ( 6, '3 h 17 min',     73, ['arms']),
    ( 7, '3 h 24 min',     75, ['arms']),
    ( 8, '1 h 43 min',     20, ['arms']),
    ( 9, '1 h 12 min',     24, ['arms']),
    (10, '1 h 51 min',     50, ['shocks']),
    (11, '2 h 21 min',     58, ['shocks']),
    (12, '2 h 13 min',     46, ['shaft', 'steering']),
    (13, '58 min',         21, ['steering']),
    (14, '48 min',         10, ['steering']),
    (15, '1 h 39 min',     37, ['motor', 'gap']),
    (16, '5 h 31 min',    233, ['rail', 'frame']),
    (17, '2 h 46 min',    106, ['brace']),
    (18, '1 h 49 min',     55, ['esc']),
    (19, '1 h 49 min',     46, ['box']),
    (20, '59 min',         23, ['lid']),
    (21, '1 h 3 min',      11, ['servo']),
    (22, '3 h 16 min',    123, ['guard']),
    (23, '3 h 46 min',     86, ['quick']),
    (24, '8 h 56 min',    128, ['bumper']),
    (25, '10 h 14 min',   140, ['offroad']),
    (26, '2 h 25 min',     52, ['offroad']),
    (27, '15 h 52 min',   238, ['shovel']),
    (28, '6 h 1 min',     177, ['plow']),
    (29, '12 h 36 min',   291, ['plow']),
    (30, '2 h 26 min',     35, ['plow']),
    (31, '3 h 38 min',     96, ['spoiler']),
    (32, '5 h 7 min',      70, ['tail']),
    (33, '3 h 7 min',      68, ['tail']),
    (34, '3 h 16 min',    101, ['phone']),
    (35, '4 h 13 min',    104, ['wall']),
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
