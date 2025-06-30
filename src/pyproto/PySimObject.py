from m5.params import *
from m5.proxy import *
from m5.util.fdthelper import *

from m5.SimObject import cxxMethod,SimObject

class PySimObject(SimObject):
    type = "PySimObject"
    abstract = True
    cxx_header = "pyproto/py_sim_object.hh"
    cxx_class = "gem5::PySimObject"