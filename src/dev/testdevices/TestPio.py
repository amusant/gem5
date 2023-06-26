

from m5.params import *
from m5.proxy import *
from m5.util.fdthelper import *

from m5.objects.Device import BasicPioDevice
from m5.SimObject import cxxMethod

class TestPioDevice(BasicPioDevice):
    type = "TestPioDevice"
    abstract = False
    cxx_header = "dev/testdevices/testpio.hh"
    cxx_class = "gem5::TestPioDevice"
    pio_size=Param.Addr("Device Size")
    #from BasicPioDevice
    #pio_addr = Param.Addr("Device Address")
    #pio_latency = Param.Latency("100ns", "Programmed IO latency")
    #From Pio device
    #pio = ResponsePort("Programmed I/O port")
    #system = Param.System(Parent.any, "System this device is part of")

    #def generateBasicPioDeviceNode(
    #    self, state, name, pio_addr, size, interrupts=None
    #)
    def handlePacket(self,pio_packet):
        print("Default behavio for handlePacket")
        
    @cxxMethod
    def tryHandlePacket(self,addr,data,size,write):
        pass


class TestMaDevice(TestPioDevice):
    type = "TestMaDevice"
    abstract = False
    cxx_header = "dev/testdevices/testma.hh"
    cxx_class = "gem5::TestMaDevice"
    ma = RequestPort("MA port")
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
    @cxxMethod
    def maWrite(self,addr,data):
        pass
    @cxxMethod
    def maWrite(self,addr,data):
        pass