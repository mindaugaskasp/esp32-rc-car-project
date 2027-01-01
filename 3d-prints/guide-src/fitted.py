# Keeps every screw, insert, nut and washer in the pictures once a step has fitted it: from then on it belongs to the part
# it sits in, and every later step that shows the part shows it too, also where the part lies elsewhere or moves.
from collections import Counter
from collections import namedtuple

import numpy as np

import hardware
import holders
from geometry import axes_with_z_along
from surroundings import pieces_of_step

SAME_PLACE_MM = 2.5
NEIGHBOR_MM = 32
HARDWARE_MESHES = ('i_', 's_', 'n_', 'w_')
AIDS = ('x_', 'line_', 'label_')
HANGING = '_hung'               # keys of screws that only hang ready in a part: the step that tightens them names them anew
MOVES_WITH_ITS_PART = ('ex', 'tk', 'sw', 'mv', 'sg', 'sp')

# kind: its mesh · holder: the mesh of the part it sits in · point, turn: its place in that part's axes
# on_page: where it was fitted · in_every: every copy of the part that the step drew got one there
# chapter, step: the numbers of the step that fitted it
Fitted = namedtuple('Fitted', 'kind holder point turn on_page in_every chapter step')


def _is_near(one, other):
    return np.linalg.norm(one - other) < SAME_PLACE_MM


def _origin_of(scene, a_step):
    return np.array(a_step.get('at') or scene['at'], float)


def _on_page(fitted, piece, origin):
    return holders.turn_of(piece) @ fitted.point + piece['t'] + origin


def _drawn_hardware(a_step, pieces, origin):
    """(kind, place on the page) of all the hardware that the step draws by itself."""
    keys = list(a_step['hw']) + list(a_step['old']) + a_step.get('rides', {}).get('keys', [])
    return ([(hardware.HARDWARE[key]['typ'], np.array(place, float) + origin) for key in keys for place in hardware.HARDWARE[key]['pos']]
            + [(piece['m'], np.array(piece['t'], float) + origin) for piece in pieces if piece['m'].startswith(HARDWARE_MESHES)])


def _is_drawn(kind, point, drawn):
    return any(kind == other and _is_near(point, place) for other, place in drawn)


def _can_hold(piece):
    return not piece['m'].startswith(HARDWARE_MESHES + AIDS) and not piece.get('tool')


def _piece_of(fitted, piece):
    """The hardware as a drawn piece that goes where its part goes."""
    turn = holders.turn_of(piece)
    return dict(
        {name: piece[name] for name in MOVES_WITH_ITS_PART if piece.get(name)},
        m=fitted.kind, c=hardware.COLOR[fitted.kind],
        t=(turn @ fitted.point + piece['t']).round(3).tolist(), r=(turn @ fitted.turn).round(6).tolist())


def _belongs_in(fitted, piece, origin):
    return piece['m'] == fitted.holder and (fitted.in_every or _is_near(_on_page(fitted, piece, origin), fitted.on_page))


def _places_filled(a_step):
    """(key, place) of every piece of hardware that the step fits for good."""
    if a_step.get('overview'):
        return []
    keys = a_step['hw'] + a_step.get('rides', {}).get('keys', [])
    return [(key, place) for key in keys if not key.endswith(HANGING) for place in hardware.HARDWARE[key]['pos']]


def _with_its_neighbor(point, found):
    """A washer under a head, or a nut on a flat face, touches no wall: it goes with the nearest piece that does."""
    near = [(np.linalg.norm(point - other), holder) for other, holder in found if holder]
    distance, holder = min(near, key=lambda pair: pair[0], default=(NEIGHBOR_MM, None))
    return holder if distance < NEIGHBOR_MM else None


def _holder(pieces, point, can_hold, chapter_of, chapter, shapes):
    """The part a piece of hardware sits in: first one that this chapter brings to the car, then one that never comes onto
    the car, as another bumper, and last one that was on the car already."""
    length = hardware.LENGTH_MM[pieces['typ']]
    by_turn = ([], [], [])
    for pair in can_hold:
        fits_it = chapter_of.get(pair[0]['m'])
        by_turn[1 if fits_it is None else 2 if fits_it < chapter else 0].append(pair)
    groups = iter(by_turn)
    return next(filter(None, (holders.holder_of(point, pieces['dir'], length, group, shapes) for group in groups)), None)


