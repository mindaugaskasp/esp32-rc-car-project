# The base car's own parts as the guide draws them, read from its print file: gearbox halves, shock mount, frame, rear arms and hubs.
# Big parts are thinned for the page. The frame keeps its full shape as well, for its edge lines.
import os
from collections import namedtuple

import numpy as np

from printfile import rotation
from threemf import ThreeMF

HERE = os.path.dirname(os.path.abspath(__file__))
BASE_CAR_FILE = os.path.join(HERE, '..', '100kmh+3D+Printed+RC+Car+V3.3mf')

THIN_GRID_MM = 0.5      # points closer than this become one

# One object of the base car's print file, turned and moved into the axes the guide draws it in
Placed = namedtuple('Placed', 'plate object turns shift', defaults=([], (0, 0, 0)))

GEARBOX_BOTTOM = Placed(7, 'Gearbox.STEP', [('x', 90)], (0, 150.5, 12.5))
GEARBOX_TOP = Placed(7, 'Gearbox - Top.STEP', [('x', 90), ('y', 180)], (0, 150.5, 37.5))
SHOCK_MOUNT = Placed(4, 'Shock-Mount.STEP')
# the frame's halves overlap in the middle: the rear half's tongue lies on the front half's
FRAME_HALVES = [
    Placed(2, 'Frame-Front.STEP', [('x', -90), ('z', -90)], (0, 73, 0)),
    Placed(3, 'Frame-Rear.STEP', [('x', 90), ('z', 90)], (0, -44.5, -5)),
]
# drawn whole, in the axes they are stored in
AS_STORED = {
    'rx_arm_low': Placed(4, 'Rear-Bottom-Suspension-Arm.STEP'),
    'rx_arm_low_left': Placed(4, 'Rear-Bottom-Suspension-Arm LEft.STEP'),
    'rx_arm_up': Placed(4, 'Rear-Top-Suspension-Arm.STEP'),
    'rx_hub': Placed(1, 'Rear-Wheel-Hub.STEP'),
}


def as_stl_would(triangles):
    """Rounds to the 32-bit numbers of an STL file, which these meshes used to pass through on their way to the page."""
    return triangles.astype('<f4').astype(float)


def placed(base_car, part):
    stored = as_stl_would(base_car.triangles(base_car.object_id(part.plate, part.object)))
    return stored @ rotation(part.turns).T + np.array(part.shift, float)


def thinned(triangles, grid=THIN_GRID_MM):
    """Merges the points of each grid cell into their average and drops the triangles that collapse or double."""
    points = triangles.reshape(-1, 3)
    cells, cell_of_point = np.unique(np.round(points / grid).astype(np.int64), axis=0, return_inverse=True)
    cell_of_point = cell_of_point.ravel()
    points_in_cell = np.bincount(cell_of_point, minlength=len(cells)).astype(float)
    merged = np.zeros((len(cells), 3))
    for axis in range(3):
        merged[:, axis] = np.bincount(cell_of_point, weights=points[:, axis], minlength=len(cells)) / points_in_cell
    faces = cell_of_point.reshape(-1, 3)
    faces = faces[(faces[:, 0] != faces[:, 1]) & (faces[:, 1] != faces[:, 2]) & (faces[:, 0] != faces[:, 2])]
    faces = faces[np.unique(np.sort(faces, axis=1), axis=0, return_index=True)[1]]
    return as_stl_would(merged[faces])


def base_car_meshes():
    """Returns (faces, edge shapes): triangles by guide mesh name, and the full shape of each mesh whose faces are too thinned for edge lines."""
    base_car = ThreeMF(BASE_CAR_FILE)
    frame_halves = [placed(base_car, half) for half in FRAME_HALVES]
    faces = {
        'sx_gearbox': thinned(placed(base_car, GEARBOX_BOTTOM)),
        'rx_gearbox_top': thinned(placed(base_car, GEARBOX_TOP)),
        'rx_shock_mount': thinned(placed(base_car, SHOCK_MOUNT)),
        'frame': np.concatenate([thinned(half) for half in frame_halves]),
    }
    for name, part in AS_STORED.items():
        faces[name] = placed(base_car, part)
    edge_shapes = {'frame': as_stl_would(np.concatenate(frame_halves))}
    return faces, edge_shapes
