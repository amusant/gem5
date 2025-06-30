#include "pyproto/pydevices/arm/py_amba.hh"
#include "debug/PyPio.hh"
#include "debug/PyInterrupt.hh"

const uint64_t AmbaVendor = 0xb105f00d00000000ULL;

namespace gem5
{
PyAmbaPioDevice::PyAmbaPioDevice (Params &p)
    :PyPioDevice(p), ambaId(AmbaVendor | p.amba_id)
{
}
PyAmbaIntAbstract::PyAmbaIntAbstract(ArmInterruptPinGen* interrupt)
:interrupt(interrupt->get()){
}
bool PyAmbaIntAbstract::raiseInt(){
    DPRINTF(PyInterrupt,"Raising interrupt: %i\n",interrupt->num());
    interrupt->raise();
    return true;
}
bool PyAmbaIntAbstract::clearInt(){
    DPRINTF(PyInterrupt,"Clearing interrupt: %i\n",interrupt->num());
    interrupt->clear();
    return true;
}
bool PyAmbaIntAbstract::isIntActive(){
    return interrupt->active();
}


PyAmbaIntDevice::PyAmbaIntDevice(Params &p)
    :PyAmbaPioDevice(p),PyAmbaIntAbstract(p.interrupt){
}

PyAmbaDmaDevice::PyAmbaDmaDevice(Params &p): PyDmaDevice(p),ambaId(AmbaVendor | p.amba_id){
}

PyAmbaDevice::PyAmbaDevice(Params &p)
    : PyAmbaDmaDevice(p), PyAmbaIntAbstract(p.interrupt)
{}
}