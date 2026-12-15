import json;
from tars.core import tarscore,tarsconst;
from tars.kernel import ServantProxy,ServantProxyCallback,Servant;
from tars.kernel import Helper;


class NoteItem(tarscore.struct):
    __tars_class__ = "Test.NoteItem";
    vctcls_ns = tarscore.vctclass(tarscore.string);
    
    def __init__(self):
        super(NoteItem, self).__init__()
        self.ns = NoteItem.vctcls_ns();
    
    def __repr__(self):
        return str(self.__dict__);
    
    @staticmethod
    def writeTo(oos, value):
        oos.savePrecision(value._tars_double_precision_);
        if value.ns:
            oos.write(value.vctcls_ns, 1, value.ns);
        oos.resumePrecision();
    
    @staticmethod
    def readFrom(ios):
        ios.savePrecision();
        value = NoteItem();
        value.ns= ios.read(value.vctcls_ns, 1, False, value.ns);
        value._tars_double_precision_ = ios.resumePrecision();
        return value;
    
    def toBuffer(self):
        oos = tarscore.TarsOutputStream();
        oos.savePrecision(self._tars_double_precision_);
        if self.ns:
            oos.write(NoteItem.vctcls_ns, 1, self.ns);
        oos.resumePrecision();
        return oos.getBuffer();
    
    def fromBuffer(self,buff):
        ios = tarscore.TarsInputStream(buff);
        ios.savePrecision();
        self.ns = ios.read(NoteItem.vctcls_ns, 1, False, self.ns);
        self._tars_double_precision_ = ios.resumePrecision();
    
    @staticmethod
    def writeToJson( oos, value):
        oos.write(value.vctcls_ns, 'ns', value.ns);
    
    @staticmethod
    def readFromJson(ios):
        value = NoteItem();
        value.ns= ios.read(value.vctcls_ns, 'ns', False, value.ns);
        return value;
    
    def toJsonString(self):
        oos = tarscore.JsonOutputStream();
        oos.write(NoteItem.vctcls_ns, 'ns', self.ns);
        return oos.toString();
    
    def fromJsonString(self,buff):
        ios = tarscore.JsonInputStream(json.loads(buff));
        self.ns= ios.read(NoteItem.vctcls_ns, 'ns', False, self.ns);
    
    @staticmethod
    def writeToJsonString( value):
        return value.toJsonString();
    
    @staticmethod
    def readFromJsonString(buff):
        value = NoteItem();
        value.fromJsonString(buff);
        return value;

class DataItem(tarscore.struct):
    __tars_class__ = "Test.DataItem";
    vctcls_vs = tarscore.vctclass(tarscore.string);
    
    def __init__(self):
        super(DataItem, self).__init__()
        self.k = 0;
        self.v = "";
        self.vs = DataItem.vctcls_vs();
        self.nt = NoteItem();
    
    def __repr__(self):
        return str(self.__dict__);
    
    @staticmethod
    def writeTo(oos, value):
        oos.savePrecision(value._tars_double_precision_);
        if value.k != 0:
            oos.write(tarscore.int32, 1, value.k);
        if value.v != "":
            oos.write(tarscore.string, 2, value.v);
        if value.vs:
            oos.write(value.vctcls_vs, 3, value.vs);
        oos.write(NoteItem, 4, value.nt);
        oos.resumePrecision();
    
    @staticmethod
    def readFrom(ios):
        ios.savePrecision();
        value = DataItem();
        value.k= ios.read(tarscore.int32, 1, False, value.k);
        value.v= ios.read(tarscore.string, 2, False, value.v);
        value.vs= ios.read(value.vctcls_vs, 3, False, value.vs);
        value.nt= ios.read(NoteItem, 4, False, value.nt);
        value._tars_double_precision_ = ios.resumePrecision();
        return value;
    
    def toBuffer(self):
        oos = tarscore.TarsOutputStream();
        oos.savePrecision(self._tars_double_precision_);
        if self.k != 0:
            oos.write(tarscore.int32, 1, self.k);
        if self.v != "":
            oos.write(tarscore.string, 2, self.v);
        if self.vs:
            oos.write(DataItem.vctcls_vs, 3, self.vs);
        oos.write(NoteItem, 4, self.nt);
        oos.resumePrecision();
        return oos.getBuffer();
    
    def fromBuffer(self,buff):
        ios = tarscore.TarsInputStream(buff);
        ios.savePrecision();
        self.k = ios.read(tarscore.int32, 1, False, self.k);
        self.v = ios.read(tarscore.string, 2, False, self.v);
        self.vs = ios.read(DataItem.vctcls_vs, 3, False, self.vs);
        self.nt = ios.read(NoteItem, 4, False, self.nt);
        self._tars_double_precision_ = ios.resumePrecision();
    
    @staticmethod
    def writeToJson( oos, value):
        oos.write(tarscore.int32, 'k', value.k);
        oos.write(tarscore.string, 'v', value.v);
        oos.write(value.vctcls_vs, 'vs', value.vs);
        oos.write(NoteItem, 'nt', value.nt);
    
    @staticmethod
    def readFromJson(ios):
        value = DataItem();
        value.k= ios.read(tarscore.int32, 'k', False, value.k);
        value.v= ios.read(tarscore.string, 'v', False, value.v);
        value.vs= ios.read(value.vctcls_vs, 'vs', False, value.vs);
        value.nt= ios.read(NoteItem, 'nt', False, value.nt);
        return value;
    
    def toJsonString(self):
        oos = tarscore.JsonOutputStream();
        oos.write(tarscore.int32, 'k', self.k);
        oos.write(tarscore.string, 'v', self.v);
        oos.write(DataItem.vctcls_vs, 'vs', self.vs);
        oos.write(NoteItem, 'nt', self.nt);
        return oos.toString();
    
    def fromJsonString(self,buff):
        ios = tarscore.JsonInputStream(json.loads(buff));
        self.k= ios.read(tarscore.int32, 'k', False, self.k);
        self.v= ios.read(tarscore.string, 'v', False, self.v);
        self.vs= ios.read(DataItem.vctcls_vs, 'vs', False, self.vs);
        self.nt= ios.read(NoteItem, 'nt', False, self.nt);
    
    @staticmethod
    def writeToJsonString( value):
        return value.toJsonString();
    
    @staticmethod
    def readFromJsonString(buff):
        value = DataItem();
        value.fromJsonString(buff);
        return value;

