# The Wiring page: each part's wires, and the wiring diagram of ../../docs/ with that part's wires lit.
# wiring.json lists the wires. A wire's "pin" is a constant of the firmware's pin map, read here, so the page shows the pins the firmware uses.
# In a diagram, data-part names the parts, by their ids in wiring.json, that a group of shapes belongs to. The first is the one a press on it picks.
# data-pick names the part that a press on an always lit shape picks.
import json
import os
import re

import markup

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.join(HERE, '..', '..')
PIN_MAPS = os.path.join(REPO, 'src', 'config', 'controller')
DIAGRAMS = os.path.join(REPO, 'docs')
DIAGRAM_SCOPE = '.wiring-diagram'

PIN_CONSTANT = re.compile(r'constexpr int (\w+_PIN) = (\d+);')
STYLE_RULE = re.compile(r'([^{}]+)\{([^{}]*)\}')


def _read(*path):
    with open(os.path.join(*path)) as file:
        return file.read()


def _all_wiring():
    return json.loads(_read(HERE, 'wiring.json'))


def pins_of(guide_key):
    """The firmware's pins by the names of their constants, as GPIO and the number."""
    pin_map = _read(PIN_MAPS, _all_wiring()[guide_key]['pins'])
    return {name: 'GPIO%s' % number for name, number in PIN_CONSTANT.findall(pin_map)}


def _with_pins(guide_key, wiring):
    """The parts with each wire's far end by name."""
    pins = pins_of(guide_key)
    parts = []
    for part in wiring['parts']:
        wires = [dict(wire, at=pins[wire['pin']] if 'pin' in wire else wire.get('at', '')) for wire in part['wires']]
        parts.append(dict(part, wires=wires))
    return parts


def _check_diagram(name, diagram, parts):
    """Every part stands in the diagram with its pins, unless it is optional."""
    for part in parts:
        groups = ' '.join(re.findall(r'<g data-part="(?:[^"]* )?%s(?: [^"]*)?">(.*?)</g>' % re.escape(part['id']), diagram, re.S))
        assert groups or part.get('optional'), (name, 'does not show', part['id'])
        for wire in part['wires']:
            assert 'pin' not in wire or '>%s<' % wire['at'] in groups, (name, part['id'], 'lacks', wire['at'])


def _scoped_diagram(name):
    """The diagram as SVG for the page. Its style rules reach only itself."""
    diagram = _read(DIAGRAMS, name)

    def scoped(rule):
        selectors = ', '.join('%s %s' % (DIAGRAM_SCOPE, selector.strip()) for selector in rule.group(1).split(','))
        return '%s{%s}' % (selectors, rule.group(2))

    return re.sub(r'<style>(.*?)</style>', lambda style: '<style>%s</style>' % STYLE_RULE.sub(scoped, style.group(1)),
                  diagram, flags=re.S)


def page_of(guide_key, name, is_shown):
    wiring = _all_wiring()[guide_key]
    parts = _with_pins(guide_key, wiring)
    diagram = _scoped_diagram(wiring['diagram'])
    _check_diagram(wiring['diagram'], diagram, parts)
    return markup.wiring(guide_key, name, wiring['intro'], parts, diagram, is_shown)
