# Replaces one named object's mesh with a newly exported one of the same height. Its place, its settings and every other object stay.
# python3 swapmesh.py SOURCE.3mf RESULT.3mf PART_ON_BED.stl "Object name"
import re
import sys

from bambu import MODEL
from bambu import SETTINGS
from bambu import BedMesh
from bambu import Project
from bambu import object_and_part_id
from bambu import object_block
from bambu import stop_unless


def mesh_file_of(model, object_id, part_id):
    pattern = (r'<object id="%s"[^>]*>\s*<components>\s*<component p:path="/(3D/Objects/object_\d+\.model)" objectid="%s"'
               % (object_id, part_id))
    return re.search(pattern, model)[1]


def item_transform(model, object_id):
    return re.search(r'<item objectid="%s"[^>]*transform="([^"]+)"' % object_id, model)[1].split()


def main(source, result, stl_path, object_name):
    project = Project(source)
    settings, model = project.text(SETTINGS), project.text(MODEL)
    block = object_block(settings, object_name)
    object_id, part_id = object_and_part_id(block)
    mesh_file = mesh_file_of(model, object_id, part_id)
    old_text = project.text(mesh_file)
    stop_unless(old_text.count('<object ') == 1, '%s holds more than one mesh' % mesh_file)

    mesh = BedMesh(stl_path)
    transform = item_transform(model, object_id)
    # the item's place is that of the mesh's middle, so it stays right only at the same height
    stop_unless(abs(float(transform[11]) - mesh.height_of_middle) < 1e-6,
                'the new mesh has another height: its middle is at %s mm, the old one at %s'
                % (mesh.height_of_middle, transform[11]))

    new_text = old_text[:old_text.index('<vertices>')] + mesh.xml() + old_text[old_text.index('</mesh>'):]
    face_count = 'face_count="%d"' % len(mesh.faces)
    new_block, replaced = re.subn(r'face_count="\d+"', face_count, block)
    stop_unless(replaced == 2, 'the settings of %r have %d face counts, not 2' % (object_name, replaced))
    project.save_copy(result, {mesh_file: new_text, SETTINGS: settings.replace(block, new_block)})
    print('swapped', object_name, '| faces', len(mesh.faces), '| size', [round(side, 2) for side in mesh.size],
          '| placed at', transform[9:])


if __name__ == '__main__':
    main(*sys.argv[1:5])
