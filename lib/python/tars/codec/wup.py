#!/usr/bin/env python

import string;
import struct;

from tars.codec.tarstype import tarstype
from tars.codec.tars import TarsInputStream;
from tars.codec.tars import TarsOutputStream;
from tars.codec.packet import RequestPacket;

class TarsUniPacket(object):
    def __init__(self):
        self.__mapv = tarstype.mapclass(tarstype.string, tarstype.bytes);
        self.__buffer = self.__mapv();
        self.__code = RequestPacket(); 

    @property
    def servant(self):
        return self.__code.sServantName;
    @servant.setter
    def servant(self, value):
        self.__code.sServantName = value;

    @property
    def func(self):
        return self.__code.sFuncName;
    @func.setter
    def func(self, value):
        self.__code.sFuncName = value;

    @property
    def requestid(self):
        return self.__code.iRequestId;
    @requestid.setter
    def requestid(self, value):
        self.__code.iRequestId = value;

    @property
    def result_code(self):
        if self.__code.status.has_key("STATUS_RESULT_CODE") == False:
            return 0;

        return string.atoi(self.__code.status["STATUS_RESULT_CODE"]);

    @property
    def result_desc(self):
        if self.__code.status.has_key("STATUS_RESULT_DESC") == False:
            return '';

        return string.atoi(self.__code.status["STATUS_RESULT_DESC"]);

    def put(self, vtype, name, value):
        oos = TarsOutputStream();
        oos.write(vtype, 0, value);
        self.__buffer[name] = oos.getBuffer();
        print(self.__buffer)

    def get(self, vtype, name , require , default=None):
        if self.haskey(name) == False:
            if require:
                raise Exception("UniAttribute not found key:%s,type:%s" % (name, vtype.__tars_class__));
            else:
                return default

        buffer = self.__buffer[name];
        o = TarsInputStream(buffer);
        return o.read(vtype, 0, True);

    def encode(self):
        oos = TarsOutputStream();
        oos.write(self.__mapv, 0, self.__buffer); 

        self.__code.iVersion = 2;
        self.__code.sBuffer = oos.getBuffer();

        sos = TarsOutputStream();
        RequestPacket.writeTo(sos, self.__code);

        return struct.pack('!i', 4 + len(sos.getBuffer())) + sos.getBuffer(); 

    def decode(self, buf):
        ois = TarsInputStream(buf[4:]);
        self.__code = RequestPacket.readFrom(ois);
        sis = TarsInputStream(self.__code.sBuffer);
        self.__buffer = sis.read(self.__mapv, 0, True);

    def clear(self):
        self.__code.__init__();

    def haskey(self, name):
        return name in self.__buffer
