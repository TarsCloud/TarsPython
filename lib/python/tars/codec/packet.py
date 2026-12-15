from tars.codec.tarstype import tarstype;


class RequestPacket(tarstype.struct):
    mapcls_context = tarstype.mapclass(tarstype.string, tarstype.string);
    mapcls_status = tarstype.mapclass(tarstype.string, tarstype.string);

    def __init__(self):
        self.iVersion = 0;
        self.cPacketType = 0;
        self.iMessageType = 0;
        self.iRequestId = 0;
        self.iRet = 0
        self.sServantName = '';
        self.sFuncName = '';
        self.sBuffer = bytes();
        self.iTimeout = 0;
        self.sResultDesc = '';
        self.context = RequestPacket.mapcls_context();
        self.status = RequestPacket.mapcls_status();

    @staticmethod
    def writeTo(oos, value):
        if value.iVersion != 0:
            oos.write(tarstype.int16, 1, value.iVersion);
        if value.cPacketType != 0:
            oos.write(tarstype.int8, 2, value.cPacketType);
        if value.iMessageType != 0:
            oos.write(tarstype.int32, 3, value.iMessageType);
        if value.iRequestId != 0:
            oos.write(tarstype.int32, 4, value.iRequestId);
        if value.iRet != 0:
            oos.write(tarstype.int32, 5, value.iRet);
        if value.sServantName != '':
            oos.write(tarstype.string, 6, value.sServantName);
        if value.sFuncName != '':
            oos.write(tarstype.string, 7, value.sFuncName);
        if value.sBuffer:
            oos.write(tarstype.bytes, 8, value.sBuffer);
        if value.iTimeout != 0:
            oos.write(tarstype.int32, 9, value.iTimeout);
        if value.sResultDesc != '':
            oos.write(tarstype.string, 10, value.sResultDesc);
        if value.context:
            oos.write(RequestPacket.mapcls_context, 11, value.context);
        if value.status:
            oos.write(RequestPacket.mapcls_status, 12, value.status);

    @staticmethod
    def readFrom(ios):
        value = RequestPacket();
        value.iVersion = ios.read(tarstype.int16, 1, False, 0);
        value.cPacketType = ios.read(tarstype.int8, 2, False, 0);
        value.iMessageType = ios.read(tarstype.int32, 3, False, 0);
        value.iRequestId = ios.read(tarstype.int32, 4, False, 0);
        value.iRet = ios.read(tarstype.int32, 5, False, 0);
        value.sServantName = ios.read(tarstype.string, 6, False, '');
        value.sFuncName = ios.read(tarstype.string, 7, False, '');
        value.sBuffer = ios.read(tarstype.bytes, 8, False, value.sBuffer);
        value.iTimeout = ios.read(tarstype.int32, 9, False, 0);
        value.sResultDesc = ios.read(tarstype.string, 10, False, '');
        value.context = ios.read(RequestPacket.mapcls_context, 11, False, value.context);
        value.status = ios.read(RequestPacket.mapcls_status, 12, False, value.status);
        return value;


class ResponsePacket(RequestPacket):
    pass
