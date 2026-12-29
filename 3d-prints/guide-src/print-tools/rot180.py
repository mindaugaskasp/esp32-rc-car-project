# Turns a binary STL half a turn about the upright axis, where it stands.
# python3 rot180.py IN.stl OUT.stl
import struct
import sys

HEADER, RECORD, NUMBERS = 84, 50, 48        # bytes: file header, one triangle, its normal and corners


def half_turned(data):
    result = bytearray(data[:HEADER])
    for start in range(HEADER, len(data), RECORD):
        numbers = list(struct.unpack('<12f', data[start:start + NUMBERS]))
        for index in range(0, 12, 3):
            numbers[index], numbers[index + 1] = -numbers[index], -numbers[index + 1]
        result += struct.pack('<12f', *numbers) + data[start + NUMBERS:start + RECORD]
    return result


if __name__ == '__main__':
    source, result_path = sys.argv[1:3]
    open(result_path, 'wb').write(half_turned(open(source, 'rb').read()))
