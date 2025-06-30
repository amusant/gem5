

from m5.params import *
from m5.proxy import *
from m5.util.fdthelper import *

from m5.objects.Device import BasicPioDevice
from m5.SimObject import cxxMethod



class PyPioDevice(BasicPioDevice):
    type = "PyPioDevice"
    abstract = False
    cxx_header = "pyproto/pydevices/py_pio.hh"
    cxx_class = "gem5::PyPioDevice"
    #from BasicPioDevice
    #   pio_addr = Param.Addr("Device Address")
    #   pio_latency = Param.Latency("100ns", "Programmed IO latency")
    pio_size=Param.Addr("Device Size")
    
    #these are serialized variable that can be modified from python
    regs=Param.RegDict({},"Device registers")
    saved=Param.StrDict({},"Device saved strings")
    
    #From Pio device
    #   pio = ResponsePort("Programmed I/O port")
    #   system = Param.System(Parent.any, "System this device is part of")

    #def generateBasicPioDeviceNode(
    #    self, state, name, pio_addr, size, interrupts=None
    #)
    def startup(self):
        pass
    
    def read(self,daddr,data,secure):
        print(self,"Default behavior for read")

    def write(self,daddr,data,secure):
        print(self,"Default behavior for write")

class PyDmaDevice(PyPioDevice):
    type = "PyDmaDevice"
    abstract = False
    cxx_header = "pyproto/pydevices/py_dma.hh"
    cxx_class = "gem5::PyDmaDevice"
    dma = RequestPort("DMA port")
    sid = Param.Unsigned(
        0,
        "Stream identifier used by an IOMMU to distinguish amongst "
        "several devices attached to it",
    )
    ssid = Param.Unsigned(
        0,
        "Substream identifier used by an IOMMU to distinguish amongst "
        "several devices attached to it",
    )
    uncacheable_dma=Param.Bool(True,"DMA access are un cacheable")
    @cxxMethod
    def dmaWrite(self,addr,data,secure):
        pass
    @cxxMethod
    def dmaRead(self,addr,data,secure):
        pass