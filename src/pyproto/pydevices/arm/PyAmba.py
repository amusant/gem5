
from m5.params import *
from m5.proxy import *
from m5.util.fdthelper import *

from m5.objects.PyPio import PyPioDevice,PyDmaDevice
from m5.SimObject import cxxMethod

class PyAmbaPioDevice(PyPioDevice):
    type = "PyAmbaPioDevice"
    abstract = False
    cxx_header = "pyproto/pydevices/arm/py_amba.hh"
    cxx_class = "gem5::PyAmbaPioDevice"
    amba_id = Param.UInt32("ID of AMBA device for kernel detection")


class PyAmbaIntDevice(PyAmbaPioDevice):
    type = "PyAmbaIntDevice"
    abstract = False
    cxx_header = "pyproto/pydevices/arm/py_amba.hh"
    cxx_class = "gem5::PyAmbaIntDevice"
    interrupt = Param.ArmInterruptPin("Interrupt that connects to GIC")
    @cxxMethod
    def raiseInt(self):
        pass
    @cxxMethod
    def clearInt(self):
        pass
    @cxxMethod
    def isIntActive(self):
        pass

class PyAmbaDmaDevice(PyDmaDevice):
    type = "PyAmbaDmaDevice"
    abstract = False
    cxx_header ="pyproto/pydevices/arm/py_amba.hh"
    cxx_class = "gem5::PyAmbaDmaDevice"
    
    amba_id = Param.UInt32("ID of AMBA device for kernel detection")
    

class PyAmbaDevice(PyAmbaDmaDevice):
    type = "PyAmbaDevice"
    abstract = False
    cxx_header ="pyproto/pydevices/arm/py_amba.hh"
    cxx_class = "gem5::PyAmbaDevice"
    
    interrupt = Param.ArmInterruptPin("Interrupt that connects to GIC")
    amba_id = Param.UInt32("ID of AMBA device for kernel detection")
    
    @cxxMethod
    def raiseInt(self):
        pass
    @cxxMethod
    def clearInt(self):
        pass
    @cxxMethod
    def isIntActive(self):
        pass