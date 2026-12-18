"""TUP attribute maps and length-prefixed RequestPacket frames."""
import struct

from tars.exception import TarsTarsDecodeMismatch, TarsTarsDecodeRequireNotExist
from tars.codec.tarstype import tarstype
from tars.codec.tars import TarsInputStream, TarsOutputStream
from tars.codec.packet import RequestPacket


class TarsUniPacket:
    _flat = tarstype.mapclass(tarstype.string, tarstype.bytes)
    _typed = tarstype.mapclass(tarstype.string, _flat)
    # Standard RequestPacket tags, shared with TarsCpp and the old Python 2 SDK.
    _fields = (
        ("iVersion", tarstype.int16), ("cPacketType", tarstype.int8),
        ("iMessageType", tarstype.int32), ("iRequestId", tarstype.int32),
        ("sServantName", tarstype.string), ("sFuncName", tarstype.string),
        ("sBuffer", tarstype.bytes), ("iTimeout", tarstype.int32),
        ("context", RequestPacket.mapcls_context), ("status", RequestPacket.mapcls_status),
    )

    def __init__(self, version=3):
        self.clear(version)

    @property
    def servant(self):
        return self.__code.sServantName
    @servant.setter
    def servant(self, value):
        self.__code.sServantName = value

    @property
    def func(self):
        return self.__code.sFuncName
    @func.setter
    def func(self, value):
        self.__code.sFuncName = value

    @property
    def requestid(self):
        return self.__code.iRequestId
    @requestid.setter
    def requestid(self, value):
        self.__code.iRequestId = value

    @property
    def result_code(self):
        return int(self.__code.status.get("STATUS_RESULT_CODE", 0))

    @property
    def result_desc(self):
        return self.__code.status.get("STATUS_RESULT_DESC", "")

    def put(self, vtype, name, value):
        stream = TarsOutputStream()
        stream.write(vtype, 0, value)
        if self.__code.iVersion == 2:
            self.__buffer[name] = {vtype.__tars_class__: stream.getBuffer()}
        else:
            self.__buffer[name] = stream.getBuffer()

    def get(self, vtype, name, require=True, default=None):
        data = self.__buffer.get(name)
        if isinstance(data, dict):
            data = data.get(vtype.__tars_class__)
        if data is None:
            if require:
                raise TarsTarsDecodeRequireNotExist("Missing TUP field %s (%s)" % (name, vtype.__tars_class__))
            return default
        return TarsInputStream(data).read(vtype, 0, True)

    def encode_payload(self):
        stream = TarsOutputStream()
        stream.write(self._typed if self.__code.iVersion == 2 else self._flat, 0, self.__buffer)
        return stream.getBuffer()

    def decode_payload(self, data, version=3):
        if version not in (2, 3):
            raise ValueError("Unsupported TUP version")
        try:
            fields = TarsInputStream(data).read(self._typed if version == 2 else self._flat, 0, True)
        except TarsTarsDecodeMismatch:
            if version != 2:
                raise
            # Early TarsPython releases tagged flat attributes as version 2.
            fields = TarsInputStream(data).read(self._flat, 0, True)
            version = 3
        self.clear(version)
        self.__buffer = fields

    def encode(self):
        self.__code.sBuffer = self.encode_payload()
        stream = TarsOutputStream()
        for tag, (field, coder) in enumerate(self._fields, 1):
            stream.write(coder, tag, getattr(self.__code, field))
        body = stream.getBuffer()
        return struct.pack("!I", len(body) + 4) + body

    def decode(self, buf):
        if len(buf) < 4 or struct.unpack("!I", buf[:4])[0] != len(buf):
            raise ValueError("Invalid TUP frame length")
        stream = TarsInputStream(buf[4:])
        packet = RequestPacket()
        try:
            for tag, (field, coder) in enumerate(self._fields, 1):
                setattr(packet, field, stream.read(coder, tag, tag <= 7, getattr(packet, field)))
        except (TarsTarsDecodeRequireNotExist, TarsTarsDecodeMismatch):
            # Older Python 3 frames used response-style tags and omitted zeros.
            packet = RequestPacket.readFrom(TarsInputStream(buf[4:]))
            if packet.iVersion != 2:
                raise
        self.decode_payload(packet.sBuffer, packet.iVersion)
        packet.iVersion = self.__code.iVersion
        self.__code = packet

    def clear(self, version=None):
        if version is None:
            version = self.__code.iVersion
        if version not in (2, 3):
            raise ValueError("Unsupported TUP version")
        self.__code = RequestPacket()
        self.__code.iVersion = version
        self.__buffer = {}

    def haskey(self, name):
        return name in self.__buffer
