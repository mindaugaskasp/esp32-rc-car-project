# The pieces of the finished build that the page draws around a step: what earlier chapters have fitted, without the pieces
# that the step draws by itself.
import numpy as np

SAME_PLACE_MM = .5


def _stands_with(piece, drawn, origin):
    return any(np.linalg.norm(np.subtract(piece['t'], origin) - other['t']) < SAME_PLACE_MM for other in drawn)


def _without_the_drawn(build, pieces, origin):
    """Where the step draws a piece in its place, only that one goes, and its twins stay. Where it draws the piece
    elsewhere, as at the table, all of them go."""
    drawn = {}
    for piece in pieces:
        drawn.setdefault(piece['m'], []).append(piece)
    in_place = {number for number, piece in enumerate(build) if _stands_with(piece, drawn.get(piece['m'], ()), origin)}
    meshes_in_place = {build[number]['m'] for number in in_place}
    return [number for number, piece in enumerate(build)
            if number not in in_place and (piece['m'] not in drawn or piece['m'] in meshes_in_place)]


def pieces_of_step(scene, number):
    return [piece for piece in scene['parts'] if piece['steps'] is None or number in piece['steps']]


def _in_place(build, pieces, origin):
    return {place for place, piece in enumerate(build)
            if _stands_with(piece, [other for other in pieces if other['m'] == piece['m']], origin)}


def _comes_in(piece):
    return any(piece['ex']) or bool(piece.get('sw')) or bool((piece.get('tk') or {}).get('d'))


def _fitted_by(build, scene, number):
    """The pieces that the step leaves in their place on the finished build. What a later step of the chapter brings in was
    only shown before, as in a step that prints it."""
    a_step = scene['steps'][number]
    if a_step.get('overview') or a_step.get('alone') or a_step.get('at'):
        return set()
    later_steps = range(number + 1, len(scene['steps']))
    still_to_come = [piece for later in later_steps for piece in pieces_of_step(scene, later) if _comes_in(piece)]
    solid = [piece for piece in pieces_of_step(scene, number) if not piece['g']]
    return _in_place(build, solid, scene['at']) - _in_place(build, still_to_come, scene['at'])


def around_step(build, fitted, scene, number):
    """The numbers in build of the pieces around a step. fitted: of those that earlier steps have fitted."""
    a_step = scene['steps'][number]
    if a_step.get('alone'):
        return []
    left_out = set(scene['hide']) | set(a_step.get('hide') or ())
    there = _without_the_drawn(build, pieces_of_step(scene, number), a_step.get('at') or scene['at'])
    return [place for place in there if place in fitted and build[place]['m'] not in left_out]


def add_surroundings(scenes, build):
    """Gives each step the numbers of the pieces around it. build: pieces, with the number of the chapter that fits them (sec)."""
    for chapter, scene in enumerate(scenes.values()):
        fitted = {place for place, piece in enumerate(build) if piece.get('sec', chapter) < chapter}
        own = {place for place, piece in enumerate(build) if piece.get('sec') == chapter}
        for number, a_step in enumerate(scene['steps']):
            a_step['around'] = around_step(build, fitted, scene, number)
            fitted |= own & _fitted_by(build, scene, number)
