# Takes the Bambu account number out of print files, in place. Bambu Studio writes it into every project it saves, and
# these files are public. The build stops as long as one still has it.
# python3 anonymize.py FILE.3mf ...
import os
import re
import sys
import zipfile

from bambu import MODEL

ACCOUNT_NUMBER = re.compile(rb'(<metadata name="DesignerUserId">)[^<]+(<)')


def anonymize(path):
    cleaned = path + '.part'
    with zipfile.ZipFile(path) as source, zipfile.ZipFile(cleaned, 'w', zipfile.ZIP_DEFLATED) as result:
        for entry in source.infolist():
            content = source.read(entry)
            result.writestr(entry, ACCOUNT_NUMBER.sub(rb'\1\2', content) if entry.filename == MODEL else content, zipfile.ZIP_DEFLATED)
    os.replace(cleaned, path)


if __name__ == '__main__':
    for file in sys.argv[1:]:
        anonymize(file)
