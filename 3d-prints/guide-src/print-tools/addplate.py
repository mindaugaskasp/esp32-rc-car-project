# Adds one new plate at the end of the print file. Its objects copy the print settings of an object already in the file.
# python3 addplate.py SOURCE.3mf RESULT.3mf "Plate name" "Object whose settings to copy" NAME:PART_ON_BED.stl:X:Y ...
#   X, Y: the middle of the object on the plate, in mm
#   EDGE=12     (environment) allows objects this close to the plate's edge, in mm, in place of 20
#   NESTED=1    (environment) allows one object inside another's box, once their gap was checked on the outlines
#   SET='sparse_infill_density=25% wall_loops=6'    (environment) print settings the new objects have instead
#   ONTO=3      (environment) puts the objects onto this plate, beside what stands there, in place of a new one. The name is then not used
import os
import re
import sys

from bambu import BED_MM
from bambu import CUT_INFORMATION
from bambu import FORBIDDEN_IN_A_NAME
from bambu import MODEL
from bambu import RELATIONSHIPS
from bambu import SETTINGS
from bambu import BedMesh
from bambu import Project
from bambu import cut_information
from bambu import grid_columns
from bambu import grid_position
from bambu import object_and_part_id
from bambu import object_block
from bambu import move_in_assembly
from bambu import move_in_model
from bambu import plate_blocks
from bambu import plate_of_each_copy
from bambu import stop_unless
from bambu import way_between

EDGE_MM = float(os.environ.get('EDGE', '20'))
BOXES_MAY_OVERLAP = os.environ.get('NESTED') == '1'
OWN_SETTINGS = dict(setting.split('=', 1) for setting in os.environ.get('SET', '').split())
ONTO_PLATE = int(os.environ.get('ONTO', '0'))
GAP_MM = 6

NO_MOVE = '1 0 0 0 1 0 0 0 1 0 0 0'
RELATIONSHIP_TYPE = 'http://schemas.microsoft.com/3dmanufacturing/2013/01/3dmodel'

# steps between the numbers of one new object and the next, as Bambu Studio leaves them
PRINT_ID_STEP = 11
ITEM_UUID_STEP = 0x20000


def highest(pattern, text, base=10):
    return max(int(number, base) for number in re.findall(pattern, text))


def with_line(text, mark, line, before_last=True):
    """Puts a line in front of the line that holds the mark."""
    at = text.rindex(mark) if before_last else text.index(mark)
    line_start = text.rindex('\n', 0, at) + 1
    return text[:line_start] + line + text[line_start:]


class Pattern:
    """The object whose settings the new ones copy, and the text that comes before a mesh in its file."""

    def __init__(self, project, model, settings, name):
        self.name = name
        self.block = object_block(settings, name)
        self.object_id, self.part_id = object_and_part_id(self.block)
        path = re.search(r'<component p:path="/(3D/Objects/object_\d+\.model)" objectid="%s"' % self.part_id, model)[1]
        mesh_text = project.text(path)
        self.mesh_header = mesh_text[:mesh_text.index('<object id="%s"' % self.part_id)]
        uuid = re.search(r'<part id="%s" subtype="normal_part" uuid="(\w{6})(\w\w)' % self.part_id, self.block)
        self.uuid_start, self.uuid_tag = uuid[1], uuid[2]


def free_uuid_tags(project, model, settings, pattern):
    """Two-digit tags that make every new UUID differ from those in the file."""
    mesh_texts = ''.join(project.text(name) for name in project.archive.namelist() if name.startswith('3D/Objects/'))
    for number in range(0xa0, 0xff):
        tag = '%02x' % number
        in_meshes = '00' + tag + '0000-81cb' in model + mesh_texts
        in_model = '000000' + tag + '-61cb' in model
        in_settings = 'uuid="' + pattern.uuid_start + tag in settings
        if not (in_meshes or in_model or in_settings):
            yield tag


def mesh_file(pattern, part_id, tag, mesh):
    return (pattern.mesh_header
            + '<object id="%d" p:UUID="00%s0000-81cb-4c03-9d28-80fed5dfa1dc" type="model">\n   <mesh>\n' % (part_id, tag)
            + mesh.xml()
            + '</mesh>\n  </object>\n </resources>\n <build/>\n</model>\n')