class TestReq(tarscore.struct):
    __tars_class__ = "Test.TestReq";
    vctcls_items = tarscore.vctclass(DataItem);
    mapcls_mt = tarscore.mapclass(tarscore.string, DataItem);
    mapcls_mvt = tarscore.mapclass(tarscore.string, tarscore.vctclass(DataItem));
    vctcls_vi = tarscore.vctclass(tarscore.int32);
    
    def __init__(self):
        super(TestReq, self).__init__()
        self.a = 1000;
        self.b = 1000;
        self.id = 1000;
        self.msg = "";
        self.value = 1;
        self.flag = False;
        self.items = TestReq.vctcls_items();
        self.mt = TestReq.mapcls_mt();
        self.mvt = TestReq.mapcls_mvt();
        self.vi = TestReq.vctcls_vi();
        self.dt = DataItem();
    
    def __repr__(self):
        return str(self.__dict__);
    
    @staticmethod
    def writeTo(oos, value):
        oos.savePrecision(value._tars_double_precision_);
        if value.a != 1000:
            oos.write(tarscore.int32, 1, value.a);
        if value.b != 1000:
            oos.write(tarscore.int32, 2, value.b);
        if value.id != 1000:
            oos.write(tarscore.int32, 3, value.id);
        if value.msg != "":
            oos.write(tarscore.string, 4, value.msg);
        if value.value != 1:
            oos.write(tarscore.double, 5, value.value);
        if value.flag != False:
            oos.write(tarscore.boolean, 6, value.flag);
        if value.items:
            oos.write(value.vctcls_items, 7, value.items);
        if value.mt:
            oos.write(value.mapcls_mt, 8, value.mt);
        if value.mvt:
            oos.write(value.mapcls_mvt, 9, value.mvt);
        if value.vi:
            oos.write(value.vctcls_vi, 10, value.vi);
        oos.write(DataItem, 11, value.dt);
        oos.resumePrecision();
    
    @staticmethod
    def readFrom(ios):
        ios.savePrecision();
        value = TestReq();
        value.a= ios.read(tarscore.int32, 1, False, value.a);
        value.b= ios.read(tarscore.int32, 2, False, value.b);
        value.id= ios.read(tarscore.int32, 3, False, value.id);
        value.msg= ios.read(tarscore.string, 4, False, value.msg);
        value.value= ios.read(tarscore.double, 5, False, value.value);
        value.flag= ios.read(tarscore.boolean, 6, False, value.flag);
        value.items= ios.read(value.vctcls_items, 7, False, value.items);
        value.mt= ios.read(value.mapcls_mt, 8, False, value.mt);
        value.mvt= ios.read(value.mapcls_mvt, 9, False, value.mvt);
        value.vi= ios.read(value.vctcls_vi, 10, False, value.vi);
        value.dt= ios.read(DataItem, 11, False, value.dt);
        value._tars_double_precision_ = ios.resumePrecision();
        return value;
    
    def toBuffer(self):
        oos = tarscore.TarsOutputStream();
        oos.savePrecision(self._tars_double_precision_);
        if self.a != 1000:
            oos.write(tarscore.int32, 1, self.a);
        if self.b != 1000:
            oos.write(tarscore.int32, 2, self.b);
        if self.id != 1000:
            oos.write(tarscore.int32, 3, self.id);
        if self.msg != "":
            oos.write(tarscore.string, 4, self.msg);
        if self.value != 1:
            oos.write(tarscore.double, 5, self.value);
        if self.flag != False:
            oos.write(tarscore.boolean, 6, self.flag);
        if self.items:
            oos.write(TestReq.vctcls_items, 7, self.items);
        if self.mt:
            oos.write(TestReq.mapcls_mt, 8, self.mt);
        if self.mvt:
            oos.write(TestReq.mapcls_mvt, 9, self.mvt);
        if self.vi:
            oos.write(TestReq.vctcls_vi, 10, self.vi);
        oos.write(DataItem, 11, self.dt);
        oos.resumePrecision();
        return oos.getBuffer();
    
    def fromBuffer(self,buff):
        ios = tarscore.TarsInputStream(buff);
        ios.savePrecision();
        self.a = ios.read(tarscore.int32, 1, False, self.a);
        self.b = ios.read(tarscore.int32, 2, False, self.b);
        self.id = ios.read(tarscore.int32, 3, False, self.id);
        self.msg = ios.read(tarscore.string, 4, False, self.msg);
        self.value = ios.read(tarscore.double, 5, False, self.value);
        self.flag = ios.read(tarscore.boolean, 6, False, self.flag);
        self.items = ios.read(TestReq.vctcls_items, 7, False, self.items);
        self.mt = ios.read(TestReq.mapcls_mt, 8, False, self.mt);
        self.mvt = ios.read(TestReq.mapcls_mvt, 9, False, self.mvt);
        self.vi = ios.read(TestReq.vctcls_vi, 10, False, self.vi);
        self.dt = ios.read(DataItem, 11, False, self.dt);
        self._tars_double_precision_ = ios.resumePrecision();
    
    @staticmethod
    def writeToJson( oos, value):
        oos.write(tarscore.int32, 'a', value.a);
        oos.write(tarscore.int32, 'b', value.b);
        oos.write(tarscore.int32, 'id', value.id);
        oos.write(tarscore.string, 'msg', value.msg);
        oos.write(tarscore.double, 'value', value.value);
        oos.write(tarscore.boolean, 'flag', value.flag);
        oos.write(value.vctcls_items, 'items', value.items);
        oos.write(value.mapcls_mt, 'mt', value.mt);
        oos.write(value.mapcls_mvt, 'mvt', value.mvt);
        oos.write(value.vctcls_vi, 'vi', value.vi);
        oos.write(DataItem, 'dt', value.dt);
    
    @staticmethod
    def readFromJson(ios):
        value = TestReq();
        value.a= ios.read(tarscore.int32, 'a', False, value.a);
        value.b= ios.read(tarscore.int32, 'b', False, value.b);
        value.id= ios.read(tarscore.int32, 'id', False, value.id);
        value.msg= ios.read(tarscore.string, 'msg', False, value.msg);
        value.value= ios.read(tarscore.double, 'value', False, value.value);
        value.flag= ios.read(tarscore.boolean, 'flag', False, value.flag);
        value.items= ios.read(value.vctcls_items, 'items', False, value.items);
        value.mt= ios.read(value.mapcls_mt, 'mt', False, value.mt);
        value.mvt= ios.read(value.mapcls_mvt, 'mvt', False, value.mvt);
        value.vi= ios.read(value.vctcls_vi, 'vi', False, value.vi);
        value.dt= ios.read(DataItem, 'dt', False, value.dt);
        return value;
    
    def toJsonString(self):
        oos = tarscore.JsonOutputStream();
        oos.write(tarscore.int32, 'a', self.a);
        oos.write(tarscore.int32, 'b', self.b);
        oos.write(tarscore.int32, 'id', self.id);
        oos.write(tarscore.string, 'msg', self.msg);
        oos.write(tarscore.double, 'value', self.value);
        oos.write(tarscore.boolean, 'flag', self.flag);
        oos.write(TestReq.vctcls_items, 'items', self.items);
        oos.write(TestReq.mapcls_mt, 'mt', self.mt);
        oos.write(TestReq.mapcls_mvt, 'mvt', self.mvt);
        oos.write(TestReq.vctcls_vi, 'vi', self.vi);
        oos.write(DataItem, 'dt', self.dt);
        return oos.toString();
    
    def fromJsonString(self,buff):
        ios = tarscore.JsonInputStream(json.loads(buff));
        self.a= ios.read(tarscore.int32, 'a', False, self.a);
        self.b= ios.read(tarscore.int32, 'b', False, self.b);
        self.id= ios.read(tarscore.int32, 'id', False, self.id);
        self.msg= ios.read(tarscore.string, 'msg', False, self.msg);
        self.value= ios.read(tarscore.double, 'value', False, self.value);
        self.flag= ios.read(tarscore.boolean, 'flag', False, self.flag);
        self.items= ios.read(TestReq.vctcls_items, 'items', False, self.items);
        self.mt= ios.read(TestReq.mapcls_mt, 'mt', False, self.mt);
        self.mvt= ios.read(TestReq.mapcls_mvt, 'mvt', False, self.mvt);
        self.vi= ios.read(TestReq.vctcls_vi, 'vi', False, self.vi);
        self.dt= ios.read(DataItem, 'dt', False, self.dt);
    
    @staticmethod
    def writeToJsonString( value):
        return value.toJsonString();
    
    @staticmethod
    def readFromJsonString(buff):
        value = TestReq();
        value.fromJsonString(buff);
        return value;

class TestRsp(tarscore.struct):
    __tars_class__ = "Test.TestRsp";
    vctcls_ids = tarscore.vctclass(tarscore.int32);
    mapcls_data = tarscore.mapclass(tarscore.string, tarscore.string);
    mapcls_items = tarscore.mapclass(tarscore.string, DataItem);
    
    def __init__(self):
        super(TestRsp, self).__init__()
        self.c = 0;
        self.ids = TestRsp.vctcls_ids();
        self.data = TestRsp.mapcls_data();
        self.items = TestRsp.mapcls_items();
    
    def __repr__(self):
        return str(self.__dict__);
    
    @staticmethod
    def writeTo(oos, value):
        oos.savePrecision(value._tars_double_precision_);
        if value.c != 0:
            oos.write(tarscore.int32, 1, value.c);
        if value.ids:
            oos.write(value.vctcls_ids, 2, value.ids);
        if value.data:
            oos.write(value.mapcls_data, 3, value.data);
        if value.items:
            oos.write(value.mapcls_items, 6, value.items);
        oos.resumePrecision();
    
    @staticmethod
    def readFrom(ios):
        ios.savePrecision();
        value = TestRsp();
        value.c= ios.read(tarscore.int32, 1, False, value.c);
        value.ids= ios.read(value.vctcls_ids, 2, False, value.ids);
        value.data= ios.read(value.mapcls_data, 3, False, value.data);
        value.items= ios.read(value.mapcls_items, 6, False, value.items);
        value._tars_double_precision_ = ios.resumePrecision();
        return value;
    
    def toBuffer(self):
        oos = tarscore.TarsOutputStream();
        oos.savePrecision(self._tars_double_precision_);
        if self.c != 0:
            oos.write(tarscore.int32, 1, self.c);
        if self.ids:
            oos.write(TestRsp.vctcls_ids, 2, self.ids);
        if self.data:
            oos.write(TestRsp.mapcls_data, 3, self.data);
        if self.items:
            oos.write(TestRsp.mapcls_items, 6, self.items);
        oos.resumePrecision();
        return oos.getBuffer();
    
    def fromBuffer(self,buff):
        ios = tarscore.TarsInputStream(buff);
        ios.savePrecision();
        self.c = ios.read(tarscore.int32, 1, False, self.c);
        self.ids = ios.read(TestRsp.vctcls_ids, 2, False, self.ids);
        self.data = ios.read(TestRsp.mapcls_data, 3, False, self.data);
        self.items = ios.read(TestRsp.mapcls_items, 6, False, self.items);
        self._tars_double_precision_ = ios.resumePrecision();
    
    @staticmethod
    def writeToJson( oos, value):
        oos.write(tarscore.int32, 'c', value.c);
        oos.write(value.vctcls_ids, 'ids', value.ids);
        oos.write(value.mapcls_data, 'data', value.data);
        oos.write(value.mapcls_items, 'items', value.items);
    
    @staticmethod
    def readFromJson(ios):
        value = TestRsp();
        value.c= ios.read(tarscore.int32, 'c', False, value.c);
        value.ids= ios.read(value.vctcls_ids, 'ids', False, value.ids);
        value.data= ios.read(value.mapcls_data, 'data', False, value.data);
        value.items= ios.read(value.mapcls_items, 'items', False, value.items);
        return value;
    
    def toJsonString(self):
        oos = tarscore.JsonOutputStream();
        oos.write(tarscore.int32, 'c', self.c);
        oos.write(TestRsp.vctcls_ids, 'ids', self.ids);
        oos.write(TestRsp.mapcls_data, 'data', self.data);
        oos.write(TestRsp.mapcls_items, 'items', self.items);
        return oos.toString();
    
    def fromJsonString(self,buff):
        ios = tarscore.JsonInputStream(json.loads(buff));
        self.c= ios.read(tarscore.int32, 'c', False, self.c);
        self.ids= ios.read(TestRsp.vctcls_ids, 'ids', False, self.ids);
        self.data= ios.read(TestRsp.mapcls_data, 'data', False, self.data);
        self.items= ios.read(TestRsp.mapcls_items, 'items', False, self.items);
    
    @staticmethod
    def writeToJsonString( value):
        return value.toJsonString();
    
    @staticmethod
    def readFromJsonString(buff):
        value = TestRsp();
        value.fromJsonString(buff);
        return value;