def _fitted_by(a_step, chapter, number, origin, around, shapes, car):
    """What the step fits, each with the part it sits in. around: (piece, origin) of every piece the step draws."""
    can_hold = [(piece, its_origin) for piece, its_origin in around if _can_hold(piece)]
    chapter_of = {piece['m']: piece['sec'] for piece in car}
    copies_on_car = Counter(piece['m'] for piece in car)
    filled = [(hardware.HARDWARE[key], np.array(place, float) + origin) for key, place in _places_filled(a_step)]
    found = [(point, _holder(pieces, point, can_hold, chapter_of, chapter, shapes)) for pieces, point in filled]
    new = []
    for (pieces, point), (_, holder) in zip(filled, found):
        holder = holder or _with_its_neighbor(point, found)
        if holder:
            turn = holders.turn_of(holder[0]).T @ np.array(axes_with_z_along(pieces['dir']), float)
            new.append(Fitted(pieces['typ'], holder[0]['m'], holders.in_part(*holder, point), turn, point, False, chapter, number))
    return [one._replace(in_every=_is_in_every_copy(one, new, can_hold, copies_on_car)) for one in new]


def _is_in_every_copy(one, new, around, copies_on_car):
    copies = [pair for pair in around if pair[0]['m'] == one.holder]
    places = [(other.kind, other.on_page) for other in new]
    return len(copies) >= copies_on_car[one.holder] and all(_is_drawn(one.kind, _on_page(one, *copy), places) for copy in copies)


def _fill_the_same_hole(one, other):
    if (one.kind, one.holder, one.in_every) != (other.kind, other.holder, other.in_every):
        return False
    return _is_near(one.point, other.point) and (one.in_every or _is_near(one.on_page, other.on_page))


def _without_doubles(all_fitted):
    """Of those that fill the same hole only the first, as the copies of a part each bring their own."""
    kept = []
    for one in all_fitted:
        if not any(_fill_the_same_hole(one, other) for other in kept):
            kept.append(one)
    return kept


def _still_in(chapter, step, by_chapter):
    """What is fitted when a step begins. A chapter that fills a part's holes itself starts with a new one of it, as each
    bumper does with its adapter: what other chapters put into that part does not count there."""
    earlier = [one for fitted in by_chapter[:chapter] for one in fitted]
    made_anew = {one.holder for one in by_chapter[chapter] if any(_fill_the_same_hole(one, other) for other in earlier)}
    return ([one for one in _without_doubles(earlier) if one.holder not in made_anew]
            + [one for one in by_chapter[chapter] if one.step < step])


def _kept_in(a_step, origin, pieces, all_fitted):
    """What earlier steps fitted into the pieces of this one, where it does not draw it by itself."""
    drawn = _drawn_hardware(a_step, pieces, origin)
    return [_piece_of(one, piece) for one in all_fitted for piece in pieces
            if _belongs_in(one, piece, origin) and not piece['g'] and not _is_drawn(one.kind, _on_page(one, piece, origin), drawn)]


def _all_fitted(scenes, car, shapes):
    """What each chapter fits, step by step."""
    by_chapter = []
    for chapter, scene in enumerate(scenes.values()):
        fitted = []
        for number, a_step in enumerate(scene['steps']):
            origin = _origin_of(scene, a_step)
            around = ([(piece, origin) for piece in pieces_of_step(scene, number)]
                      + [(car[place], np.zeros(3)) for place in a_step['around'] if place < len(car)])
            fitted += _fitted_by(a_step, chapter, number, origin, around, shapes, car)
        by_chapter.append(_without_doubles(fitted))
    return by_chapter


def keep_fitted(scenes, car, shapes):
    """Gives each step the hardware that stays from earlier ones (kept). The steps know what is around them. Returns the
    hardware on the finished car: sec and step are the numbers of the chapter and the step that fit it, on the number of
    its part in car."""
    by_chapter = _all_fitted(scenes, car, shapes)
    for chapter, scene in enumerate(scenes.values()):
        for number, a_step in enumerate(scene['steps']):
            all_fitted = _still_in(chapter, number, by_chapter)
            a_step['kept'] = _kept_in(a_step, _origin_of(scene, a_step), pieces_of_step(scene, number), all_fitted)
    return [dict(_piece_of(one, piece), sec=one.chapter, step=one.step, on=number)
            for one in _without_doubles([one for fitted in by_chapter for one in fitted])
            for number, piece in enumerate(car) if _belongs_in(one, piece, np.zeros(3))]