def model_object(object_id, part_id, file_number, tag):
    return ('  <object id="%d" p:UUID="000000%s-61cb-4c03-9d28-80fed5dfa1dc" type="model">\n'
            '   <components>\n'
            '    <component p:path="/3D/Objects/object_%d.model" objectid="%d"'
            ' p:UUID="00%s0000-b206-40ff-9872-83e8017abed1" transform="%s"/>\n'
            '   </components>\n'
            '  </object>\n' % (object_id, tag, file_number, part_id, tag, NO_MOVE))


def with_setting(block, key, value):
    """The object's settings with this one changed, or added after its name."""
    line = '<metadata key="%s" value="%s"/>' % (key, value)
    changed, count = re.subn(r'<metadata key="%s" value="[^"]*"/>' % re.escape(key), line, block)
    return changed if count else re.sub(r'(    <metadata key="name" value="[^"]*"/>\n)', r'\1    %s\n' % line, block, count=1)


def object_settings(pattern, name, object_id, part_id, source_id, tag, mesh):
    block = pattern.block.replace('id="%s"' % pattern.object_id, 'id="%d"' % object_id)
    block = block.replace('part id="%s"' % pattern.part_id, 'part id="%d"' % part_id)
    block = block.replace('value="%s"' % pattern.name, 'value="%s"' % name)
    block = re.sub(r'face_count="\d+"', 'face_count="%d"' % len(mesh.faces), block)
    block = re.sub(r'(source_object_id" value=")\d+', r'\g<1>%d' % source_id, block)
    block = re.sub(r'(source_offset_z" value=")[^"]+', r'\g<1>%g' % mesh.height_of_middle, block)
    for key, value in OWN_SETTINGS.items():
        block = with_setting(block, key, value)
    new_uuid = 'uuid="' + pattern.uuid_start + tag
    block = block.replace('uuid="' + pattern.uuid_start + pattern.uuid_tag, new_uuid)
    stop_unless(new_uuid in block and block.count('value="%s"' % name) == 2,
                'the settings of %r do not have the expected form' % pattern.name)
    return block


def plate_copy(object_id, print_id):
    return ('    <model_instance>\n'
            '      <metadata key="object_id" value="%d"/>\n'
            '      <metadata key="instance_id" value="0"/>\n'
            '      <metadata key="identify_id" value="%d"/>\n'
            '    </model_instance>\n' % (object_id, print_id))


def assembly_items(object_id, transform):
    return ('   <assemble_item object_id="%d" instance_id="0" transform="%s" offset="0 0 0" />\n'
            '   <assemble_item object_id="%d" volume_id="0" transform="%s" />\n'
            % (object_id, transform, object_id, NO_MOVE))


def check_places(boxes):
    """Boxes are (left, front, right, back) on the plate, in mm."""
    for index, box in enumerate(boxes):
        left, front, right, back = box
        stop_unless(min(left, front) > EDGE_MM and max(right, back) < BED_MM - EDGE_MM,
                    'an object is less than %g mm from the edge of the plate: %s' % (EDGE_MM, box))
        for other in boxes[index + 1:]:
            apart = (right + GAP_MM < other[0] or other[2] + GAP_MM < left
                     or back + GAP_MM < other[1] or other[3] + GAP_MM < front)
            stop_unless(apart or BOXES_MAY_OVERLAP, 'two objects are less than %g mm apart: %s %s' % (GAP_MM, box, other))


def check_name(plate_name, settings):
    stop_unless(not set(plate_name) & set(FORBIDDEN_IN_A_NAME), 'a plate name may not hold any of %s' % FORBIDDEN_IN_A_NAME)
    stop_unless(plate_name not in settings, 'the name %r is already in the file' % plate_name)


def with_new_plate(settings, old_plates, plate_number, plate_name, copies):
    plate_settings = re.search(r'(    <metadata key="locked".*?)    <model_instance>', old_plates[-1], re.S)[1]
    new_plate = ('  <plate>\n    <metadata key="plater_id" value="%d"/>\n    <metadata key="plater_name" value="%s"/>\n'
                 % (plate_number, plate_name) + plate_settings + copies + '  </plate>\n')
    after_plates = settings.rindex('</plate>') + len('</plate>\n')
    return settings[:after_plates] + new_plate + settings[after_plates:]