class EnoStatus(tarscore.struct):
    __tars_class__ = "Test.EnoStatus";
    
    def __init__(self):
        super(EnoStatus, self).__init__()
        self.ret = 0;
        self.msg = "";
    
    def __repr__(self):
        return str(self.__dict__);
    
    @staticmethod
    def writeTo(oos, value):
        oos.savePrecision(value._tars_double_precision_);
        if value.ret != 0:
            oos.write(tarscore.int32, 1, value.ret);
        if value.msg != "":
            oos.write(tarscore.string, 2, value.msg);
        oos.resumePrecision();
    
    @staticmethod
    def readFrom(ios):
        ios.savePrecision();
        value = EnoStatus();
        value.ret= ios.read(tarscore.int32, 1, False, value.ret);
        value.msg= ios.read(tarscore.string, 2, False, value.msg);
        value._tars_double_precision_ = ios.resumePrecision();
        return value;
    
    def toBuffer(self):
        oos = tarscore.TarsOutputStream();
        oos.savePrecision(self._tars_double_precision_);
        if self.ret != 0:
            oos.write(tarscore.int32, 1, self.ret);
        if self.msg != "":
            oos.write(tarscore.string, 2, self.msg);
        oos.resumePrecision();
        return oos.getBuffer();
    
    def fromBuffer(self,buff):
        ios = tarscore.TarsInputStream(buff);
        ios.savePrecision();
        self.ret = ios.read(tarscore.int32, 1, False, self.ret);
        self.msg = ios.read(tarscore.string, 2, False, self.msg);
        self._tars_double_precision_ = ios.resumePrecision();
    
    @staticmethod
    def writeToJson( oos, value):
        oos.write(tarscore.int32, 'ret', value.ret);
        oos.write(tarscore.string, 'msg', value.msg);
    
    @staticmethod
    def readFromJson(ios):
        value = EnoStatus();
        value.ret= ios.read(tarscore.int32, 'ret', False, value.ret);
        value.msg= ios.read(tarscore.string, 'msg', False, value.msg);
        return value;
    
    def toJsonString(self):
        oos = tarscore.JsonOutputStream();
        oos.write(tarscore.int32, 'ret', self.ret);
        oos.write(tarscore.string, 'msg', self.msg);
        return oos.toString();
    
    def fromJsonString(self,buff):
        ios = tarscore.JsonInputStream(json.loads(buff));
        self.ret= ios.read(tarscore.int32, 'ret', False, self.ret);
        self.msg= ios.read(tarscore.string, 'msg', False, self.msg);
    
    @staticmethod
    def writeToJsonString( value):
        return value.toJsonString();
    
    @staticmethod
    def readFromJsonString(buff):
        value = EnoStatus();
        value.fromJsonString(buff);
        return value;

class Depth(tarscore.struct):
    __tars_class__ = "Test.Depth";
    vctcls_bidPrices = tarscore.vctclass(tarscore.double);
    vctcls_askPrices = tarscore.vctclass(tarscore.double);
    vctcls_midPrices = tarscore.vctclass(tarscore.double);
    vctcls_bidQuantities = tarscore.vctclass(tarscore.int32);
    vctcls_askQuantities = tarscore.vctclass(tarscore.int32);
    mapcls_extraParams = tarscore.mapclass(tarscore.string, tarscore.string);
    
    def __init__(self):
        super(Depth, self).__init__()
        self.symbol = "";
        self.bidPrices = Depth.vctcls_bidPrices();
        self.askPrices = Depth.vctcls_askPrices();
        self.midPrices = Depth.vctcls_midPrices();
        self.bidQuantities = Depth.vctcls_bidQuantities();
        self.askQuantities = Depth.vctcls_askQuantities();
        self.extraParams = Depth.mapcls_extraParams();
    
    def __repr__(self):
        return str(self.__dict__);
    
    @staticmethod
    def writeTo(oos, value):
        oos.savePrecision(value._tars_double_precision_);
        if value.symbol != "":
            oos.write(tarscore.string, 1, value.symbol);
        if value.bidPrices:
            oos.write(value.vctcls_bidPrices, 2, value.bidPrices);
        if value.askPrices:
            oos.write(value.vctcls_askPrices, 3, value.askPrices);
        if value.midPrices:
            oos.write(value.vctcls_midPrices, 4, value.midPrices);
        if value.bidQuantities:
            oos.write(value.vctcls_bidQuantities, 5, value.bidQuantities);
        if value.askQuantities:
            oos.write(value.vctcls_askQuantities, 6, value.askQuantities);
        if value.extraParams:
            oos.write(value.mapcls_extraParams, 7, value.extraParams);
        oos.resumePrecision();
    
    @staticmethod
    def readFrom(ios):
        ios.savePrecision();
        value = Depth();
        value.symbol= ios.read(tarscore.string, 1, False, value.symbol);
        value.bidPrices= ios.read(value.vctcls_bidPrices, 2, False, value.bidPrices);
        value.askPrices= ios.read(value.vctcls_askPrices, 3, False, value.askPrices);
        value.midPrices= ios.read(value.vctcls_midPrices, 4, False, value.midPrices);
        value.bidQuantities= ios.read(value.vctcls_bidQuantities, 5, False, value.bidQuantities);
        value.askQuantities= ios.read(value.vctcls_askQuantities, 6, False, value.askQuantities);
        value.extraParams= ios.read(value.mapcls_extraParams, 7, False, value.extraParams);
        value._tars_double_precision_ = ios.resumePrecision();
        return value;
    
    def toBuffer(self):
        oos = tarscore.TarsOutputStream();
        oos.savePrecision(self._tars_double_precision_);
        if self.symbol != "":
            oos.write(tarscore.string, 1, self.symbol);
        if self.bidPrices:
            oos.write(Depth.vctcls_bidPrices, 2, self.bidPrices);
        if self.askPrices:
            oos.write(Depth.vctcls_askPrices, 3, self.askPrices);
        if self.midPrices:
            oos.write(Depth.vctcls_midPrices, 4, self.midPrices);
        if self.bidQuantities:
            oos.write(Depth.vctcls_bidQuantities, 5, self.bidQuantities);
        if self.askQuantities:
            oos.write(Depth.vctcls_askQuantities, 6, self.askQuantities);
        if self.extraParams:
            oos.write(Depth.mapcls_extraParams, 7, self.extraParams);
        oos.resumePrecision();
        return oos.getBuffer();
    
    def fromBuffer(self,buff):
        ios = tarscore.TarsInputStream(buff);
        ios.savePrecision();
        self.symbol = ios.read(tarscore.string, 1, False, self.symbol);
        self.bidPrices = ios.read(Depth.vctcls_bidPrices, 2, False, self.bidPrices);
        self.askPrices = ios.read(Depth.vctcls_askPrices, 3, False, self.askPrices);
        self.midPrices = ios.read(Depth.vctcls_midPrices, 4, False, self.midPrices);
        self.bidQuantities = ios.read(Depth.vctcls_bidQuantities, 5, False, self.bidQuantities);
        self.askQuantities = ios.read(Depth.vctcls_askQuantities, 6, False, self.askQuantities);
        self.extraParams = ios.read(Depth.mapcls_extraParams, 7, False, self.extraParams);
        self._tars_double_precision_ = ios.resumePrecision();
    
    @staticmethod
    def writeToJson( oos, value):
        oos.write(tarscore.string, 'symbol', value.symbol);
        oos.write(value.vctcls_bidPrices, 'bidPrices', value.bidPrices);
        oos.write(value.vctcls_askPrices, 'askPrices', value.askPrices);
        oos.write(value.vctcls_midPrices, 'midPrices', value.midPrices);
        oos.write(value.vctcls_bidQuantities, 'bidQuantities', value.bidQuantities);
        oos.write(value.vctcls_askQuantities, 'askQuantities', value.askQuantities);
        oos.write(value.mapcls_extraParams, 'extraParams', value.extraParams);
    
    @staticmethod
    def readFromJson(ios):
        value = Depth();
        value.symbol= ios.read(tarscore.string, 'symbol', False, value.symbol);
        value.bidPrices= ios.read(value.vctcls_bidPrices, 'bidPrices', False, value.bidPrices);
        value.askPrices= ios.read(value.vctcls_askPrices, 'askPrices', False, value.askPrices);
        value.midPrices= ios.read(value.vctcls_midPrices, 'midPrices', False, value.midPrices);
        value.bidQuantities= ios.read(value.vctcls_bidQuantities, 'bidQuantities', False, value.bidQuantities);
        value.askQuantities= ios.read(value.vctcls_askQuantities, 'askQuantities', False, value.askQuantities);
        value.extraParams= ios.read(value.mapcls_extraParams, 'extraParams', False, value.extraParams);
        return value;
    
    def toJsonString(self):
        oos = tarscore.JsonOutputStream();
        oos.write(tarscore.string, 'symbol', self.symbol);
        oos.write(Depth.vctcls_bidPrices, 'bidPrices', self.bidPrices);
        oos.write(Depth.vctcls_askPrices, 'askPrices', self.askPrices);
        oos.write(Depth.vctcls_midPrices, 'midPrices', self.midPrices);
        oos.write(Depth.vctcls_bidQuantities, 'bidQuantities', self.bidQuantities);
        oos.write(Depth.vctcls_askQuantities, 'askQuantities', self.askQuantities);
        oos.write(Depth.mapcls_extraParams, 'extraParams', self.extraParams);
        return oos.toString();
    
    def fromJsonString(self,buff):
        ios = tarscore.JsonInputStream(json.loads(buff));
        self.symbol= ios.read(tarscore.string, 'symbol', False, self.symbol);
        self.bidPrices= ios.read(Depth.vctcls_bidPrices, 'bidPrices', False, self.bidPrices);
        self.askPrices= ios.read(Depth.vctcls_askPrices, 'askPrices', False, self.askPrices);
        self.midPrices= ios.read(Depth.vctcls_midPrices, 'midPrices', False, self.midPrices);
        self.bidQuantities= ios.read(Depth.vctcls_bidQuantities, 'bidQuantities', False, self.bidQuantities);
        self.askQuantities= ios.read(Depth.vctcls_askQuantities, 'askQuantities', False, self.askQuantities);
        self.extraParams= ios.read(Depth.mapcls_extraParams, 'extraParams', False, self.extraParams);
    
    @staticmethod
    def writeToJsonString( value):
        return value.toJsonString();
    
    @staticmethod
    def readFromJsonString(buff):
        value = Depth();
        value.fromJsonString(buff);
        return value;

