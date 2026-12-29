# Takes one plate and the objects on it out of the print file, renumbers the later plates and moves their objects
# to each plate's new place in Bambu Studio's grid.
# python3 removeplate.py SOURCE.3mf RESULT.3mf PLATE_NUMBER
import json
import re
import sys
import zipfile

from bambu import CUT_INFORMATION
from bambu import MODEL
from bambu import RELATIONSHIPS
from bambu import SETTINGS
from bambu import Project
from bambu import cut_information
from bambu import grid_columns
from bambu import grid_position
from bambu import plate_blocks
from bambu import stop_unless

FILAMENT_SEQUENCE = 'Metadata/filament_sequence.json'
PICTURE = r'(Metadata/(?:plate|plate_no_light|top|pick)_)(\d+)((?:_small)?\.png)'


def cut_out(pattern, text, what, only_first=False):
    text, count = re.subn(pattern, '', text, count=1 if only_first else 0, flags=re.S)
    stop_unless(count, 'found no %s to take out' % what)
    return text


def plate_number(block):
    return int(re.search(r'plater_id" value="(\d+)"', block)[1])


class Removal:
    def __init__(self, plates, gone):
        self.gone = gone
        self.old_count = len(plates)
        stop_unless(1 <= gone <= self.old_count, 'there is no plate %d: the file has %d' % (gone, self.old_count))
        self.old_columns = grid_columns(self.old_count)
        self.new_columns = grid_columns(self.old_count - 1)
        self.plate_of = {}          # (object id, copy) to its old plate
        for block in plates:
            copies = re.findall(r'object_id" value="(\d+)"/>\s*<metadata key="instance_id" value="(\d+)"', block)
            for object_id, copy in copies:
                self.plate_of[object_id, int(copy)] = plate_number(block)
        self.objects = sorted({object_id for (object_id, _), plate in self.plate_of.items() if plate == gone})
        for (object_id, _), plate in self.plate_of.items():
            stop_unless(object_id not in self.objects or plate == gone,
                        'an object of plate %d also stands on plate %d' % (gone, plate))

    def new_number(self, plate):
        return plate - 1 if plate > self.gone else plate

    def moved(self, transform, object_id, copy):
        plate = self.plate_of[object_id, copy]
        old_x, old_y = grid_position(plate, self.old_columns)
        new_x, new_y = grid_position(self.new_number(plate), self.new_columns)
        numbers = transform.split()
        numbers[9] = '%g' % round(float(numbers[9]) + new_x - old_x, 4)
        numbers[10] = '%g' % round(float(numbers[10]) + new_y - old_y, 4)
        return ' '.join(numbers)

    def new_picture_name(self, name):
        """A plate's picture under its new number, None if its plate goes. Other files keep their name."""
        picture = re.fullmatch(PICTURE, name)
        if not picture:
            return name
        start, number, end = picture[1], int(picture[2]), picture[3]
        return None if number == self.gone else '%s%d%s' % (start, self.new_number(number), end)


def mesh_files_to_drop(model, objects):
    files = {object_id: re.findall(r'p:path="([^"]+)"', body)
             for object_id, body in re.findall(r'<object id="(\d+)"[^>]*>(.*?)</object>', model, re.S)}
    dropped = [name for object_id in objects for name in files[object_id]]
    kept = {name for object_id, names in files.items() if object_id not in objects for name in names}
    stop_unless(not kept & set(dropped), 'a mesh file of this plate is shared with an object that stays')
    return dropped


def new_model(model, removal):
    for object_id in removal.objects:
        model = cut_out(r'  <object id="%s" [^>]*>.*?</object>\n' % object_id, model, 'object ' + object_id, only_first=True)
        model = cut_out(r'  <item objectid="%s" [^>]*/>\n' % object_id, model, 'item of object ' + object_id)
    copies_seen = {}

    def moved_item(item):
        object_id, transform = item[1], item[2]
        copy = copies_seen.get(object_id, 0)
        copies_seen[object_id] = copy + 1
        return item[0].replace(transform, removal.moved(transform, object_id, copy))

    return re.sub(r'  <item objectid="(\d+)"[^>]*transform="([^"]+)"[^>]*/>\n', moved_item, model)


def new_settings(settings, removal):
    for object_id in removal.objects:
        settings = cut_out(r'  <object id="%s">.*?</object>\n' % object_id, settings, 'settings of object ' + object_id,
                           only_first=True)
        settings = cut_out(r'   <assemble_item object_id="%s" [^>]*/>\n' % object_id, settings,
                           'assembly place of object ' + object_id)

    def moved_assembly_item(item):
        object_id, copy, transform = item[1], int(item[2]), item[3]
        return item[0].replace(transform, removal.moved(transform, object_id, copy))

    def renumbered_plate(match):
        block, number = match[0], plate_number(match[0])
        if number == removal.gone:
            return ''
        block = block.replace('plater_id" value="%d"' % number, 'plater_id" value="%d"' % removal.new_number(number))
        return re.sub(PICTURE, lambda picture: removal.new_picture_name(picture[0]) or picture[0], block)

    settings = re.sub(r'<assemble_item object_id="(\d+)" instance_id="(\d+)" transform="([^"]+)"',
                      moved_assembly_item, settings)
    return re.sub(r'  <plate>\n.*?  </plate>\n', renumbered_plate, settings, flags=re.S)


def new_filament_sequence(text, removal):
    plates = {}
    for key, value in json.loads(text).items():
        number = int(key.split('_')[1])
        if number != removal.gone and number <= removal.old_count:
            plates['plate_%d' % removal.new_number(number)] = value
    return json.dumps(plates, separators=(',', ':'))


def save(project, path, changed, dropped, removal):
    skipped = {name.lstrip('/') for name in dropped}
    with zipfile.ZipFile(path, 'w', zipfile.ZIP_DEFLATED) as copy:
        for name in project.archive.namelist():
            new_name = None if name in skipped else removal.new_picture_name(name)
            if new_name is not None:
                data = changed[name].encode() if name in changed else project.archive.read(name)
                copy.writestr(new_name, data, zipfile.ZIP_DEFLATED)


def main(source, result, gone):
    project = Project(source)
    model, settings, relationships = project.text(MODEL), project.text(SETTINGS), project.text(RELATIONSHIPS)
    names = dict(re.findall(r'<object id="(\d+)">\s*<metadata key="name" value="([^"]*)"', settings))
    removal = Removal(plate_blocks(settings), int(gone))
    dropped = mesh_files_to_drop(model, removal.objects)
    for name in dropped:
        relationships = cut_out(r' <Relationship Target="%s"[^>]*/>\n' % re.escape(name), relationships, 'link to ' + name)
    objects_left = len(names) - len(removal.objects)
    changed = {
        MODEL: new_model(model, removal),
        SETTINGS: new_settings(settings, removal),
        RELATIONSHIPS: relationships,
        CUT_INFORMATION: cut_information(project.text(CUT_INFORMATION), objects_left),
    }
    if FILAMENT_SEQUENCE in project.archive.namelist():
        changed[FILAMENT_SEQUENCE] = new_filament_sequence(project.text(FILAMENT_SEQUENCE), removal)
    save(project, result, changed, dropped, removal)
    print('plates', removal.old_count, '->', removal.old_count - 1,
          '| grid columns', removal.old_columns, '->', removal.new_columns,
          '| objects gone', [names[object_id] for object_id in removal.objects],
          '| objects left', objects_left, '| mesh files dropped', len(dropped))


if __name__ == '__main__':
    main(*sys.argv[1:4])
