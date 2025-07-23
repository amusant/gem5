
#include "pyproto/pydevices/py_piobase.hh"

#include "base/trace.hh"
#include "debug/AddrRanges.hh"
#include "sim/system.hh"

namespace gem5
{

PyBasicPioDevice::PyBasicPioDevice(const Params &p,System *sys,Addr pioAddr,Addr pioSize)
    :PySimObject<ClockedObject>(p), sys(sys), pioPort(this), pioAddr(pioAddr),pioSize(pioSize)
{}

PyBasicPioDevice::~PyBasicPioDevice()
{
}

void
PyBasicPioDevice::init()
{
    if (!pioPort.isConnected())
        panic("Pio port of %s not connected to anything!", name());
    pioPort.sendRangeChange();
}

Port &
PyBasicPioDevice::getPort(const std::string &if_name, PortID idx)
{
    if (if_name == "pio") {
        return pioPort;
    }
    return PySimObject::getPort(if_name, idx);
}


AddrRangeList
PyBasicPioDevice::getAddrRanges() const
{
    assert(pioSize != 0);
    AddrRangeList ranges;
    DPRINTF(AddrRanges, "registering range: %#x-%#x\n", pioAddr, pioSize);
    ranges.push_back(RangeSize(pioAddr, pioSize));
    return ranges;
}

} // namespace gem5
