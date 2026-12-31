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
from bambu import changed_layer_ranges
from bambu import cut_information
from bambu import grid_columns
from bambu import move_in_assembly
from bambu import move_in_model
from bambu import plate_blocks
from bambu import plate_number
from bambu import plate_of_each_copy
from bambu import stop_unless
from bambu import way_between

FILAMENT_SEQUENCE = 'Metadata/filament_sequence.json'
PICTURE = r'(Metadata/(?:plate|plate_no_light|top|pick)_)(\d+)((?:_small)?\.png)'


def cut_out(pattern, text, what, only_first=False):
    text, count = re.subn(pattern, '', text, count=1 if only_first else 0, flags=re.S)
    stop_unless(count, 'found no %s to take out' % what)
    return text


class Removal:
    def __init__(self, plates, gone):
        self.gone = gone
        self.old_count = len(plates)
        stop_unless(1 <= gone <= self.old_count, 'there is no plate %d: the file has %d' % (gone, self.old_count))
        self.old_columns = grid_columns(self.old_count)
        self.new_columns = grid_columns(self.old_count - 1)
        self.plate_of = plate_of_each_copy(plates)
        self.objects = sorted({object_id for (object_id, _), plate in self.plate_of.items() if plate == gone})
        for (object_id, _), plate in self.plate_of.items():
            stop_unless(object_id not in self.objects or plate == gone,
                        'an object of plate %d also stands on plate %d' % (gone, plate))

    def new_number(self, plate):
        return plate - 1 if plate > self.gone else plate

    def shift_of(self, object_id, copy):
        plate = self.plate_of[object_id, copy]
        return way_between(plate, self.old_columns, self.new_number(plate), self.new_columns)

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
    return move_in_model(model, removal.shift_of)


def new_settings(settings, removal):
    for object_id in removal.objects:
        settings = cut_out(r'  <object id="%s">.*?</object>\n' % object_id, settings, 'settings of object ' + object_id,
                           only_first=True)
        settings = cut_out(r'   <assemble_item object_id="%s" [^>]*/>\n' % object_id, settings,
                           'assembly place of object ' + object_id)

    def renumbered_plate(match):
        block, number = match[0], plate_number(match[0])
        if number == removal.gone:
            return ''
        block = block.replace('plater_id" value="%d"' % number, 'plater_id" value="%d"' % removal.new_number(number))
        return re.sub(PICTURE, lambda picture: removal.new_picture_name(picture[0]) or picture[0], block)

    settings = move_in_assembly(settings, removal.shift_of)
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
    model_left = new_model(model, removal)
    changed = {
        MODEL: model_left,
        SETTINGS: new_settings(settings, removal),
        RELATIONSHIPS: relationships,
        CUT_INFORMATION: cut_information(project.text(CUT_INFORMATION), objects_left),
        **changed_layer_ranges(project, model_left),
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
