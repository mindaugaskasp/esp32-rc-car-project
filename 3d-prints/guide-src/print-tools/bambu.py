# What the tools here share about a Bambu Studio project (.3mf): its files, its plate grid, and how a mesh is written in it.
# The text of the files is edited in place, so everything a tool does not touch stays byte for byte.
import math
import re
import struct
import zipfile

MODEL = '3D/3dmodel.model'
SETTINGS = 'Metadata/model_settings.config'
RELATIONSHIPS = '3D/_rels/3dmodel.model.rels'
CUT_INFORMATION = 'Metadata/cut_information.xml'
LAYER_RANGES = 'Metadata/layer_config_ranges.xml'       # other layer heights for part of an object's height

PLATE_SPACING_MM = 307.2        # from one plate to the next in the grid
BED_MM = 256
FORBIDDEN_IN_A_NAME = '<>:/\\|?*"'       # Bambu Studio shows an error for a plate named with one of these


class Project:
    def __init__(self, path):
        self.archive = zipfile.ZipFile(path)

    def text(self, name):
        return self.archive.read(name).decode()

    def save_copy(self, path, changed, added=None):
        """Writes the project to a new file, with changed texts in place of the old ones and added files at the end."""
        with zipfile.ZipFile(path, 'w', zipfile.ZIP_DEFLATED) as copy:
            for entry in self.archive.infolist():
                copy.writestr(entry, changed.get(entry.filename) or self.archive.read(entry.filename))
            for name, text in (added or {}).items():
                copy.writestr(name, text)


def stop_unless(condition, message):
    if not condition:
        raise SystemExit(message)


def grid_columns(plate_count):
    return math.ceil(math.sqrt(plate_count))


def grid_position(plate_number, columns):
    """Where a plate's corner lies, in mm."""
    row, column = divmod(plate_number - 1, columns)
    return column * PLATE_SPACING_MM, -row * PLATE_SPACING_MM


def plate_blocks(settings):
    return re.findall(r'  <plate>\n.*?  </plate>\n', settings, re.S)


def plate_number(block):
    return int(re.search(r'plater_id" value="(\d+)"', block)[1])


def plate_of_each_copy(plates):
    """(object id, copy) to the number of the plate it stands on."""
    plate_of = {}
    for block in plates:
        copies = re.findall(r'object_id" value="(\d+)"/>\s*<metadata key="instance_id" value="(\d+)"', block)
        for object_id, copy in copies:
            plate_of[object_id, int(copy)] = plate_number(block)
    return plate_of


def shifted(transform, shift):
    """A 3MF transform with its place moved by (x, y) mm."""
    numbers = transform.split()
    for index, step in zip((9, 10), shift):
        numbers[index] = '%g' % round(float(numbers[index]) + step, 4)
    return ' '.join(numbers)


def move_in_model(model, shift_of):
    """Moves every item. shift_of(object id, copy) gives its way in mm. Copies are counted in the file's order."""
    copies_seen = {}

    def moved_item(item):
        object_id, transform = item[1], item[2]
        copy = copies_seen.get(object_id, 0)
        copies_seen[object_id] = copy + 1
        return item[0].replace(transform, shifted(transform, shift_of(object_id, copy)))

    return re.sub(r'  <item objectid="(\d+)"[^>]*transform="([^"]+)"[^>]*/>\n', moved_item, model)


def move_in_assembly(settings, shift_of):
    def moved_item(item):
        object_id, copy, transform = item[1], int(item[2]), item[3]
        return item[0].replace(transform, shifted(transform, shift_of(object_id, copy)))

    return re.sub(r'<assemble_item object_id="(\d+)" instance_id="(\d+)" transform="([^"]+)"', moved_item, settings)


def way_between(plate, columns, new_plate, new_columns):
    old_x, old_y = grid_position(plate, columns)
    new_x, new_y = grid_position(new_plate, new_columns)
    return new_x - old_x, new_y - old_y