def with_copies_on(settings, plate_number, copies):
    block = plate_blocks(settings)[plate_number - 1]
    return settings.replace(block, block.replace('  </plate>\n', copies + '  </plate>\n'))


def main(source, result, plate_name, pattern_name, *parts):
    project = Project(source)
    model, settings, relationships = project.text(MODEL), project.text(SETTINGS), project.text(RELATIONSHIPS)
    old_plates = plate_blocks(settings)
    plate_number = ONTO_PLATE or len(old_plates) + 1
    plate_count = max(plate_number, len(old_plates))
    columns, old_columns = grid_columns(plate_count), grid_columns(len(old_plates))
    if columns != old_columns:      # Bambu Studio lays the plates out anew, so every object moves with its plate
        plate_of = plate_of_each_copy(old_plates)

        def shift_of(object_id, copy):
            plate = plate_of[object_id, copy]
            return way_between(plate, old_columns, plate, columns)

        model, settings = move_in_model(model, shift_of), move_in_assembly(settings, shift_of)
    if not ONTO_PLATE:
        check_name(plate_name, settings)
    plate_x, plate_y = grid_position(plate_number, columns)
    pattern = Pattern(project, model, settings, pattern_name)
    tags = free_uuid_tags(project, model, settings, pattern)

    last_object_id = highest(r'<object id="(\d+)"', model)
    last_file_number = highest(r'object_(\d+)\.model', relationships)
    last_relationship = highest(r'Id="rel-(\d+)"', relationships)
    last_item_uuid = highest(r'<item objectid="\d+" p:UUID="(\w{8})', model, base=16)
    last_print_id = highest(r'identify_id" value="(\d+)"', settings)
    last_source_id = highest(r'source_object_id" value="(\d+)"', settings)

    new_files, copies, boxes = {}, '', []
    for number, part in enumerate(parts, 1):
        name, stl_path, x, y = part.split(':')
        x, y = float(x), float(y)
        mesh = BedMesh(stl_path)
        half_width, half_depth = mesh.size[0] / 2, mesh.size[1] / 2
        boxes.append((x - half_width, y - half_depth, x + half_width, y + half_depth))
        part_id = last_object_id + 2 * number - 1
        object_id = part_id + 1
        file_number = last_file_number + number
        tag = next(tags)
        place = round(plate_x + x, 4), round(plate_y + y, 4), round(mesh.height_of_middle, 4)
        transform = '1 0 0 0 1 0 0 0 1 %g %g %g' % place

        new_files['3D/Objects/object_%d.model' % file_number] = mesh_file(pattern, part_id, tag, mesh)
        model = with_line(model, '</resources>', model_object(object_id, part_id, file_number, tag))
        model = with_line(model, '</build>',
                          '  <item objectid="%d" p:UUID="%08x-b1ec-4553-aec9-835e5b724bb4" transform="%s" printable="1"/>\n'
                          % (object_id, last_item_uuid + ITEM_UUID_STEP * number, transform))
        block = object_settings(pattern, name, object_id, part_id, last_source_id + number, tag, mesh)
        settings = with_line(settings, '<plate>', block, before_last=False)
        settings = with_line(settings, '</assemble>', assembly_items(object_id, transform))
        relationships = with_line(relationships, '</Relationships>',
                                  ' <Relationship Target="/3D/Objects/object_%d.model" Id="rel-%d" Type="%s"/>\n'
                                  % (file_number, last_relationship + number, RELATIONSHIP_TYPE))
        copies += plate_copy(object_id, last_print_id + PRINT_ID_STEP * number)
        print('added', name, len(mesh.faces), 'faces at', transform, 'size', [round(side, 1) for side in mesh.size])
    check_places(boxes)

    if ONTO_PLATE:
        settings = with_copies_on(settings, plate_number, copies)
    else:
        settings = with_new_plate(settings, old_plates, plate_number, plate_name, copies)
    object_count = len(re.findall(r'  <object id="\d+">', settings))
    changed = {
        MODEL: model,
        SETTINGS: settings,
        RELATIONSHIPS: relationships,
        CUT_INFORMATION: cut_information(project.text(CUT_INFORMATION), object_count),
    }
    project.save_copy(result, changed, new_files)
    print('plate', plate_number, plate_name, '| objects', object_count, '| plates', settings.count('<plate>'))


if __name__ == '__main__':
    main(*sys.argv[1:])
