# The two guides of the site, and how they lead to each other: the page that asks "Car or remote?", the menu, and the pages both have.
import base64
import os
from collections import namedtuple

import markup
import wiring

PICTURES = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'pictures')

# address: where the site serves it. The car's guide is the site's front page
Guide = namedtuple('Guide', 'key name address picture what')

CAR = Guide('car', 'Car', './', 'car.webp', 'The four-wheel-drive car.')
REMOTE = Guide('remote', 'Remote', 'remote-assembly-guide.html', 'remote.webp', 'The handheld remote that drives it.')
GUIDES = (CAR, REMOTE)


def address_of(guide, page, seen_from):
    """The address of a page, named by its id, of one guide as a link in the other or in itself."""
    return ('' if guide is seen_from else guide.address) + '#' + page


def cards(seen_from):
    return markup.rows(markup.guide_card(address_of(guide, 'guide', seen_from), _picture_data(guide.picture), guide.name, guide.what)
                       for guide in GUIDES)


def switch(seen_from):
    """One link for each guide, the open one marked."""
    return markup.rows(markup.guide_link(address_of(guide, 'guide', seen_from), guide.name, guide is seen_from) for guide in GUIDES)


def rows_seen_from(rows, guide, chapters, seen_from):
    """Table rows of one guide for a page of the other: their links to its chapters lead to its page."""
    for chapter in chapters:
        rows = rows.replace('href="#%s"' % chapter, 'href="%s"' % address_of(guide, chapter, seen_from))
    return rows


def wiring_of_both(seen_from):
    return markup.rows(wiring.page_of(guide.key, guide.name, guide is seen_from) for guide in GUIDES)


def for_template(seen_from):
    return dict(
        GUIDE_CARDS=cards(seen_from),
        GUIDE_SWITCH=switch(seen_from),
        ACCESSORIES=address_of(CAR, 'acc', seen_from),
        WIRING=wiring_of_both(seen_from))


def _picture_data(name):
    with open(os.path.join(PICTURES, name), 'rb') as file:
        return 'data:image/webp;base64,' + base64.b64encode(file.read()).decode()