def object_block(settings, object_name):
    """The settings of the object with that name, with its line breaks."""
    pattern = r'  <object id="\d+">\n    <metadata key="name" value="%s"/>.*?</object>\n' % re.escape(object_name)
    found = re.search(pattern, settings, re.S)
    stop_unless(found, 'no object is named %r' % object_name)
    return found[0]


def object_and_part_id(block):
    return re.search(r'<object id="(\d+)"', block)[1], re.search(r'<part id="(\d+)"', block)[1]


def cut_information(old_text, object_count):
    """Bambu Studio counts the objects here from 1, whatever their ids are."""
    entry = ' <object id="%d">\n  <cut_id id="0" check_sum="1" connectors_cnt="0"/>\n </object>\n'
    without_objects = re.sub(r' <object id="\d+">.*?</object>\n', '', old_text, flags=re.S)
    entries = ''.join(entry % number for number in range(1, object_count + 1))
    return without_objects.replace('</objects>', entries + '</objects>')


def changed_layer_ranges(project, new_model):
    """{file: text} for the layer ranges after objects are gone, empty when the project has none. They count the objects from 1
    in the model's order, so every object behind a gone one moves up."""
    if LAYER_RANGES not in project.archive.namelist():
        return {}
    order_before, order_after = (re.findall(r'<item objectid="(\d+)"', model) for model in (project.text(MODEL), new_model))

    def renumbered(entry):
        object_id = order_before[int(entry[1]) - 1]
        if object_id not in order_after:
            return ''
        return entry[0].replace('id="%s"' % entry[1], 'id="%d"' % (order_after.index(object_id) + 1), 1)

    return {LAYER_RANGES: re.sub(r' <object id="(\d+)">.*?</object>\n', renumbered, project.text(LAYER_RANGES), flags=re.S)}


class BedMesh:
    """An STL that lies on the bed, as a print file stores it: points once each, measured from the middle of its box."""

    def __init__(self, stl_path):
        triangles = read_stl_rounded(stl_path)
        points = [point for triangle in triangles for point in triangle]
        self.low = [min(point[axis] for point in points) for axis in range(3)]
        self.high = [max(point[axis] for point in points) for axis in range(3)]
        stop_unless(abs(self.low[2]) < 0.01, '%s does not stand on z = 0: its lowest point is %s' % (stl_path, self.low))
        self.middle = [(low + high) / 2 for low, high in zip(self.low, self.high)]
        self.height_of_middle = self.middle[2] - self.low[2]
        self.size = [high - low for low, high in zip(self.low, self.high)]
        self.point_numbers = {}
        self.faces = []
        for triangle in triangles:
            face = [self.point_numbers.setdefault(point, len(self.point_numbers)) for point in triangle]
            if len(set(face)) == 3:
                self.faces.append(face)

    def xml(self):
        vertices = ''.join('<vertex x="%.4f" y="%.4f" z="%.4f"/>\n'
                           % tuple(value - middle for value, middle in zip(point, self.middle))
                           for point in self.point_numbers)
        triangles = ''.join('<triangle v1="%d" v2="%d" v3="%d"/>\n' % tuple(face) for face in self.faces)
        return '<vertices>\n' + vertices + '</vertices>\n<triangles>\n' + triangles + '</triangles>\n'


def read_stl_rounded(path):
    """Triangles of a binary STL, each corner rounded to the four decimals that a print file keeps."""
    data = open(path, 'rb').read()
    header, record, normal, corner = 84, 50, 12, 12       # bytes
    count = struct.unpack('<I', data[80:header])[0]
    triangles = []
    for index in range(count):
        first = header + record * index + normal
        corners = [struct.unpack('<3f', data[first + corner * k:first + corner * (k + 1)]) for k in range(3)]
        triangles.append([tuple(round(value, 4) for value in point) for point in corners])
    return triangles
