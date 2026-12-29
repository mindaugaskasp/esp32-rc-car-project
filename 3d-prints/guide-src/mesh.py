# Gathers every mesh the page can draw and packs it for the page: faces, corner normals and crease lines.
# Printed parts come from the print file, the base car's parts from its print file, bought parts and hardware from stl/.
# The packed result is kept in mesh.json and made again when a source changes. python3 mesh.py prints what it packed.
import base64
import hashlib
import json
import os

import numpy as np

import basecar
import printfile

HERE = os.path.dirname(os.path.abspath(__file__))
STL_FOLDER = os.path.join(HERE, 'stl')
CACHE = os.path.join(HERE, 'mesh.json')
CODE_THAT_SHAPES_MESHES = ('mesh.py', 'printfile.py', 'basecar.py', 'threemf.py')

NO_AREA_MM2 = 1e-9              # a triangle with less than twice this area is left out
WELD_PER_MM = 1000              # corners closer than a thousandth of a millimeter are one point
SMOOTH_WITHIN_DEGREES = 32      # faces meeting at a corner at less than this share its normal
CREASE_FROM_DEGREES = 28        # an edge whose faces meet at more than this is drawn as a line
POSITION_STEPS = 65000          # the mesh's longest side in 16-bit steps
NORMAL_STEPS = 127


def stl_names():
    return sorted(name[:-4] for name in os.listdir(STL_FOLDER) if name.endswith('.stl'))


def all_meshes():
    """Returns (faces, edge shapes) by mesh name. An edge shape is the full shape of a mesh whose faces are thinned."""
    faces = {name: printfile.read_stl(os.path.join(STL_FOLDER, name + '.stl')) for name in stl_names()}
    car_faces, edge_shapes = basecar.base_car_meshes()
    for source, meshes in (('the print file', printfile.printed_meshes()), ('the base car', car_faces)):
        for name, triangles in meshes.items():
            if name in faces:
                raise SystemExit('The mesh %r comes from %s, and stl/%s.stl or another source has it too. Remove one.'
                                 % (name, source, name))
            faces[name] = triangles
    return faces, edge_shapes


def sources_fingerprint():
    """Changes when an STL file, a print file or the code that shapes the meshes changes."""
    paths = [os.path.join(STL_FOLDER, name + '.stl') for name in stl_names()]
    paths += [printfile.PRINT_FILE, basecar.BASE_CAR_FILE]
    paths += [os.path.join(HERE, name) for name in CODE_THAT_SHAPES_MESHES]
    digest = hashlib.sha256()
    for path in paths:
        digest.update(os.path.basename(path).encode())
        digest.update(hashlib.sha256(open(path, 'rb').read()).digest())
    return digest.hexdigest()


def with_area(triangles):
    """Returns the triangles that have an area, their scaled normals and their unit normals."""
    normals = np.cross(triangles[:, 1] - triangles[:, 0], triangles[:, 2] - triangles[:, 0])
    lengths = np.linalg.norm(normals, axis=1)
    kept = lengths > NO_AREA_MM2
    return triangles[kept], normals[kept], normals[kept] / lengths[kept][:, None]


def welded(triangles):
    """The number of the point each corner belongs to, corners at one place sharing a point."""
    grid = np.round(triangles.reshape(-1, 3) * WELD_PER_MM).astype(np.int64)
    return np.unique(grid, axis=0, return_inverse=True)[1].reshape(-1)


def corner_normals(triangles, normals, unit_normals):
    """At each corner, the average of the faces around its point that lie within the smoothing angle of the corner's own face."""
    point_of_corner = welded(triangles)
    point_count = point_of_corner.max() + 1
    corners_by_point = np.argsort(point_of_corner, kind='stable')
    starts = np.searchsorted(point_of_corner[corners_by_point], np.arange(point_count + 1))
    smooth = np.cos(np.radians(SMOOTH_WITHIN_DEGREES))
    result = np.zeros((len(point_of_corner), 3))
    for point in range(point_count):
        corners = corners_by_point[starts[point]:starts[point + 1]]
        faces = corners // 3
        near = (unit_normals[faces] @ unit_normals[faces].T) > smooth
        summed = near @ normals[faces]
        lengths = np.linalg.norm(summed, axis=1)
        lengths[lengths == 0] = 1
        result[corners] = summed / lengths[:, None]
    return result


def sharp_edges(triangles):
    """The mesh's creases and open rims, as pairs of points."""
    triangles, _, unit_normals = with_area(triangles)
    point_of_corner = welded(triangles)
    faces_of_edge = {}
    for face, (first, second, third) in enumerate(point_of_corner.reshape(-1, 3)):
        for start, end in ((first, second), (second, third), (third, first)):
            faces_of_edge.setdefault((min(start, end), max(start, end)), []).append(face)
    points = np.zeros((point_of_corner.max() + 1, 3))
    points[point_of_corner] = triangles.reshape(-1, 3)
    crease = np.cos(np.radians(CREASE_FROM_DEGREES))
    sharp = [edge for edge, faces in faces_of_edge.items()
             if len(faces) != 2 or unit_normals[faces[0]] @ unit_normals[faces[1]] < crease]
    return np.array([points[list(edge)] for edge in sharp]).reshape(-1, 3)


def packed(triangles, edge_shape=None):
    """One mesh as the page reads it: 16-bit positions inside its bounding box, 8-bit normals, both as base64."""
    triangles, normals, unit_normals = with_area(triangles)
    corners = triangles.reshape(-1, 3)
    low, high = corners.min(0), corners.max(0)
    step = (high - low).max() / POSITION_STEPS

    def positions(points):
        return _base64(np.round((np.clip(points, low, high) - low) / step).astype('<u2'))

    # a thinned mesh has stray creases, so its lines come from the shape as it was before thinning
    lines = sharp_edges(triangles if edge_shape is None else edge_shape)
    return dict(
        lo=[round(float(value), 4) for value in low],
        hi=[round(float(value), 4) for value in high],
        s=float(step),
        n=len(triangles) * 3,
        p=positions(corners),
        m=_base64(np.round(corner_normals(triangles, normals, unit_normals) * NORMAL_STEPS).astype('i1')),
        k=len(lines),
        l=positions(lines),
    )


def _base64(numbers):
    return base64.b64encode(numbers.tobytes()).decode()


def pack_all():
    faces, edge_shapes = all_meshes()
    return {name: packed(faces[name], edge_shapes.get(name)) for name in sorted(faces)}


def meshes():
    """Every packed mesh by name, from mesh.json when its sources are unchanged."""
    fingerprint = sources_fingerprint()
    if os.path.exists(CACHE):
        cache = json.load(open(CACHE))
        if cache.get('made_from') == fingerprint:
            return cache['meshes']
    made = pack_all()
    json.dump(dict(made_from=fingerprint, meshes=made), open(CACHE, 'w'))
    return made


if __name__ == '__main__':
    for mesh_name, mesh in meshes().items():
        kilobytes = (len(mesh['p']) + len(mesh['m']) + len(mesh['l'])) // 1024
        print(mesh_name, mesh['lo'], mesh['hi'], mesh['n'] // 3, 'tri', mesh['k'] // 2, 'edges', kilobytes, 'KB')
