#!/usr/bin/env python
import time;
import datetime
import threading
import platform

import sys
class tools:
    @staticmethod
    def printHex(buff):
        count = 0;
        for c in buff:
            sys.stdout.write("0X%02X " % (c));
            count += 1;
            if count % 16 == 0:
                sys.stdout.write("\n");
        sys.stdout.write("\n");
        sys.stdout.flush();

    ten_pow_n = [1,10,100,1000,10000,100000,1000000,10000000,100000000,1000000000,10000000000,100000000000,1000000000000,10000000000000,100000000000000,1000000000000000];
    @staticmethod
    def tars_dftol(x, d):
        if x >= 0:
            return int((tools.ten_pow_n[d]*x) + 0.5);
        else:
            return int((tools.ten_pow_n[d]*x) - 0.5);

    @staticmethod
    def tars_ltodf(x, d):
        return (x + 0.0) / tools.ten_pow_n[d];

    @staticmethod
    def bin2str(buff):
        hex_str = "";
        for c in buff:
            hex_str =hex_str + "%02X " % (c);
        return hex_str;

    @staticmethod
    def str2bin(hexstr):
        return bytes(bytearray.fromhex(hexstr))

    @staticmethod
    def is_linux():
        return platform.system() == 'Linux'


class IdGen:
    _atomic = 0;
    _last_time_format = 0;
    _mutex = threading.Lock()

    @staticmethod
    def next_id():
        with IdGen._mutex:
            now =  datetime.datetime.now();
            time_format = now.strftime('%Y%m%d-%H%M%S-')
            if IdGen._last_time_format != time_format:
                IdGen._atomic = 0;
            IdGen._atomic += 1;
            #time.sleep(2);

            IdGen._last_time_format = time_format;
            id =  IdGen._last_time_format + "%03d" % IdGen._atomic;
        return id;

