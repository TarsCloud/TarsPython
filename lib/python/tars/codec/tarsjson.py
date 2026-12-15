#!/usr/bin/env python
# -*- coding: utf-8 -*-
from tars.exception import *;
import json

class TarsJsonEncoder(json.JSONEncoder):
    def default(self, obj):
        if hasattr(obj,'toJsonString'):
            return obj.toJsonString()
        else:
            return json.JSONEncoder.default(self, obj)

class JsonOutputStream(object):
    def __init__(self):
        self._json_dict = {}

    def set_data(self,json_dict):
        self._json_dict = json_dict

    @staticmethod
    def wirteitem(coder , item ):
        #map
        if coder.__tars_index__ == 8:
            dit = {}
            for k, v in item.items():
                # print("k", type(k), k, coder.ktype)
                # print("v", type(v), v, coder.vtype)

                tk = JsonOutputStream.wirteitem(coder.ktype, k)
                tv = JsonOutputStream.wirteitem(coder.vtype, v)
                dit[tk] = tv
            return dit
        #vector
        elif coder.__tars_index__ == 9:
            arr = []
            for v in item:
                # tmp = JsonOutputStream()
                # coder.vtype.writeToJson(tmp, item)
                tv = JsonOutputStream.wirteitem(coder.vtype, v)
                arr.append(tv)
            return arr
        elif coder.__tars_index__ == 1011:
            tmp = JsonOutputStream()
            coder.writeToJson(tmp,item);
            return tmp._json_dict
        else :
            return item

    def __writeMap(self, coder, tag, value):
        dit = {}
        for k , v in value.items():
            # print("k", type(k) ,k, coder.ktype)
            # print("v", type(v) ,v, coder.vtype)
            tk = JsonOutputStream.wirteitem(coder.ktype, k)
            tv = JsonOutputStream.wirteitem(coder.vtype, v)
            dit[tk] = tv
        self._json_dict[tag] = dit

    def __writeVector(self, coder, tag, value):
        arr = []
        for item in value:
            arr.append(JsonOutputStream.wirteitem(coder.vtype, item) )
        self._json_dict[tag] = arr

    def __writeStruct(self, coder, tag, value):
        tmp = JsonOutputStream()
        coder.writeToJson(tmp,value );
        self._json_dict[tag] = tmp._json_dict

    def write(self, coder, tag, value):
        if coder.__tars_index__ == 8:
            self.__writeMap(coder, tag, value);
        elif coder.__tars_index__ == 9:
            self.__writeVector(coder, tag, value);
        elif coder.__tars_index__ == 1011:
            self.__writeStruct(coder, tag, value);
        else:
            self._json_dict[tag] = value

    def toString(self):
        return json.dumps(self._json_dict);

    def getBuffer(self):
        return self.toString().encode()

class JsonInputStream(object):
    def __init__(self, json_dict):
        self._json_dict = json_dict

    @staticmethod
    def readitem(coder , item , require, default=None):
        #map
        if coder.__tars_index__ == 8:
            dit = {}
            for k, v in item.items():
                tk = JsonInputStream.readitem(coder.ktype, k,True)
                tv = JsonInputStream.readitem(coder.vtype, v,True)
                dit[tk] = tv
            return dit
        #vector
        elif coder.__tars_index__ == 9:
            arr = []
            for v in item:
                tv = JsonInputStream.readitem(coder.vtype, v , True)
                arr.append(tv)
            return arr
        #struct
        elif coder.__tars_index__ == 1011:
            tmp = JsonInputStream(item)
            return coder.readFromJson(tmp)
        else :
            return item

    def __readStruct(self, coder, tag, require, default=None):

        if tag not in self._json_dict:
            if require:
                raise TarsTarsDecodeRequireNotExist("require field not exist, tag: %s" % tag);
            else:
                return default
        item = self._json_dict[tag]
        tmp = JsonInputStream(item)
        value = coder.readFromJson(tmp);
        return value;

    def __readVector(self, coder, tag, require, default=None):
        if tag not in self._json_dict:
            if require:
                raise TarsTarsDecodeRequireNotExist("require field not exist, tag: %s" % tag);
            else:
                return default

        v_item = self._json_dict[tag]
        values = coder();
        for key in v_item:
            v = JsonInputStream.readitem(coder.vtype,key,True);
            values.append(v);
        return values;

    def __readMap(self, coder, tag, require, default=None):
        if tag not in self._json_dict:
            if require:
                raise TarsTarsDecodeRequireNotExist("require field not exist, tag: %s" % tag);
            else:
                return default

        m_item = self._json_dict[tag]
        omap = coder();
        print("readm map m_item:" ,m_item )
        for key, value in m_item.items():
            print("readm ktype:", coder.ktype )
            print("readm vtype:", coder.vtype )

            k = JsonInputStream.readitem(coder.ktype,key,True);
            v = JsonInputStream.readitem(coder.vtype,value,True);
            omap[k] = v;
        return omap;


    def read(self, coder, tag, require, default=None):
        if coder.__tars_index__ == 13:
            return self.__readBytes(tag, require, default);
        elif coder.__tars_index__ == 8:
            return self.__readMap(coder, tag, require, default);
        elif coder.__tars_index__ == 9:
            return self.__readVector(coder, tag, require, default);
        elif coder.__tars_index__ == 1011:
            return self.__readStruct(coder, tag, require, default);
        else :
            if tag not in self._json_dict:
                if require:
                    raise TarsTarsDecodeRequireNotExist("require field not exist, tag: %s" % tag);
                else:
                    return default

            return self._json_dict[tag]

