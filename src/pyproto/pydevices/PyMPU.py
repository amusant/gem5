
from m5.params import *
from m5.proxy import *
from m5.util.fdthelper import *

from m5.objects.PyPio import PyPioDevice,PyDmaDevice
from m5.SimObject import cxxMethod
class PyMemProtect(PyPioDevice): 
    type = "PyMemProtect"
    abstract = False
    cxx_header = "pyproto/pydevices/py_mpu.hh"
    cxx_class = "gem5::PyMemProtect"
    #From PyPioDevice
    #pio_addr = Param.Addr("Device Address")
    #pio_latency = Param.Latency("100ns", "Programmed IO latency")
    #pio_size=Param.Addr("Device Size")
    
    #def startup(self):
    #    pass
    #def read(self,daddr,data):
    #    pass
    #def write(self,daddr,data):
    #    pass
    
    
    mem_side_port = RequestPort(
        "This port sends requests and " "receives responses"
    )
    cpu_side_port = ResponsePort(
        "This port receives requests and " "sends responses"
    )
    
    def add_filter(self,range):
        pass
    def remove_filter(self,range):
        pass
    def filter(self,addr,data,write,secure):
        #This function is called a packet is filtered
        #every argument is a reference
        return True#return False to discard packet