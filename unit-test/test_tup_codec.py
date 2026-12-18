"""Exercise the installed SDK with both historical packet layouts."""
import contextlib
import io
import struct
import unittest

from tars.core import tarscore as c
from tars.codec.packet import RequestPacket
from tars.codec.wup import TarsUniPacket as LegacyPacket


class TupTests(unittest.TestCase):
    def test_packets(self):
        for version in (2, 3):
            p = c.TarsUniPacket(version)
            p.requestid, p.servant, p.func = 7, "Demo", "echo"
            output = io.StringIO()
            with contextlib.redirect_stdout(output):
                p.put(c.string, "text", "你好")
            self.assertEqual(output.getvalue(), "")
            frame = p.encode()
            copy = LegacyPacket()
            copy.decode(frame)
            self.assertEqual(copy.get(c.string, "text"), "你好")
            self.assertEqual((copy.requestid, copy.servant, copy.func), (7, "Demo", "echo"))
            self.assertEqual((copy.result_code, copy.result_desc), (0, ""))
            copy.clear()
            self.assertFalse(copy.haskey("text"))
            self.assertEqual(copy.get(c.string, "text", False, "empty"), "empty")
            with self.assertRaises(ValueError):
                copy.decode(frame[:-1])

    def test_typed_v2(self):
        # RequestPacket tags 1..10, id -> short -> 123.
        p = c.TarsUniPacket()
        p.decode(bytes.fromhex("0000002d10022c3c4c560066007d00001708000106026964180001060573686f72741d000002007b8c980ca80c"))
        self.assertEqual(p.get(c.int16, "id"), 123)

    def test_early_python3(self):
        packet = RequestPacket()
        packet.iVersion = 2
        packet.sBuffer = bytes.fromhex("080001060269641d000002007b")
        packet.status.update(STATUS_RESULT_CODE="-5", STATUS_RESULT_DESC="retry")
        stream = c.TarsOutputStream()
        RequestPacket.writeTo(stream, packet)
        data = stream.getBuffer()
        p = c.TarsUniPacket()
        p.decode(struct.pack("!I", len(data) + 4) + data)
        self.assertEqual((p.result_code, p.result_desc), (-5, "retry"))
        self.assertEqual(p.get(c.int16, "id"), 123)


if __name__ == "__main__":
    unittest.main()
