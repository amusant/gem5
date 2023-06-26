
from m5.params import *
from m5.proxy import *
from m5.util.fdthelper import *

from m5.objects.TestPio import TestPioDevice,TestMaDevice
from m5.SimObject import cxxMethod

class TestAmbaPioDevice(TestPioDevice):
    type = "TestAmbaPioDevice"
    abstract = False
    cxx_header = "dev/testdevices/arm/testamba.hh"
    cxx_class = "gem5::TestAmbaPioDevice"
    amba_id = Param.UInt32("ID of AMBA device for kernel detection")


class TestAmbaIntDevice(TestAmbaPioDevice):
    type = "TestAmbaIntDevice"
    abstract = False
    cxx_header = "dev/testdevices/arm/testamba.hh"
    cxx_class = "gem5::TestAmbaIntDevice"
    interrupt = Param.ArmInterruptPin("Interrupt that connects to GIC")
    int_delay = Param.Latency(
        "100ns", "Time between action and interrupt generation by device"
    )
    @cxxMethod
    def triggerInt(self):
        pass


class TestAmbaDevice(TestMaDevice):
    type = "TestAmbaDevice"
    abstract = False
    cxx_header ="dev/testdevices/arm/testamba.hh"
    cxx_class = "gem5::TestAmbaDevice"
    
    interrupt = Param.ArmInterruptPin("Interrupt that connects to GIC")
    amba_id = Param.UInt32("ID of AMBA device for kernel detection")
    @cxxMethod
    def triggerInt(self):
        pass