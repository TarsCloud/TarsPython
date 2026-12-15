#!/usr/bin/env python
import sys
import os

from tars.kernel import logger

def findcaller(func):
    def wrapper(*args ,caller='' , sep = ' ' ):
        filename =  sys._getframe(1).f_code.co_filename
        funcname =  sys._getframe(1).f_code.co_name
        lineno = sys._getframe(1).f_lineno
        caller = f'{os.path.basename(filename)}.{funcname}.{lineno}'
        func(*args,caller=caller,sep=sep)

    return wrapper

class Logger():
    @staticmethod
    @findcaller
    def roll(*args, caller='' , sep = ' '):
        logger.roll(*args,caller=caller,  sep=sep)

    @staticmethod
    @findcaller
    def day(*args, caller='' , sep = ' '):
        logger.day(*args,caller=caller, sep=sep)

if __name__ == '__main__':
   # a = Logger();
    Logger.roll('debug log')

