# Renames objects (and their parts) in the print file. Geometry, places and settings stay.
# python3 rename3mf.py SOURCE.3mf RESULT.3mf "Old name=New name" ...
import html
import sys

from bambu import SETTINGS
from bambu import Project
from bambu import stop_unless


def name_line(name):
    return '<metadata key="name" value="%s"/>' % html.escape(name, quote=True)


def main(source, result, *renames):
    project = Project(source)
    settings = project.text(SETTINGS)
    for rename in renames:
        old, new = rename.split('=', 1)
        count = settings.count(name_line(old))
        stop_unless(count, 'no object is named %r' % old)
        settings = settings.replace(name_line(old), name_line(new))
        print(count, 'x', old, '->', new)
    project.save_copy(result, {SETTINGS: settings})


if __name__ == '__main__':
    main(*sys.argv[1:])
