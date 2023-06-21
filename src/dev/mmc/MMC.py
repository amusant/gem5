from m5.SimObject import SimObject
from m5.objects.Device import BasicPioDevice
from m5.params import *
from m5.proxy import *


class MMC(BasicPioDevice):
    type = "MMC"
    cxx_header = "dev/mmc/mmc.hh"
    cxx_class = "gem5::MMC"
    pio_size=Param.Addr("Device Size")
    disk = Param.DiskImage("Disk Image")
    system = Param.System(Parent.any, "System Pointer")