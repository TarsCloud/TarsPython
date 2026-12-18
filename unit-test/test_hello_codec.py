"""Exercise the checked-in example against an installed TarsPython wheel."""

import math
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "example/HelloServer"))
from Test.Hello import Depth, TestReq
from tars.core import tarscore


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