class CostReq(tarscore.struct):
    __tars_class__ = "Test.CostReq";
    
    def __init__(self):
        super(CostReq, self).__init__()
        self.text = "";
        self.toApama = False;
        self.depth = Depth();
    
    def __repr__(self):
        return str(self.__dict__);
    
    @staticmethod
    def writeTo(oos, value):
        oos.savePrecision(value._tars_double_precision_);
        if value.text != "":
            oos.write(tarscore.string, 1, value.text);
        if value.toApama != False:
            oos.write(tarscore.boolean, 2, value.toApama);
        oos.write(Depth, 3, value.depth);
        oos.resumePrecision();
    
    @staticmethod
    def readFrom(ios):
        ios.savePrecision();
        value = CostReq();
        value.text= ios.read(tarscore.string, 1, False, value.text);
        value.toApama= ios.read(tarscore.boolean, 2, False, value.toApama);
        value.depth= ios.read(Depth, 3, False, value.depth);
        value._tars_double_precision_ = ios.resumePrecision();
        return value;
    
    def toBuffer(self):
        oos = tarscore.TarsOutputStream();
        oos.savePrecision(self._tars_double_precision_);
        if self.text != "":
            oos.write(tarscore.string, 1, self.text);
        if self.toApama != False:
            oos.write(tarscore.boolean, 2, self.toApama);
        oos.write(Depth, 3, self.depth);
        oos.resumePrecision();
        return oos.getBuffer();
    
    def fromBuffer(self,buff):
        ios = tarscore.TarsInputStream(buff);
        ios.savePrecision();
        self.text = ios.read(tarscore.string, 1, False, self.text);
        self.toApama = ios.read(tarscore.boolean, 2, False, self.toApama);
        self.depth = ios.read(Depth, 3, False, self.depth);
        self._tars_double_precision_ = ios.resumePrecision();
    
    @staticmethod
    def writeToJson( oos, value):
        oos.write(tarscore.string, 'text', value.text);
        oos.write(tarscore.boolean, 'toApama', value.toApama);
        oos.write(Depth, 'depth', value.depth);
    
    @staticmethod
    def readFromJson(ios):
        value = CostReq();
        value.text= ios.read(tarscore.string, 'text', False, value.text);
        value.toApama= ios.read(tarscore.boolean, 'toApama', False, value.toApama);
        value.depth= ios.read(Depth, 'depth', False, value.depth);
        return value;
    
    def toJsonString(self):
        oos = tarscore.JsonOutputStream();
        oos.write(tarscore.string, 'text', self.text);
        oos.write(tarscore.boolean, 'toApama', self.toApama);
        oos.write(Depth, 'depth', self.depth);
        return oos.toString();
    
    def fromJsonString(self,buff):
        ios = tarscore.JsonInputStream(json.loads(buff));
        self.text= ios.read(tarscore.string, 'text', False, self.text);
        self.toApama= ios.read(tarscore.boolean, 'toApama', False, self.toApama);
        self.depth= ios.read(Depth, 'depth', False, self.depth);
    
    @staticmethod
    def writeToJsonString( value):
        return value.toJsonString();
    
    @staticmethod
    def readFromJsonString(buff):
        value = CostReq();
        value.fromJsonString(buff);
        return value;

class CostItem(tarscore.struct):
    __tars_class__ = "Test.CostItem";
    
    def __init__(self):
        super(CostItem, self).__init__()
        self.count = 0;
        self.timeFirst = 0;
        self.timeCuurent = 0;
        self.avg = 0;
        self.msg = "";
    
    def __repr__(self):
        return str(self.__dict__);
    
    @staticmethod
    def writeTo(oos, value):
        oos.savePrecision(value._tars_double_precision_);
        if value.count != 0:
            oos.write(tarscore.int64, 1, value.count);
        if value.timeFirst != 0:
            oos.write(tarscore.int64, 2, value.timeFirst);
        if value.timeCuurent != 0:
            oos.write(tarscore.int64, 3, value.timeCuurent);
        if value.avg != 0:
            oos.write(tarscore.double, 4, value.avg);
        if value.msg != "":
            oos.write(tarscore.string, 5, value.msg);
        oos.resumePrecision();
    
    @staticmethod
    def readFrom(ios):
        ios.savePrecision();
        value = CostItem();
        value.count= ios.read(tarscore.int64, 1, False, value.count);
        value.timeFirst= ios.read(tarscore.int64, 2, False, value.timeFirst);
        value.timeCuurent= ios.read(tarscore.int64, 3, False, value.timeCuurent);
        value.avg= ios.read(tarscore.double, 4, False, value.avg);
        value.msg= ios.read(tarscore.string, 5, False, value.msg);
        value._tars_double_precision_ = ios.resumePrecision();
        return value;
    
    def toBuffer(self):
        oos = tarscore.TarsOutputStream();
        oos.savePrecision(self._tars_double_precision_);
        if self.count != 0:
            oos.write(tarscore.int64, 1, self.count);
        if self.timeFirst != 0:
            oos.write(tarscore.int64, 2, self.timeFirst);
        if self.timeCuurent != 0:
            oos.write(tarscore.int64, 3, self.timeCuurent);
        if self.avg != 0:
            oos.write(tarscore.double, 4, self.avg);
        if self.msg != "":
            oos.write(tarscore.string, 5, self.msg);
        oos.resumePrecision();
        return oos.getBuffer();
    
    def fromBuffer(self,buff):
        ios = tarscore.TarsInputStream(buff);
        ios.savePrecision();
        self.count = ios.read(tarscore.int64, 1, False, self.count);
        self.timeFirst = ios.read(tarscore.int64, 2, False, self.timeFirst);
        self.timeCuurent = ios.read(tarscore.int64, 3, False, self.timeCuurent);
        self.avg = ios.read(tarscore.double, 4, False, self.avg);
        self.msg = ios.read(tarscore.string, 5, False, self.msg);
        self._tars_double_precision_ = ios.resumePrecision();
    
    @staticmethod
    def writeToJson( oos, value):
        oos.write(tarscore.int64, 'count', value.count);
        oos.write(tarscore.int64, 'timeFirst', value.timeFirst);
        oos.write(tarscore.int64, 'timeCuurent', value.timeCuurent);
        oos.write(tarscore.double, 'avg', value.avg);
        oos.write(tarscore.string, 'msg', value.msg);
    
    @staticmethod
    def readFromJson(ios):
        value = CostItem();
        value.count= ios.read(tarscore.int64, 'count', False, value.count);
        value.timeFirst= ios.read(tarscore.int64, 'timeFirst', False, value.timeFirst);
        value.timeCuurent= ios.read(tarscore.int64, 'timeCuurent', False, value.timeCuurent);
        value.avg= ios.read(tarscore.double, 'avg', False, value.avg);
        value.msg= ios.read(tarscore.string, 'msg', False, value.msg);
        return value;
    
    def toJsonString(self):
        oos = tarscore.JsonOutputStream();
        oos.write(tarscore.int64, 'count', self.count);
        oos.write(tarscore.int64, 'timeFirst', self.timeFirst);
        oos.write(tarscore.int64, 'timeCuurent', self.timeCuurent);
        oos.write(tarscore.double, 'avg', self.avg);
        oos.write(tarscore.string, 'msg', self.msg);
        return oos.toString();
    
    def fromJsonString(self,buff):
        ios = tarscore.JsonInputStream(json.loads(buff));
        self.count= ios.read(tarscore.int64, 'count', False, self.count);
        self.timeFirst= ios.read(tarscore.int64, 'timeFirst', False, self.timeFirst);
        self.timeCuurent= ios.read(tarscore.int64, 'timeCuurent', False, self.timeCuurent);
        self.avg= ios.read(tarscore.double, 'avg', False, self.avg);
        self.msg= ios.read(tarscore.string, 'msg', False, self.msg);
    
    @staticmethod
    def writeToJsonString( value):
        return value.toJsonString();
    
    @staticmethod
    def readFromJsonString(buff):
        value = CostItem();
        value.fromJsonString(buff);
        return value;

class FetchReq(tarscore.struct):
    __tars_class__ = "Test.FetchReq";
    vctcls_req = tarscore.vctclass(CostItem);
    
    def __init__(self):
        super(FetchReq, self).__init__()
        self.msg = "";
        self.req = FetchReq.vctcls_req();
    
    def __repr__(self):
        return str(self.__dict__);
    
    @staticmethod
    def writeTo(oos, value):
        oos.savePrecision(value._tars_double_precision_);
        if value.msg != "":
            oos.write(tarscore.string, 1, value.msg);
        if value.req:
            oos.write(value.vctcls_req, 2, value.req);
        oos.resumePrecision();
    
    @staticmethod
    def readFrom(ios):
        ios.savePrecision();
        value = FetchReq();
        value.msg= ios.read(tarscore.string, 1, False, value.msg);
        value.req= ios.read(value.vctcls_req, 2, False, value.req);
        value._tars_double_precision_ = ios.resumePrecision();
        return value;
    
    def toBuffer(self):
        oos = tarscore.TarsOutputStream();
        oos.savePrecision(self._tars_double_precision_);
        if self.msg != "":
            oos.write(tarscore.string, 1, self.msg);
        if self.req:
            oos.write(FetchReq.vctcls_req, 2, self.req);
        oos.resumePrecision();
        return oos.getBuffer();
    
    def fromBuffer(self,buff):
        ios = tarscore.TarsInputStream(buff);
        ios.savePrecision();
        self.msg = ios.read(tarscore.string, 1, False, self.msg);
        self.req = ios.read(FetchReq.vctcls_req, 2, False, self.req);
        self._tars_double_precision_ = ios.resumePrecision();
    
    @staticmethod
    def writeToJson( oos, value):
        oos.write(tarscore.string, 'msg', value.msg);
        oos.write(value.vctcls_req, 'req', value.req);
    
    @staticmethod
    def readFromJson(ios):
        value = FetchReq();
        value.msg= ios.read(tarscore.string, 'msg', False, value.msg);
        value.req= ios.read(value.vctcls_req, 'req', False, value.req);
        return value;
    
    def toJsonString(self):
        oos = tarscore.JsonOutputStream();
        oos.write(tarscore.string, 'msg', self.msg);
        oos.write(FetchReq.vctcls_req, 'req', self.req);
        return oos.toString();
    
    def fromJsonString(self,buff):
        ios = tarscore.JsonInputStream(json.loads(buff));
        self.msg= ios.read(tarscore.string, 'msg', False, self.msg);
        self.req= ios.read(FetchReq.vctcls_req, 'req', False, self.req);
    
    @staticmethod
    def writeToJsonString( value):
        return value.toJsonString();
    
    @staticmethod
    def readFromJsonString(buff):
        value = FetchReq();
        value.fromJsonString(buff);
        return value;

