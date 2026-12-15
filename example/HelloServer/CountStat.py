
from Test.Hello import *
from tars.kernel import TC_Common

class CountStat:
    def __init__(self):
        self._count = 0

        self._timeFirst = 0;
        self._timeCuurent = 0
        self._name = ""

    def addCount(self):
        if self._count == 0:
            self._timeFirst = TC_Common.now2us();
            print(self._name ," begin:" , self._timeFirst) ;

        self._count = self._count + 1
        if self._count % 1000 == 0:
            self._timeCuurent = TC_Common.now2us();
            print( self._name , " count:" , self._count , "|_timeCurrent=" , self._timeCuurent , "|_timeFirst=" , self._timeFirst , "|timediff=" , (self._timeCuurent - self._timeFirst) / 1000, "(ms)|con=", 1.0*self._count*1000000/((self._timeCuurent - self._timeFirst)) , "|avg=" , float(self._timeCuurent - self._timeFirst) / self._count , "(us)"  )

g_countTars = CountStat()
g_countTars._name = "tars"

def toCostItem(stat):
    item = CostItem()

    item.count = stat._count;
    item.timeFirst = stat._timeFirst;
    item.timeCuurent = stat._timeCuurent;

    if (stat._count != 0):
        item.avg = (stat._timeCuurent - stat._timeFirst) / stat._count;

    return item;