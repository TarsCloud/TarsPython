"""Tars codecs, including the historical module spelling for existing clients."""
import sys
from . import tup

wup = tup
sys.modules[__name__ + ".wup"] = tup
