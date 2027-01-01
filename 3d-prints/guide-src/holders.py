# Finds the part that a screw, insert, nut or washer sits in, from the shapes: the part whose plastic or metal is around it.
import numpy as np

from geometry import axes_with_z_along

HEIGHTS, ANGLES = 9, 12
AROUND_MM = 6.5                 # how far from its middle line a piece of hardware looks for the part
LEAST_SHARE = .2                # of the directions it looks in


def turn_of(piece):
    return np.array(piece.get('r') or np.eye(3), float)


def in_part(piece, origin, point):
    """A point of the page in the piece's own axes."""
    return turn_of(piece).T @ (np.array(point, float) - piece['t'] - origin)


def _rays(length):
    heights = np.linspace(.08, .92, HEIGHTS) * length
    angles = np.arange(ANGLES) * 2 * np.pi / ANGLES
    starts = np.array([(0, 0, height) for height in heights for _ in angles])
    ways = np.array([(np.cos(angle), np.sin(angle), 0) for _ in heights for angle in angles])
    return starts, ways


def _share_hit(triangles, length):
    """The share of the rays that meet the triangles close by. The hardware stands at 0 and points along z."""
    low, high = triangles.min(1), triangles.max(1)
    near = ((low < (AROUND_MM, AROUND_MM, length)) & (high > (-AROUND_MM, -AROUND_MM, 0))).all(1)
    first, second, third = np.moveaxis(triangles[near], 1, 0)
    if not len(first):
        return 0
    one, other = second - first, third - first
    hits = 0
    for start, way in zip(*_rays(length)):
        across = np.cross(way, other)
        size = np.einsum('ij,ij->i', one, across)
        flat = np.abs(size) < 1e-9
        size = np.where(flat, 1, size)
        from_first = start - first
        along_one = np.einsum('ij,ij->i', from_first, across) / size
        turned = np.cross(from_first, one)
        along_other = turned @ way / size
        distance = np.einsum('ij,ij->i', other, turned) / size
        inside = (along_one >= 0) & (along_other >= 0) & (along_one + along_other <= 1) & ~flat
        hits += bool((inside & (distance > 0) & (distance < AROUND_MM)).any())
    return hits / (HEIGHTS * ANGLES)


def holder_of(point, direction, length, pieces, shapes):
    """The piece that is around the hardware the most, or None. pieces: (piece, origin). shapes: triangles by mesh name."""
    own_axes = np.array(axes_with_z_along(direction), float)
    shares = []
    for piece, origin in pieces:
        corners = shapes[piece['m']] @ turn_of(piece).T + np.array(piece['t'], float) + origin - point
        shares.append(_share_hit(corners @ own_axes, length))
    best = int(np.argmax(shares)) if shares else None
    return pieces[best] if shares and shares[best] >= LEAST_SHARE else None
