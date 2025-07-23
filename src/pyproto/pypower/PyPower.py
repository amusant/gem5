
from m5.params import *
from m5.proxy import *
from m5.util.fdthelper import *

from m5.objects import *
from m5.SimObject import cxxMethod,PyBindMethod
from m5.objects.PowerState import PowerState
from m5.objects.PySimObject import PySimObject

class PyPowerState(PowerState,metaclass=PySimObject):
    type = "PyPowerState"
    abstract = False
    cxx_header = "pyproto/pypower/py_power.hh"
    cxx_class = "gem5::PyPowerState"
    cxx_exports = [
        PyBindMethod("pySet"),
    ]
    
    def set(self,pwrState):
        return self.pySet(pwrState)
    @cxxMethod
    def get(self):
        #Access the current powerstate
        pass
    
    def updateCallback(self):
        #this function is called when power stated is updated
        pass