class FetchRsp(tarscore.struct):
    __tars_class__ = "Test.FetchRsp";
    mapcls_name2Cost = tarscore.mapclass(tarscore.string, CostItem);
    vctcls_items = tarscore.vctclass(CostItem);
    
    def __init__(self):
        super(FetchRsp, self).__init__()
        self.name2Cost = FetchRsp.mapcls_name2Cost();
        self.items = FetchRsp.vctcls_items();
    
    def __repr__(self):
        return str(self.__dict__);
    
    @staticmethod
    def writeTo(oos, value):
        oos.savePrecision(value._tars_double_precision_);
        if value.name2Cost:
            oos.write(value.mapcls_name2Cost, 1, value.name2Cost);
        if value.items:
            oos.write(value.vctcls_items, 2, value.items);
        oos.resumePrecision();
    
    @staticmethod
    def readFrom(ios):
        ios.savePrecision();
        value = FetchRsp();
        value.name2Cost= ios.read(value.mapcls_name2Cost, 1, False, value.name2Cost);
        value.items= ios.read(value.vctcls_items, 2, False, value.items);
        value._tars_double_precision_ = ios.resumePrecision();
        return value;
    
    def toBuffer(self):
        oos = tarscore.TarsOutputStream();
        oos.savePrecision(self._tars_double_precision_);
        if self.name2Cost:
            oos.write(FetchRsp.mapcls_name2Cost, 1, self.name2Cost);
        if self.items:
            oos.write(FetchRsp.vctcls_items, 2, self.items);
        oos.resumePrecision();
        return oos.getBuffer();
    
    def fromBuffer(self,buff):
        ios = tarscore.TarsInputStream(buff);
        ios.savePrecision();
        self.name2Cost = ios.read(FetchRsp.mapcls_name2Cost, 1, False, self.name2Cost);
        self.items = ios.read(FetchRsp.vctcls_items, 2, False, self.items);
        self._tars_double_precision_ = ios.resumePrecision();
    
    @staticmethod
    def writeToJson( oos, value):
        oos.write(value.mapcls_name2Cost, 'name2Cost', value.name2Cost);
        oos.write(value.vctcls_items, 'items', value.items);
    
    @staticmethod
    def readFromJson(ios):
        value = FetchRsp();
        value.name2Cost= ios.read(value.mapcls_name2Cost, 'name2Cost', False, value.name2Cost);
        value.items= ios.read(value.vctcls_items, 'items', False, value.items);
        return value;
    
    def toJsonString(self):
        oos = tarscore.JsonOutputStream();
        oos.write(FetchRsp.mapcls_name2Cost, 'name2Cost', self.name2Cost);
        oos.write(FetchRsp.vctcls_items, 'items', self.items);
        return oos.toString();
    
    def fromJsonString(self,buff):
        ios = tarscore.JsonInputStream(json.loads(buff));
        self.name2Cost= ios.read(FetchRsp.mapcls_name2Cost, 'name2Cost', False, self.name2Cost);
        self.items= ios.read(FetchRsp.vctcls_items, 'items', False, self.items);
    
    @staticmethod
    def writeToJsonString( value):
        return value.toJsonString();
    
    @staticmethod
    def readFromJsonString(buff):
        value = FetchRsp();
        value.fromJsonString(buff);
        return value;

#callback proxy for client
class HelloPrxCallback(ServantProxyCallback):
    def __init__(self):
        ServantProxyCallback.__init__(self);
        self.callback_map = {
            'add':self.__invoke_add,
            'test':self.__invoke_test,
            'testParams':self.__invoke_testParams,
            'testData':self.__invoke_testData,
            'testCost':self.__invoke_testCost,
            'fetchCost':self.__invoke_fetchCost,
        };

    def onDispatch(self, reqmsg):
        self.callback_map[reqmsg.request.sFuncName](reqmsg);
        return tarsconst.TARSSERVERSUCCESS;

    def callback_add(self, ret ):
        raise NotImplementedError();

    def callback_add_exception(self,ret):
        raise NotImplementedError();

    def callback_test(self, ret , rsp ):
        raise NotImplementedError();

    def callback_test_exception(self,ret):
        raise NotImplementedError();

    def callback_testParams(self, ret , itemRsp , rsp , c ):
        raise NotImplementedError();

    def callback_testParams_exception(self,ret):
        raise NotImplementedError();

    def callback_testData(self, ret , rsp ):
        raise NotImplementedError();

    def callback_testData_exception(self,ret):
        raise NotImplementedError();

    def callback_testCost(self, ret , serverUs ):
        raise NotImplementedError();

    def callback_testCost_exception(self,ret):
        raise NotImplementedError();

    def callback_fetchCost(self, ret , rsp ):
        raise NotImplementedError();

    def callback_fetchCost_exception(self,ret):
        raise NotImplementedError();

    def __invoke_add(self, reqmsg ):
        rsp = reqmsg.response;
        if rsp.iRet != tarsconst.TARSSERVERSUCCESS:
            self.callback_add_exception(rsp.iRet);
            return rsp.iRet;

        ios = tarscore.TarsInputStream(rsp.buffer());
        ret = ios.read(tarscore.int32, 0, True);

        self.callback_add(ret);

    def __invoke_test(self, reqmsg ):
        rsp = reqmsg.response;
        if rsp.iRet != tarsconst.TARSSERVERSUCCESS:
            self.callback_test_exception(rsp.iRet);
            return rsp.iRet;

        ios = tarscore.TarsInputStream(rsp.buffer());
        ret = ios.read(tarscore.int32, 0, True);
        rsp = ios.read(TestRsp, 2, True);

        self.callback_test(ret, rsp);

    def __invoke_testParams(self, reqmsg ):
        rsp = reqmsg.response;
        if rsp.iRet != tarsconst.TARSSERVERSUCCESS:
            self.callback_testParams_exception(rsp.iRet);
            return rsp.iRet;

        ios = tarscore.TarsInputStream(rsp.buffer());
        ret = ios.read(tarscore.int32, 0, True);
        itemRsp = ios.read(DataItem, 4, True);
        rsp = ios.read(TestRsp, 5, True);
        c = ios.read(tarscore.string, 6, True);

        self.callback_testParams(ret, itemRsp, rsp, c);

    def __invoke_testData(self, reqmsg ):
        rsp = reqmsg.response;
        if rsp.iRet != tarsconst.TARSSERVERSUCCESS:
            self.callback_testData_exception(rsp.iRet);
            return rsp.iRet;

        ios = tarscore.TarsInputStream(rsp.buffer());
        ret = ios.read(EnoStatus, 0, True);
        rsp = ios.read(TestRsp, 2, True);

        self.callback_testData(ret, rsp);

    def __invoke_testCost(self, reqmsg ):
        rsp = reqmsg.response;
        if rsp.iRet != tarsconst.TARSSERVERSUCCESS:
            self.callback_testCost_exception(rsp.iRet);
            return rsp.iRet;

        ios = tarscore.TarsInputStream(rsp.buffer());
        ret = ios.read(tarscore.int32, 0, True);
        serverUs = ios.read(tarscore.int64, 2, True);

        self.callback_testCost(ret, serverUs);

    def __invoke_fetchCost(self, reqmsg ):
        rsp = reqmsg.response;
        if rsp.iRet != tarsconst.TARSSERVERSUCCESS:
            self.callback_fetchCost_exception(rsp.iRet);
            return rsp.iRet;

        ios = tarscore.TarsInputStream(rsp.buffer());
        ret = ios.read(tarscore.int32, 0, True);
        rsp = ios.read(FetchRsp, 2, True);

        self.callback_fetchCost(ret, rsp);


