#include "dev/testdevices/arm/testamba.hh"
#include "debug/TestPio.hh"

const uint64_t AmbaVendor = 0xb105f00d00000000ULL;

namespace gem5
{
TestAmbaPioDevice::TestAmbaPioDevice (Params &p)
    :TestPioDevice(p), ambaId(AmbaVendor | p.amba_id)
{
}

TestAmbaIntDevice::TestAmbaIntDevice(Params &p)
    :TestAmbaPioDevice(p),
      interrupt(p.interrupt->get()), intDelay(p.int_delay)
{
}
void TestAmbaIntDevice::generateInterrupt(){
    interrupt->raise();
    DPRINTF(TestPio, "Interrupt Generated\n");
}
bool TestAmbaIntDevice::triggerInt(){
    generateInterrupt();
    return true;
}

TestAmbaDevice::TestAmbaDevice(Params &p)
    : TestMaDevice(p), ambaId(AmbaVendor | p.amba_id),
     interrupt(p.interrupt->get())
{
}
void TestAmbaDevice::generateInterrupt(){
    interrupt->raise();
    DPRINTF(TestPio, "Interrupt Generated\n");
}
bool TestAmbaDevice::triggerInt(){
    generateInterrupt();
    return true;
}

}