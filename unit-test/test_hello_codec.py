"""Exercise the checked-in example against an installed TarsPython wheel."""

import math
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "example/HelloServer"))
from Test.Hello import DataItem, Depth, TestReq
from tars.core import tarscore
from tars.exception import TarsTarsDecodeRequireNotExist


class HelloCodecTest(unittest.TestCase):
    def test_float_and_double(self):
        for coder in (tarscore.float, tarscore.double):
            with self.subTest(coder=coder):
                output = tarscore.TarsOutputStream()
                output.write(coder, 1, -1.125)
                stream = tarscore.TarsInputStream(output.getBuffer())
                self.assertEqual(stream.read(coder, 1, True), -1.125)

    def test_request_round_trip(self):
        for value in (1.0, math.pi, -1.125, 0.0, 1e-30):
            with self.subTest(value=value):
                request = TestReq()
                request.value = value
                request.dt.nt.ns.append("nested")
                copy = TestReq()
                copy.fromBuffer(request.toBuffer())
                self.assertEqual(copy.value, value)
                self.assertEqual(list(copy.dt.nt.ns), ["nested"])

    def test_double_vector(self):
        depth = Depth()
        depth.bidPrices.extend([math.pi, 0.125])
        copy = Depth()
        copy.fromBuffer(depth.toBuffer())
        self.assertEqual(list(copy.bidPrices), [math.pi, 0.125])

    def test_nested_structs_and_integer_limits(self):
        req = TestReq()
        req.vi.extend([-2147483648, -128, 0, 127, 2147483647])
        item = DataItem()
        item.v = "中文\0data"
        item.nt.ns.extend(["", "🌍"])
        req.items.append(item)
        req.mt["key"] = item
        copy = TestReq()
        copy.fromBuffer(req.toBuffer())
        self.assertEqual(list(copy.vi), list(req.vi))
        self.assertEqual(copy.mt["key"].v, item.v)
        self.assertEqual(list(copy.items[0].nt.ns), ["", "🌍"])

    def test_optional_defaults_and_missing_required_tag(self):
        output = tarscore.TarsOutputStream()
        output.write(tarscore.int32, 12, 77)
        stream = tarscore.TarsInputStream(output.getBuffer())
        self.assertEqual(stream.read(tarscore.int32, 1, False, 123), 123)
        self.assertEqual(stream.read(tarscore.int32, 12, True), 77)
        with self.assertRaises(TarsTarsDecodeRequireNotExist):
            stream.read(tarscore.int32, 13, True)
