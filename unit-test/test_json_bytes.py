import json
import unittest

from tars.core import tarscore as c
from tars.exception import TarsTarsDecodeRequireNotExist


class JsonBytesTests(unittest.TestCase):
    def test_missing_and_empty(self):
        data = c.JsonInputStream({'empty': []})
        self.assertEqual(data.read(c.bytes, 'missing', False, b'a'), b'a')
        self.assertEqual(data.read(c.bytes, 'empty', True), b'')
        with self.assertRaises(TarsTarsDecodeRequireNotExist):
            data.read(c.bytes, 'missing', True)

    def test_nested(self):
        codec = c.mapclass(c.string, c.vctclass(c.bytes))
        original = {'samples': [b'', bytes([0, 128, 255])]}
        stream = c.JsonOutputStream()
        stream.write(codec, 'm', original)
        encoded = json.loads(stream.getBuffer())
        self.assertEqual(encoded['m']['samples'], [[], [0, 128, 255]])
        self.assertEqual(c.JsonInputStream(encoded).read(codec, 'm', True), original)

    def test_byte_range(self):
        for value in ([-128, -1], {'type': 'Buffer', 'data': [128, 255]}):
            self.assertEqual(c.JsonInputStream({'b': value}).read(c.bytes, 'b', True), bytes([128, 255]))
        for value in ([True], [-129], [256], [1.5], 'text', None):
            with self.assertRaises(ValueError):
                c.JsonInputStream({'b': value}).read(c.bytes, 'b', True)


if __name__ == '__main__':
    unittest.main()
