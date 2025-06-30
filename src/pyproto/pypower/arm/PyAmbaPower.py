
from m5.params import *
from m5.proxy import *
from m5.util.fdthelper import *

from m5.objects import *
from m5.SimObject import cxxMethod
from m5.objects.PowerState import PowerState
class PyAmbaPowerState(PyPowerState):
    type = "PyAmbaPowerState"
    abstract = False
    cxx_header = "pyproto/pypower/arm/py_amba_power.hh"
    cxx_class = "gem5::PyAmbaPowerState"
    @cxxMethod
    def cpuResume(self):
        #resume an associated CPU
        pass
    @cxxMethod
    def cpuSuspend(self):
        #Suspend an associated CPU
        pass
    @cxxMethod
    def cpuReset(self):
        #call a Reset Fault in an associted CPU
        pass
 
    def setStandByWfi(self):
        """"
            called when an associated CPU reach a WFI
        """
        print("default setStandByWfi")

    def clearStandByWfi(self):
        """"
            called when an associated CPU leave a WFI
        """
        print("default cleaStandByWfi")
        pass

    def setWakeRequest(self):
        """"
            Triggered by the GIC when GICR_WAKER.ProcessorSleep is 1
            return True if the core need to be reset before resuming execution
        """
        print("default setWakeRequest")
        return False

    def clearWakeRequest(self):
        """
            Triggered by the GIC when GICR_WAKER.ProcessorSleep becomes 0
        """
        print("default clearWakeRequest")
        pass