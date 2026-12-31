# Takes single objects out of the print file. Every other object and all plates stay where they are.
# python3 removeobject.py SOURCE.3mf RESULT.3mf "Object name" ...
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
from bambu import object_and_part_id
from bambu import object_block
from removeplate import cut_out
from removeplate import mesh_files_to_drop


def without_object(model, settings, object_id):
    model = cut_out(r'  <object id="%s" [^>]*>.*?</object>\n' % object_id, model, 'object ' + object_id, only_first=True)
    model = cut_out(r'  <item objectid="%s" [^>]*/>\n' % object_id, model, 'item of object ' + object_id)
    settings = cut_out(r'  <object id="%s">.*?</object>\n' % object_id, settings, 'settings of object ' + object_id, only_first=True)
    settings = cut_out(r'   <assemble_item object_id="%s" [^>]*/>\n' % object_id, settings, 'assembly place of ' + object_id)
    copy = r'    <model_instance>\n      <metadata key="object_id" value="%s"/>\n.*?    </model_instance>\n' % object_id
    return model, cut_out(copy, settings, 'place of object %s on a plate' % object_id)


def main(source, result, *names):
    project = Project(source)
    model, settings, relationships = project.text(MODEL), project.text(SETTINGS), project.text(RELATIONSHIPS)
    objects = [object_and_part_id(object_block(settings, name))[0] for name in names]
    dropped = mesh_files_to_drop(model, objects)
    for object_id in objects:
        model, settings = without_object(model, settings, object_id)
    for path in dropped:
        relationships = cut_out(r' <Relationship Target="%s"[^>]*/>\n' % re.escape(path), relationships, 'relationship of ' + path)
    object_count = len(re.findall(r'  <object id="\d+">', settings))
    changed = {MODEL: model, SETTINGS: settings, RELATIONSHIPS: relationships,
               CUT_INFORMATION: cut_information(project.text(CUT_INFORMATION), object_count),
               **changed_layer_ranges(project, model)}
    gone = {path.lstrip('/') for path in dropped}
    with zipfile.ZipFile(result, 'w', zipfile.ZIP_DEFLATED) as copy:
        for name in project.archive.namelist():
            if name not in gone:
                copy.writestr(name, changed[name].encode() if name in changed else project.archive.read(name), zipfile.ZIP_DEFLATED)
    print('took out', ', '.join(names), '| objects', object_count)


if __name__ == '__main__':
    main(*sys.argv[1:])
