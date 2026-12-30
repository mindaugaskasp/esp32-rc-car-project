# Builds the site's two pages from the files in this folder and ../../parts.txt: ../assembly-guide.html, the car's guide,
# and ../remote-assembly-guide.html, the remote's. Both have the same menu and the same Parts List.
# python3 build.py   (plain python3, not -I: the files here import each other. Needs numpy)
import os

import bought
import car_guide
import guides
import markup
import remote_guide

HERE = os.path.dirname(os.path.abspath(__file__))
TEMPLATE = os.path.join(HERE, 'template.html')
PARTS_LIST = os.path.join(HERE, 'parts.html')
APP = os.path.join(HERE, 'app.js')
PAGES = {guides.CAR: 'assembly-guide.html', guides.REMOTE: 'remote-assembly-guide.html'}


def text_of(path):
    with open(path) as file:
        return file.read()


def parts_list(contents, seen_from):
    """The Parts List of both guides. contents: what each guide's own file read, by guide."""
    rows = {marker: guides.rows_seen_from(value, guide, content.scenes, seen_from)
            for guide, content in contents.items() for marker, value in content.parts.items()}
    return markup.fill(text_of(PARTS_LIST), dict(rows, CURRENCY=bought.currency()))


def page_of(guide, contents):
    content = contents[guide]
    return markup.fill(text_of(TEMPLATE), dict(
        TITLE=content.title,
        **guides.for_template(guide),
        THING=content.thing,
        PAGES=content.pages + '\n\n' + parts_list(contents, guide),
        PRINT=content.printed,
        APP=text_of(APP),
        DATA=markup.data_json(content.data)))


def build():
    contents = {guides.CAR: car_guide.read(), guides.REMOTE: remote_guide.read_guide()}
    for guide, name in PAGES.items():
        page = page_of(guide, contents)
        with open(os.path.join(HERE, '..', name), 'w') as file:
            file.write(page)
        print(name, len(page) // 1024, 'KB', sum(len(scene['steps']) for scene in contents[guide].scenes.values()), 'steps')


if __name__ == '__main__':
    build()
