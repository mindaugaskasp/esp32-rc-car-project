# Reads a Bambu Studio project (.3mf): its plates, the objects on each plate and their meshes.
# A 3MF is a zip: 3D/3dmodel.model lists each object's mesh files, Metadata/model_settings.config names objects and plates.
import os
import re
import zipfile
from collections import namedtuple

import numpy as np

Plate = namedtuple('Plate', 'number name objects')      # objects: (object id, object name) in the file's order
Component = namedtuple('Component', 'path mesh_id transform')

MODEL_INDEX = '3D/3dmodel.model'
SETTINGS = 'Metadata/model_settings.config'
NO_MOVE = '1 0 0 0 1 0 0 0 1 0 0 0'


class ThreeMF:
    def __init__(self, path):
        self.name = os.path.basename(path)
        self.archive = zipfile.ZipFile(path)
        self._stop_if_it_names_its_owner()
        self.components = self._read_components()
        self.object_names = self._read_object_names()
        self.plates = self._read_plates()

    def _stop_if_it_names_its_owner(self):
        """Bambu Studio writes the account number of whoever saves a project into it, and the print files are public."""
        account_number = re.search(r'name="DesignerUserId">([^<]+)<', self.archive.read(MODEL_INDEX).decode())
        assert not account_number, '%s holds a Bambu account number: run print-tools/anonymize.py on it' % self.name

    def _read_components(self):
        index = self.archive.read(MODEL_INDEX).decode()
        components = {}
        for object_id, body in re.findall(r'<object id="(\d+)"[^>]*>(.*?)</object>', index, re.S):
            components[object_id] = [
                Component(path.lstrip('/'), mesh_id, _attribute(rest, 'transform') or NO_MOVE)
                for path, mesh_id, rest in re.findall(r'<component p:path="([^"]+)" objectid="(\d+)"([^>]*)>', body)
            ]
        return components

    def _read_object_names(self):
        settings = self.archive.read(SETTINGS).decode()
        named = re.findall(r'<object id="(\d+)">\s*<metadata key="name" value="([^"]*)"', settings)
        return dict(named)

    def _read_plates(self):
        settings = self.archive.read(SETTINGS).decode()
        plates = []
        for body in re.findall(r'<plate>(.*?)</plate>', settings, re.S):
            number = int(_metadata(body, 'plater_id'))
            # an object with several copies on the plate is listed once for each copy
            object_ids = dict.fromkeys(re.findall(r'<metadata key="object_id" value="(\d+)"', body))
            objects = [(object_id, self.object_names[object_id]) for object_id in object_ids]
            plates.append(Plate(number, _metadata(body, 'plater_name'), objects))
        return plates

    def plate(self, number):
        for plate in self.plates:
            if plate.number == number:
                return plate
        raise SystemExit('%s has no plate %d (it has %d plates)' % (self.name, number, len(self.plates)))

    def object_id(self, plate_number, object_name):
        """The object of that name on that plate. Several objects of one name must be copies of one mesh."""
        plate = self.plate(plate_number)
        found = [object_id for object_id, name in plate.objects if name == object_name]
        if not found:
            names = ', '.join(repr(name) for _, name in plate.objects)
            raise SystemExit('%s: plate %d holds no object named %r. It holds: %s.\n'
                             'If the object moved or got a new name, correct its row (printfile.py).'
                             % (self.name, plate_number, object_name, names))
        if len({tuple(self.components[object_id]) for object_id in found}) > 1:
            raise SystemExit('%s: plate %d holds different objects that are all named %r'
                             % (self.name, plate_number, object_name))
        return found[0]

    def triangles(self, object_id):
        """The object's triangles (n, 3, 3) in its stored axes, in the file's order."""
        meshes = [self._read_mesh(component) for component in self.components[object_id]]
        return np.concatenate([points[faces] for points, faces in meshes])

    def shells(self, object_id):
        """The object's separate closed pieces, each as triangles (n, 3, 3) in the object's stored axes."""
        pieces = []
        for component in self.components[object_id]:
            points, faces = self._read_mesh(component)
            pieces += [points[piece_faces] for piece_faces in _connected(faces, len(points))]
        return pieces

    def _read_mesh(self, component):
        text = self.archive.read(component.path).decode()
        body = re.search(r'<object id="%s"[^>]*>(.*?)</object>' % component.mesh_id, text, re.S).group(1)
        points = np.array(re.findall(r'<vertex x="([^"]+)" y="([^"]+)" z="([^"]+)"', body), float)
        faces = np.array(re.findall(r'<triangle v1="(\d+)" v2="(\d+)" v3="(\d+)"', body), int)
        # a 3MF transform is four rows of three: a point is a row vector times the first three, plus the fourth
        matrix = np.array(component.transform.split(), float).reshape(4, 3)
        return points @ matrix[:3] + matrix[3], faces


def _attribute(text, name):
    found = re.search(r'%s="([^"]*)"' % name, text)
    return found.group(1) if found else None


def _metadata(text, key):
    return re.search(r'<metadata key="%s" value="([^"]*)"' % key, text).group(1)


def _connected(faces, point_count):
    """Splits faces into groups that share points, in the order each group first appears."""
    parent = list(range(point_count))

    def root(point):
        while parent[point] != point:
            parent[point] = parent[parent[point]]
            point = parent[point]
        return point

    for first, second, third in faces.tolist():
        lowest = min(root(first), root(second), root(third))
        for point in (first, second, third):
            parent[root(point)] = lowest
    face_roots = np.array([root(point) for point in faces[:, 0].tolist()])
    return [faces[face_roots == group] for group in dict.fromkeys(face_roots.tolist())]
