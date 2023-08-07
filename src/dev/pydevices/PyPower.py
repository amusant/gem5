
from m5.params import *
from m5.proxy import *
from m5.util.fdthelper import *

from m5.objects import *
from m5.SimObject import cxxMethod
from m5.objects.PowerState import PowerState
class PyPowerState(PowerState):
    type = "PyPowerState"
    abstract = False
    cxx_header = "dev/pydevices/py_power.hh"
    cxx_class = "gem5::PyPowerState"
    @cxxMethod
    def set(pwrState):
        pass
    @cxxMethod
    def get():
        pass