#proxy for client
class HelloProxy():
    def __init__(self ,servant_obj ):
        self.prx = Helper.get_servant_prx(servant_obj)
    
    def add(self, a, b, context = tarscore.mapcls_context()):
        oos = tarscore.TarsOutputStream();
        oos.write(tarscore.int32, 1, a);
        oos.write(tarscore.int32, 2, b);

        rsp = self.prx.tars_invoke(tarsconst.TARSNORMAL, "add", oos.getBuffer(), context);

        ios = tarscore.TarsInputStream(rsp.buffer());
        ret = ios.read(tarscore.int32, 0, True);

        return (ret);

    def test(self, req, context = tarscore.mapcls_context()):
        oos = tarscore.TarsOutputStream();
        oos.write(TestReq, 1, req);

        rsp = self.prx.tars_invoke(tarsconst.TARSNORMAL, "test", oos.getBuffer(), context);

        ios = tarscore.TarsInputStream(rsp.buffer());
        ret = ios.read(tarscore.int32, 0, True);
        rsp = ios.read(TestRsp, 2, True);

        return (ret, rsp);

    def testParams(self, a, req, itemReq, context = tarscore.mapcls_context()):
        oos = tarscore.TarsOutputStream();
        oos.write(tarscore.int32, 1, a);
        oos.write(TestReq, 2, req);
        oos.write(DataItem, 3, itemReq);

        rsp = self.prx.tars_invoke(tarsconst.TARSNORMAL, "testParams", oos.getBuffer(), context);

        ios = tarscore.TarsInputStream(rsp.buffer());
        ret = ios.read(tarscore.int32, 0, True);
        itemRsp = ios.read(DataItem, 4, True);
        rsp = ios.read(TestRsp, 5, True);
        c = ios.read(tarscore.string, 6, True);

        return (ret, itemRsp, rsp, c);

    def testData(self, req, context = tarscore.mapcls_context()):
        oos = tarscore.TarsOutputStream();
        oos.write(TestReq, 1, req);

        rsp = self.prx.tars_invoke(tarsconst.TARSNORMAL, "testData", oos.getBuffer(), context);

        ios = tarscore.TarsInputStream(rsp.buffer());
        ret = ios.read(EnoStatus, 0, True);
        rsp = ios.read(TestRsp, 2, True);

        return (ret, rsp);

    def testCost(self, text, context = tarscore.mapcls_context()):
        oos = tarscore.TarsOutputStream();
        oos.write(CostReq, 1, text);

        rsp = self.prx.tars_invoke(tarsconst.TARSNORMAL, "testCost", oos.getBuffer(), context);

        ios = tarscore.TarsInputStream(rsp.buffer());
        ret = ios.read(tarscore.int32, 0, True);
        serverUs = ios.read(tarscore.int64, 2, True);

        return (ret, serverUs);

    def fetchCost(self, req, context = tarscore.mapcls_context()):
        oos = tarscore.TarsOutputStream();
        oos.write(FetchReq, 1, req);

        rsp = self.prx.tars_invoke(tarsconst.TARSNORMAL, "fetchCost", oos.getBuffer(), context);

        ios = tarscore.TarsInputStream(rsp.buffer());
        ret = ios.read(tarscore.int32, 0, True);
        rsp = ios.read(FetchRsp, 2, True);

        return (ret, rsp);

    def async_add(self,callback,a, b, context = tarscore.mapcls_context()):
        oos = tarscore.TarsOutputStream();
        oos.write(tarscore.int32, 1, a);
        oos.write(tarscore.int32, 2, b);

        self.prx.tars_invoke_async(tarsconst.TARSNORMAL, "add", oos.getBuffer(), context,callback);

    def async_test(self,callback,req, context = tarscore.mapcls_context()):
        oos = tarscore.TarsOutputStream();
        oos.write(TestReq, 1, req);

        self.prx.tars_invoke_async(tarsconst.TARSNORMAL, "test", oos.getBuffer(), context,callback);

    def async_testParams(self,callback,a, req, itemReq, context = tarscore.mapcls_context()):
        oos = tarscore.TarsOutputStream();
        oos.write(tarscore.int32, 1, a);
        oos.write(TestReq, 2, req);
        oos.write(DataItem, 3, itemReq);

        self.prx.tars_invoke_async(tarsconst.TARSNORMAL, "testParams", oos.getBuffer(), context,callback);

    def async_testData(self,callback,req, context = tarscore.mapcls_context()):
        oos = tarscore.TarsOutputStream();
        oos.write(TestReq, 1, req);

        self.prx.tars_invoke_async(tarsconst.TARSNORMAL, "testData", oos.getBuffer(), context,callback);

    def async_testCost(self,callback,text, context = tarscore.mapcls_context()):
        oos = tarscore.TarsOutputStream();
        oos.write(CostReq, 1, text);

        self.prx.tars_invoke_async(tarsconst.TARSNORMAL, "testCost", oos.getBuffer(), context,callback);

    def async_fetchCost(self,callback,req, context = tarscore.mapcls_context()):
        oos = tarscore.TarsOutputStream();
        oos.write(FetchReq, 1, req);

        self.prx.tars_invoke_async(tarsconst.TARSNORMAL, "fetchCost", oos.getBuffer(), context,callback);


