#include "dev/pydevices/arm/py_amba.hh"
#include "debug/PyPio.hh"
#include "debug/PyInterrupt.hh"

const uint64_t AmbaVendor = 0xb105f00d00000000ULL;

namespace gem5
{
PyAmbaPioDevice::PyAmbaPioDevice (Params &p)
    :PyPioDevice(p), ambaId(AmbaVendor | p.amba_id)
{
}

PyAmbaIntDevice::PyAmbaIntDevice(Params &p)
    :PyAmbaPioDevice(p),
      interrupt(p.interrupt->get()), intDelay(p.int_delay)
{
}
void PyAmbaIntDevice::generateInterrupt(){
    interrupt->raise();
    DPRINTF(PyInterrupt, "Interrupt Generated\n");
}
bool PyAmbaIntDevice::triggerInt(){
    generateInterrupt();
    return true;
}

PyAmbaDevice::PyAmbaDevice(Params &p)
    : PyDmaDevice(p), ambaId(AmbaVendor | p.amba_id),
     interrupt(p.interrupt->get())
{
}
void PyAmbaDevice::generateInterrupt(){
    interrupt->raise();
    DPRINTF(PyInterrupt, "Interrupt Generated\n");
}
bool PyAmbaDevice::triggerInt(){
    generateInterrupt();
    return true;
}

}