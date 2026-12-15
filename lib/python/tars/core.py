#!/usr/bin/env python

from tars.codec.tars import TarsInputStream;
from tars.codec.tars import TarsOutputStream;
from tars.codec.tarsjson import JsonInputStream;
from tars.codec.tarsjson import JsonOutputStream;
from tars.codec.tarsjson import TarsJsonEncoder;
from tars.codec.tarstype import tarstype;
from tars.codec.wup import TarsUniPacket;
from tars.util.tools import tools;

class tarsconst:
    TARSSERVERSUCCESS = 0  # 服务器端处理成功
    TARSSERVERDECODEERR = -1  # 服务器端解码异常
    TARSSERVERENCODEERR = -2  # 服务器端编码异常
    TARSSERVERNOFUNCERR = -3  # 服务器端没有该函数
    TARSSERVERNOSERVANTERR = -4  # 服务器端五该Servant对象
    TARSSERVERRESETGRID = -5  # 服务器端灰度状态不一致
    TARSSERVERQUEUETIMEOUT = -6  # 服务器队列超过限制
    TARSASYNCCALLTIMEOUT = -7  # 异步调用超时
    TARSPROXYCONNECTERR = -8  # proxy链接异常
    TARSSERVERUNKNOWNERR = -99  # 服务器端未知异常

    TARSVERSION = 1
    WUPVERSION = 2
    JSONVERSION = 9

    TARSNORMAL = 0
    TARSONEWAY = 1

    TARSMESSAGETYPENULL = 0
    TARSMESSAGETYPEHASH = 1
    TARSMESSAGETYPEGRID = 2
    TARSMESSAGETYPEDYED = 4
    TARSMESSAGETYPESAMPLE = 8
    TARSMESSAGETYPEASYNC = 16

    PROTOCOL_TARS = 0
    PROTOCOL_HTTP1 = 1
    PROTOCOL_HTTP_TARS = 2

class tarscore:

    mapcls_context = tarstype.mapclass(tarstype.string, tarstype.string);

    class TarsInputStream(TarsInputStream):       pass
    class TarsOutputStream(TarsOutputStream):     pass
    class JsonInputStream(JsonInputStream):       pass
    class JsonOutputStream(JsonOutputStream):     pass
    class TarsJsonEncoder(TarsJsonEncoder):     pass
    class TarsUniPacket(TarsUniPacket):           pass

    class boolean(tarstype.boolean):    pass
    class int8(tarstype.int8):          pass
    class uint8(tarstype.uint8):        pass
    class int16(tarstype.int16):        pass
    class uint16(tarstype.uint16):      pass
    class int32(tarstype.int32):        pass
    class uint32(tarstype.uint32):      pass
    class int64(tarstype.int64):        pass
    class float(tarstype.float):        pass
    class double(tarstype.double):      pass
    class bytes(tarstype.bytes):        pass
    class string(tarstype.string):      pass

    class struct(tarstype.struct):
        def __init__(self):
            pass;
            # self._tars_double_precision_ = -1;
        #
        # def setPrecision(self, d):
        #     if (d >= 0x00 and d <= 0x0F):
        #         self._tars_double_precision_ = d;
        #         return True;
        #     else:
        #         return False;
        #
        # def getPrecision(self):
        #     return self._tars_double_precision_;
        #
        # def resetPrecision(self):
        #     self._tars_double_precision_ = -1;
        #
        # def hasSetPrecision(self):
        #     return (self._tars_double_precision_ >= 0x00 and self._tars_double_precision_ <= 0x0F);

    @staticmethod
    def mapclass(ktype, vtype): return tarstype.mapclass(ktype, vtype);

    @staticmethod
    def vctclass(vtype): return tarstype.vectorclass(vtype);

    @staticmethod
    def printHex(buff): tools.printHex(buff);