#servant for server 
class Hello (Servant):
    def onDispatch(self,current ,response):
        func_name = current.getFuncName()
        if func_name == "add":
            if current.getRequestVersion() == tarsconst.WUPVERSION:
                _is = tarscore.TarsUniPacket();
                _is.decode( current.getRequestBuffer());
                a = _is.get(tarscore.int32, 'a', True,tarscore.int32());
                b = _is.get(tarscore.int32, 'b', True,tarscore.int32());
                
                _ret = self.add(a,b, current);
                
                if current.isResponse():
                    _os = tarscore.TarsUniPacket() ;
                    _os.put(tarscore.int32, '',_ret);
                    response.assign(_os.encode());
                return tarsconst.TARSSERVERSUCCESS;
            
            elif current.getRequestVersion() == tarsconst.JSONVERSION:
                _is = tarscore.JsonInputStream( json.loads(current.getRequestBuffer()));
                a = _is.read(tarscore.int32, 'a', True,tarscore.int32());
                b = _is.read(tarscore.int32, 'b', True,tarscore.int32());
                
                _ret = self.add(a,b, current);
                
                if current.isResponse():
                    _os = tarscore.JsonOutputStream() ;
                    _os.write(tarscore.int32, '',_ret);
                    response.assign(_os.getBuffer());
                return tarsconst.TARSSERVERSUCCESS;
            
            elif current.getRequestVersion() == tarsconst.TARSVERSION:
                _is = tarscore.TarsInputStream(current.getRequestBuffer());
                a = _is.read(tarscore.int32, 1, True,tarscore.int32());
                b = _is.read(tarscore.int32, 2, True,tarscore.int32());
                
                _ret = self.add(a,b, current);
                
                if current.isResponse():
                    _os = tarscore.TarsOutputStream() ;
                    _os.write(tarscore.int32, 0,_ret);
                    response.assign(_os.getBuffer());
                return tarsconst.TARSSERVERSUCCESS;

        elif func_name == "fetchCost":
            if current.getRequestVersion() == tarsconst.WUPVERSION:
                _is = tarscore.TarsUniPacket();
                _is.decode( current.getRequestBuffer());
                req = _is.get(FetchReq, 'req', True,FetchReq());
                rsp = _is.get(FetchRsp, 'rsp', False,FetchRsp());
                
                _ret = self.fetchCost(req,rsp, current);
                
                if current.isResponse():
                    _os = tarscore.TarsUniPacket() ;
                    _os.put(tarscore.int32, '',_ret);
                    _os.put(FetchRsp, 'rsp',rsp);
                    response.assign(_os.encode());
                return tarsconst.TARSSERVERSUCCESS;
            
            elif current.getRequestVersion() == tarsconst.JSONVERSION:
                _is = tarscore.JsonInputStream( json.loads(current.getRequestBuffer()));
                req = _is.read(FetchReq, 'req', True,FetchReq());
                rsp = _is.read(FetchRsp, 'rsp', False,FetchRsp());
                
                _ret = self.fetchCost(req,rsp, current);
                
                if current.isResponse():
                    _os = tarscore.JsonOutputStream() ;
                    _os.write(tarscore.int32, '',_ret);
                    _os.write(FetchRsp, 'rsp',rsp);
                    response.assign(_os.getBuffer());
                return tarsconst.TARSSERVERSUCCESS;
            
            elif current.getRequestVersion() == tarsconst.TARSVERSION:
                _is = tarscore.TarsInputStream(current.getRequestBuffer());
                req = _is.read(FetchReq, 1, True,FetchReq());
                rsp = _is.read(FetchRsp, 2, False,FetchRsp());
                
                _ret = self.fetchCost(req,rsp, current);
                
                if current.isResponse():
                    _os = tarscore.TarsOutputStream() ;
                    _os.write(tarscore.int32, 0,_ret);
                    _os.write(FetchRsp, 2,rsp);
                    response.assign(_os.getBuffer());
                return tarsconst.TARSSERVERSUCCESS;

        elif func_name == "test":
            if current.getRequestVersion() == tarsconst.WUPVERSION:
                _is = tarscore.TarsUniPacket();
                _is.decode( current.getRequestBuffer());
                req = _is.get(TestReq, 'req', True,TestReq());
                rsp = _is.get(TestRsp, 'rsp', False,TestRsp());
                
                _ret = self.test(req,rsp, current);
                
                if current.isResponse():
                    _os = tarscore.TarsUniPacket() ;
                    _os.put(tarscore.int32, '',_ret);
                    _os.put(TestRsp, 'rsp',rsp);
                    response.assign(_os.encode());
                return tarsconst.TARSSERVERSUCCESS;
            
            elif current.getRequestVersion() == tarsconst.JSONVERSION:
                _is = tarscore.JsonInputStream( json.loads(current.getRequestBuffer()));
                req = _is.read(TestReq, 'req', True,TestReq());
                rsp = _is.read(TestRsp, 'rsp', False,TestRsp());
                
                _ret = self.test(req,rsp, current);
                
                if current.isResponse():
                    _os = tarscore.JsonOutputStream() ;
                    _os.write(tarscore.int32, '',_ret);
                    _os.write(TestRsp, 'rsp',rsp);
                    response.assign(_os.getBuffer());
                return tarsconst.TARSSERVERSUCCESS;
            
            elif current.getRequestVersion() == tarsconst.TARSVERSION:
                _is = tarscore.TarsInputStream(current.getRequestBuffer());
                req = _is.read(TestReq, 1, True,TestReq());
                rsp = _is.read(TestRsp, 2, False,TestRsp());
                
                _ret = self.test(req,rsp, current);
                
                if current.isResponse():
                    _os = tarscore.TarsOutputStream() ;
                    _os.write(tarscore.int32, 0,_ret);
                    _os.write(TestRsp, 2,rsp);
                    response.assign(_os.getBuffer());
                return tarsconst.TARSSERVERSUCCESS;

        elif func_name == "testCost":
            if current.getRequestVersion() == tarsconst.WUPVERSION:
                _is = tarscore.TarsUniPacket();
                _is.decode( current.getRequestBuffer());
                text = _is.get(CostReq, 'text', True,CostReq());
                serverUs = _is.get(tarscore.int64, 'serverUs', False,tarscore.int64());
                
                _ret = self.testCost(text,serverUs, current);
                
                if current.isResponse():
                    _os = tarscore.TarsUniPacket() ;
                    _os.put(tarscore.int32, '',_ret);
                    _os.put(tarscore.int64, 'serverUs',serverUs.value);
                    response.assign(_os.encode());
                return tarsconst.TARSSERVERSUCCESS;
            
            elif current.getRequestVersion() == tarsconst.JSONVERSION:
                _is = tarscore.JsonInputStream( json.loads(current.getRequestBuffer()));
                text = _is.read(CostReq, 'text', True,CostReq());
                serverUs = _is.read(tarscore.int64, 'serverUs', False,tarscore.int64());
                
                _ret = self.testCost(text,serverUs, current);
                
                if current.isResponse():
                    _os = tarscore.JsonOutputStream() ;
                    _os.write(tarscore.int32, '',_ret);
                    _os.write(tarscore.int64, 'serverUs',serverUs.value);
                    response.assign(_os.getBuffer());
                return tarsconst.TARSSERVERSUCCESS;
            
            elif current.getRequestVersion() == tarsconst.TARSVERSION:
                _is = tarscore.TarsInputStream(current.getRequestBuffer());
                text = _is.read(CostReq, 1, True,CostReq());
                serverUs = _is.read(tarscore.int64, 2, False,tarscore.int64());
                
                _ret = self.testCost(text,serverUs, current);
                
                if current.isResponse():
                    _os = tarscore.TarsOutputStream() ;
                    _os.write(tarscore.int32, 0,_ret);
                    _os.write(tarscore.int64, 2,serverUs.value);
                    response.assign(_os.getBuffer());
                return tarsconst.TARSSERVERSUCCESS;

        elif func_name == "testData":
            if current.getRequestVersion() == tarsconst.WUPVERSION:
                _is = tarscore.TarsUniPacket();
                _is.decode( current.getRequestBuffer());
                req = _is.get(TestReq, 'req', True,TestReq());
                rsp = _is.get(TestRsp, 'rsp', False,TestRsp());
                
                _ret = self.testData(req,rsp, current);
                
                if current.isResponse():
                    _os = tarscore.TarsUniPacket() ;
                    _os.put(EnoStatus, '',_ret);
                    _os.put(TestRsp, 'rsp',rsp);
                    response.assign(_os.encode());
                return tarsconst.TARSSERVERSUCCESS;
            
            elif current.getRequestVersion() == tarsconst.JSONVERSION:
                _is = tarscore.JsonInputStream( json.loads(current.getRequestBuffer()));
                req = _is.read(TestReq, 'req', True,TestReq());
                rsp = _is.read(TestRsp, 'rsp', False,TestRsp());
                
                _ret = self.testData(req,rsp, current);
                
                if current.isResponse():
                    _os = tarscore.JsonOutputStream() ;
                    _os.write(EnoStatus, '',_ret);
                    _os.write(TestRsp, 'rsp',rsp);
                    response.assign(_os.getBuffer());
                return tarsconst.TARSSERVERSUCCESS;
            
            elif current.getRequestVersion() == tarsconst.TARSVERSION:
                _is = tarscore.TarsInputStream(current.getRequestBuffer());
                req = _is.read(TestReq, 1, True,TestReq());
                rsp = _is.read(TestRsp, 2, False,TestRsp());
                
                _ret = self.testData(req,rsp, current);
                
                if current.isResponse():
                    _os = tarscore.TarsOutputStream() ;
                    _os.write(EnoStatus, 0,_ret);
                    _os.write(TestRsp, 2,rsp);
                    response.assign(_os.getBuffer());
                return tarsconst.TARSSERVERSUCCESS;

        elif func_name == "testParams":
            if current.getRequestVersion() == tarsconst.WUPVERSION:
                _is = tarscore.TarsUniPacket();
                _is.decode( current.getRequestBuffer());
                a = _is.get(tarscore.int32, 'a', True,tarscore.int32());
                req = _is.get(TestReq, 'req', True,TestReq());
                itemReq = _is.get(DataItem, 'itemReq', True,DataItem());
                itemRsp = _is.get(DataItem, 'itemRsp', False,DataItem());
                rsp = _is.get(TestRsp, 'rsp', False,TestRsp());
                c = _is.get(tarscore.string, 'c', False,tarscore.string());
                
                _ret = self.testParams(a,req,itemReq,itemRsp,rsp,c, current);
                
                if current.isResponse():
                    _os = tarscore.TarsUniPacket() ;
                    _os.put(tarscore.int32, '',_ret);
                    _os.put(DataItem, 'itemRsp',itemRsp);
                    _os.put(TestRsp, 'rsp',rsp);
                    _os.put(tarscore.string, 'c',c.value);
                    response.assign(_os.encode());
                return tarsconst.TARSSERVERSUCCESS;
            
            elif current.getRequestVersion() == tarsconst.JSONVERSION:
                _is = tarscore.JsonInputStream( json.loads(current.getRequestBuffer()));
                a = _is.read(tarscore.int32, 'a', True,tarscore.int32());
                req = _is.read(TestReq, 'req', True,TestReq());
                itemReq = _is.read(DataItem, 'itemReq', True,DataItem());
                itemRsp = _is.read(DataItem, 'itemRsp', False,DataItem());
                rsp = _is.read(TestRsp, 'rsp', False,TestRsp());
                c = _is.read(tarscore.string, 'c', False,tarscore.string());
                
                _ret = self.testParams(a,req,itemReq,itemRsp,rsp,c, current);
                
                if current.isResponse():
                    _os = tarscore.JsonOutputStream() ;
                    _os.write(tarscore.int32, '',_ret);
                    _os.write(DataItem, 'itemRsp',itemRsp);
                    _os.write(TestRsp, 'rsp',rsp);
                    _os.write(tarscore.string, 'c',c.value);
                    response.assign(_os.getBuffer());
                return tarsconst.TARSSERVERSUCCESS;
            
            elif current.getRequestVersion() == tarsconst.TARSVERSION:
                _is = tarscore.TarsInputStream(current.getRequestBuffer());
                a = _is.read(tarscore.int32, 1, True,tarscore.int32());
                req = _is.read(TestReq, 2, True,TestReq());
                itemReq = _is.read(DataItem, 3, True,DataItem());
                itemRsp = _is.read(DataItem, 4, False,DataItem());
                rsp = _is.read(TestRsp, 5, False,TestRsp());
                c = _is.read(tarscore.string, 6, False,tarscore.string());
                
                _ret = self.testParams(a,req,itemReq,itemRsp,rsp,c, current);
                
                if current.isResponse():
                    _os = tarscore.TarsOutputStream() ;
                    _os.write(tarscore.int32, 0,_ret);
                    _os.write(DataItem, 4,itemRsp);
                    _os.write(TestRsp, 5,rsp);
                    _os.write(tarscore.string, 6,c.value);
                    response.assign(_os.getBuffer());
                return tarsconst.TARSSERVERSUCCESS;

        return tarsconst.TARSSERVERNOFUNCERR;

    @staticmethod
    def async_response_add( current, _ret):
        if current.getRequestVersion() == tarsconst.WUPVERSION:
            _os = tarscore.TarsUniPacket();
            _os.put(tarscore.int32, '',_ret);
            
            current.sendResponse(tarsconst.TARSSERVERSUCCESS, _os.encode());
        
        elif current.getRequestVersion() == tarsconst.JSONVERSION:
            _os = tarscore.JsonOutputStream();
            _os.write(tarscore.int32, '',_ret);
            
            current.sendResponse(tarsconst.TARSSERVERSUCCESS, _os.getBuffer());
        
        elif current.getRequestVersion() == tarsconst.TARSVERSION:
            _os = tarscore.TarsOutputStream();
            _os.write(tarscore.int32, 0,_ret);
            
            current.sendResponse(tarsconst.TARSSERVERSUCCESS, _os.getBuffer());

    @staticmethod
    def async_response_pushadd( current, _ret):
        if current.getRequestVersion() == tarsconst.WUPVERSION:
            _os = tarscore.TarsUniPacket();
            _os.put(tarscore.int32, '',_ret);
            
            current.sendPushResponse(tarsconst.TARSSERVERSUCCESS, "add", _os.encode());
        
        elif current.getRequestVersion() == tarsconst.JSONVERSION:
            _os = tarscore.JsonOutputStream();
            _os.write(tarscore.int32, '',_ret);
            
            current.sendPushResponse(tarsconst.TARSSERVERSUCCESS, "add", _os.getBuffer());
        
        elif current.getRequestVersion() == tarsconst.TARSVERSION:
            _os = tarscore.TarsOutputStream();
            _os.write(tarscore.int32, 0,_ret);
            
            current.sendPushResponse(tarsconst.TARSSERVERSUCCESS, "add", _os.getBuffer());

    @staticmethod
    def async_response_fetchCost( current, _ret, rsp):
        if current.getRequestVersion() == tarsconst.WUPVERSION:
            _os = tarscore.TarsUniPacket();
            _os.put(tarscore.int32, '',_ret);
            _os.put(FetchRsp, 'rsp',rsp);
            
            current.sendResponse(tarsconst.TARSSERVERSUCCESS, _os.encode());
        
        elif current.getRequestVersion() == tarsconst.JSONVERSION:
            _os = tarscore.JsonOutputStream();
            _os.write(tarscore.int32, '',_ret);
            _os.write(FetchRsp, 'rsp',rsp);
            
            current.sendResponse(tarsconst.TARSSERVERSUCCESS, _os.getBuffer());
        
        elif current.getRequestVersion() == tarsconst.TARSVERSION:
            _os = tarscore.TarsOutputStream();
            _os.write(tarscore.int32, 0,_ret);
            _os.write(FetchRsp, 2,rsp);
            
            current.sendResponse(tarsconst.TARSSERVERSUCCESS, _os.getBuffer());

    @staticmethod
    def async_response_pushfetchCost( current, _ret, rsp):
        if current.getRequestVersion() == tarsconst.WUPVERSION:
            _os = tarscore.TarsUniPacket();
            _os.put(tarscore.int32, '',_ret);
            _os.put(FetchRsp, 'rsp',rsp);
            
            current.sendPushResponse(tarsconst.TARSSERVERSUCCESS, "fetchCost", _os.encode());
        
        elif current.getRequestVersion() == tarsconst.JSONVERSION:
            _os = tarscore.JsonOutputStream();
            _os.write(tarscore.int32, '',_ret);
            _os.write(FetchRsp, 'rsp',rsp);
            
            current.sendPushResponse(tarsconst.TARSSERVERSUCCESS, "fetchCost", _os.getBuffer());
        
        elif current.getRequestVersion() == tarsconst.TARSVERSION:
            _os = tarscore.TarsOutputStream();
            _os.write(tarscore.int32, 0,_ret);
            _os.write(FetchRsp, 2,rsp);
            
            current.sendPushResponse(tarsconst.TARSSERVERSUCCESS, "fetchCost", _os.getBuffer());

    @staticmethod
    def async_response_test( current, _ret, rsp):
        if current.getRequestVersion() == tarsconst.WUPVERSION:
            _os = tarscore.TarsUniPacket();
            _os.put(tarscore.int32, '',_ret);
            _os.put(TestRsp, 'rsp',rsp);
            
            current.sendResponse(tarsconst.TARSSERVERSUCCESS, _os.encode());
        
        elif current.getRequestVersion() == tarsconst.JSONVERSION:
            _os = tarscore.JsonOutputStream();
            _os.write(tarscore.int32, '',_ret);
            _os.write(TestRsp, 'rsp',rsp);
            
            current.sendResponse(tarsconst.TARSSERVERSUCCESS, _os.getBuffer());
        
        elif current.getRequestVersion() == tarsconst.TARSVERSION:
            _os = tarscore.TarsOutputStream();
            _os.write(tarscore.int32, 0,_ret);
            _os.write(TestRsp, 2,rsp);
            
            current.sendResponse(tarsconst.TARSSERVERSUCCESS, _os.getBuffer());

    @staticmethod
    def async_response_pushtest( current, _ret, rsp):
        if current.getRequestVersion() == tarsconst.WUPVERSION:
            _os = tarscore.TarsUniPacket();
            _os.put(tarscore.int32, '',_ret);
            _os.put(TestRsp, 'rsp',rsp);
            
            current.sendPushResponse(tarsconst.TARSSERVERSUCCESS, "test", _os.encode());
        
        elif current.getRequestVersion() == tarsconst.JSONVERSION:
            _os = tarscore.JsonOutputStream();
            _os.write(tarscore.int32, '',_ret);
            _os.write(TestRsp, 'rsp',rsp);
            
            current.sendPushResponse(tarsconst.TARSSERVERSUCCESS, "test", _os.getBuffer());
        
        elif current.getRequestVersion() == tarsconst.TARSVERSION:
            _os = tarscore.TarsOutputStream();
            _os.write(tarscore.int32, 0,_ret);
            _os.write(TestRsp, 2,rsp);
            
            current.sendPushResponse(tarsconst.TARSSERVERSUCCESS, "test", _os.getBuffer());

    @staticmethod
    def async_response_testCost( current, _ret, serverUs):
        if current.getRequestVersion() == tarsconst.WUPVERSION:
            _os = tarscore.TarsUniPacket();
            _os.put(tarscore.int32, '',_ret);
            _os.put(tarscore.int64, 'serverUs',serverUs.value);
            
            current.sendResponse(tarsconst.TARSSERVERSUCCESS, _os.encode());
        
        elif current.getRequestVersion() == tarsconst.JSONVERSION:
            _os = tarscore.JsonOutputStream();
            _os.write(tarscore.int32, '',_ret);
            _os.write(tarscore.int64, 'serverUs',serverUs.value);
            
            current.sendResponse(tarsconst.TARSSERVERSUCCESS, _os.getBuffer());
        
        elif current.getRequestVersion() == tarsconst.TARSVERSION:
            _os = tarscore.TarsOutputStream();
            _os.write(tarscore.int32, 0,_ret);
            _os.write(tarscore.int64, 2,serverUs.value);
            
            current.sendResponse(tarsconst.TARSSERVERSUCCESS, _os.getBuffer());

    @staticmethod
    def async_response_pushtestCost( current, _ret, serverUs):
        if current.getRequestVersion() == tarsconst.WUPVERSION:
            _os = tarscore.TarsUniPacket();
            _os.put(tarscore.int32, '',_ret);
            _os.put(tarscore.int64, 'serverUs',serverUs.value);
            
            current.sendPushResponse(tarsconst.TARSSERVERSUCCESS, "testCost", _os.encode());
        
        elif current.getRequestVersion() == tarsconst.JSONVERSION:
            _os = tarscore.JsonOutputStream();
            _os.write(tarscore.int32, '',_ret);
            _os.write(tarscore.int64, 'serverUs',serverUs.value);
            
            current.sendPushResponse(tarsconst.TARSSERVERSUCCESS, "testCost", _os.getBuffer());
        
        elif current.getRequestVersion() == tarsconst.TARSVERSION:
            _os = tarscore.TarsOutputStream();
            _os.write(tarscore.int32, 0,_ret);
            _os.write(tarscore.int64, 2,serverUs.value);
            
            current.sendPushResponse(tarsconst.TARSSERVERSUCCESS, "testCost", _os.getBuffer());

    @staticmethod
    def async_response_testData( current, _ret, rsp):
        if current.getRequestVersion() == tarsconst.WUPVERSION:
            _os = tarscore.TarsUniPacket();
            _os.put(EnoStatus, '',_ret);
            _os.put(TestRsp, 'rsp',rsp);
            
            current.sendResponse(tarsconst.TARSSERVERSUCCESS, _os.encode());
        
        elif current.getRequestVersion() == tarsconst.JSONVERSION:
            _os = tarscore.JsonOutputStream();
            _os.write(EnoStatus, '',_ret);
            _os.write(TestRsp, 'rsp',rsp);
            
            current.sendResponse(tarsconst.TARSSERVERSUCCESS, _os.getBuffer());
        
        elif current.getRequestVersion() == tarsconst.TARSVERSION:
            _os = tarscore.TarsOutputStream();
            _os.write(EnoStatus, 0,_ret);
            _os.write(TestRsp, 2,rsp);
            
            current.sendResponse(tarsconst.TARSSERVERSUCCESS, _os.getBuffer());

    @staticmethod
    def async_response_pushtestData( current, _ret, rsp):
        if current.getRequestVersion() == tarsconst.WUPVERSION:
            _os = tarscore.TarsUniPacket();
            _os.put(EnoStatus, '',_ret);
            _os.put(TestRsp, 'rsp',rsp);
            
            current.sendPushResponse(tarsconst.TARSSERVERSUCCESS, "testData", _os.encode());
        
        elif current.getRequestVersion() == tarsconst.JSONVERSION:
            _os = tarscore.JsonOutputStream();
            _os.write(EnoStatus, '',_ret);
            _os.write(TestRsp, 'rsp',rsp);
            
            current.sendPushResponse(tarsconst.TARSSERVERSUCCESS, "testData", _os.getBuffer());
        
        elif current.getRequestVersion() == tarsconst.TARSVERSION:
            _os = tarscore.TarsOutputStream();
            _os.write(EnoStatus, 0,_ret);
            _os.write(TestRsp, 2,rsp);
            
            current.sendPushResponse(tarsconst.TARSSERVERSUCCESS, "testData", _os.getBuffer());

    @staticmethod
    def async_response_testParams( current, _ret, itemRsp, rsp, c):
        if current.getRequestVersion() == tarsconst.WUPVERSION:
            _os = tarscore.TarsUniPacket();
            _os.put(tarscore.int32, '',_ret);
            _os.put(DataItem, 'itemRsp',itemRsp);
            _os.put(TestRsp, 'rsp',rsp);
            _os.put(tarscore.string, 'c',c.value);
            
            current.sendResponse(tarsconst.TARSSERVERSUCCESS, _os.encode());
        
        elif current.getRequestVersion() == tarsconst.JSONVERSION:
            _os = tarscore.JsonOutputStream();
            _os.write(tarscore.int32, '',_ret);
            _os.write(DataItem, 'itemRsp',itemRsp);
            _os.write(TestRsp, 'rsp',rsp);
            _os.write(tarscore.string, 'c',c.value);
            
            current.sendResponse(tarsconst.TARSSERVERSUCCESS, _os.getBuffer());
        
        elif current.getRequestVersion() == tarsconst.TARSVERSION:
            _os = tarscore.TarsOutputStream();
            _os.write(tarscore.int32, 0,_ret);
            _os.write(DataItem, 4,itemRsp);
            _os.write(TestRsp, 5,rsp);
            _os.write(tarscore.string, 6,c.value);
            
            current.sendResponse(tarsconst.TARSSERVERSUCCESS, _os.getBuffer());

    @staticmethod
    def async_response_pushtestParams( current, _ret, itemRsp, rsp, c):
        if current.getRequestVersion() == tarsconst.WUPVERSION:
            _os = tarscore.TarsUniPacket();
            _os.put(tarscore.int32, '',_ret);
            _os.put(DataItem, 'itemRsp',itemRsp);
            _os.put(TestRsp, 'rsp',rsp);
            _os.put(tarscore.string, 'c',c.value);
            
            current.sendPushResponse(tarsconst.TARSSERVERSUCCESS, "testParams", _os.encode());
        
        elif current.getRequestVersion() == tarsconst.JSONVERSION:
            _os = tarscore.JsonOutputStream();
            _os.write(tarscore.int32, '',_ret);
            _os.write(DataItem, 'itemRsp',itemRsp);
            _os.write(TestRsp, 'rsp',rsp);
            _os.write(tarscore.string, 'c',c.value);
            
            current.sendPushResponse(tarsconst.TARSSERVERSUCCESS, "testParams", _os.getBuffer());
        
        elif current.getRequestVersion() == tarsconst.TARSVERSION:
            _os = tarscore.TarsOutputStream();
            _os.write(tarscore.int32, 0,_ret);
            _os.write(DataItem, 4,itemRsp);
            _os.write(TestRsp, 5,rsp);
            _os.write(tarscore.string, 6,c.value);
            
            current.sendPushResponse(tarsconst.TARSSERVERSUCCESS, "testParams", _os.getBuffer());


    def add(self,a,b,current):
        raise NotImplementedError(); 

    def fetchCost(self,req,rsp,current):
        raise NotImplementedError(); 

    def test(self,req,rsp,current):
        raise NotImplementedError(); 

    def testCost(self,text,serverUs,current):
        raise NotImplementedError(); 

    def testData(self,req,rsp,current):
        raise NotImplementedError(); 

    def testParams(self,a,req,itemReq,itemRsp,rsp,c,current):
        raise NotImplementedError(); 



