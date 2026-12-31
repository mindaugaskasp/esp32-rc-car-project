# Moves one plate to another number in the print file. The plates between shift by one, and every plate's objects move
# to its new place in Bambu Studio's grid.
# python3 moveplate.py SOURCE.3mf RESULT.3mf PLATE_NUMBER NEW_NUMBER
import json
import re
import sys
import zipfile

from bambu import MODEL
from bambu import SETTINGS
from bambu import Project
from bambu import grid_columns
from bambu import move_in_assembly
from bambu import move_in_model
from bambu import plate_blocks
from bambu import plate_number
from bambu import plate_of_each_copy
from bambu import stop_unless
from bambu import way_between
from removeplate import FILAMENT_SEQUENCE
from removeplate import PICTURE

PAUSES = 'Metadata/custom_gcode_per_layer.xml'


class Move:
    def __init__(self, plates, plate, new_number):
        count = len(plates)
        stop_unless(1 <= plate <= count and 1 <= new_number <= count, 'the file has plates 1 to %d' % count)
        order = [number for number in range(1, count + 1) if number != plate]
        order.insert(new_number - 1, plate)
        self.new_number = {old: new for new, old in enumerate(order, 1)}
        self.columns = grid_columns(count)
        self.plate_of = plate_of_each_copy(plates)

    def shift_of(self, object_id, copy):
        plate = self.plate_of[object_id, copy]
        return way_between(plate, self.columns, self.new_number[plate], self.columns)

    def new_picture_name(self, name):
        """A plate's picture under its new number. Other files keep their name."""
        picture = re.fullmatch(PICTURE, name)
        return '%s%d%s' % (picture[1], self.new_number[int(picture[2])], picture[3]) if picture else name


def new_settings(settings, move):
    settings = move_in_assembly(settings, move.shift_of)
    blocks = plate_blocks(settings)
    stop_unless(''.join(blocks) in settings, 'the plates do not follow each other in the file')
    renumbered = []
    for block in blocks:
        old, new = plate_number(block), move.new_number[plate_number(block)]
        block = block.replace('plater_id" value="%d"' % old, 'plater_id" value="%d"' % new)
        renumbered.append((new, re.sub(PICTURE, lambda picture: '%s%d%s' % (picture[1], new, picture[3]), block)))
    return settings.replace(''.join(blocks), ''.join(block for _, block in sorted(renumbered)))


def new_filament_sequence(text, move):
    return json.dumps({'plate_%d' % move.new_number[int(key.split('_')[1])]: value for key, value in json.loads(text).items()},
                      separators=(',', ':'))


def new_pauses(text, move):
    """A pause or filament change belongs to its plate by number."""
    return re.sub(r'(<plate_info id=")(\d+)"', lambda found: '%s%d"' % (found[1], move.new_number[int(found[2])]), text)


def main(source, result, plate, new_number):
    project = Project(source)
    settings = project.text(SETTINGS)
    move = Move(plate_blocks(settings), int(plate), int(new_number))
    changed = {MODEL: move_in_model(project.text(MODEL), move.shift_of), SETTINGS: new_settings(settings, move)}
    names = project.archive.namelist()
    if FILAMENT_SEQUENCE in names:
        changed[FILAMENT_SEQUENCE] = new_filament_sequence(project.text(FILAMENT_SEQUENCE), move)
    if PAUSES in names:
        changed[PAUSES] = new_pauses(project.text(PAUSES), move)
    with zipfile.ZipFile(result, 'w', zipfile.ZIP_DEFLATED) as copy:
        for name in names:
            copy.writestr(move.new_picture_name(name), changed.get(name) or project.archive.read(name), zipfile.ZIP_DEFLATED)
    print('plate', plate, '->', new_number, '| plates', len(move.new_number))


if __name__ == '__main__':
    stop_unless(len(sys.argv) == 5, 'usage: moveplate.py SOURCE.3mf RESULT.3mf PLATE_NUMBER NEW_NUMBER')
    main(*sys.argv[1:])
