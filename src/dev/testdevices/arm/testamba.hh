#include "dev/testdevices/testma.hh"
#include "dev/arm/amba_device.hh"

#include "params/TestAmbaPioDevice.hh"
#include "params/TestAmbaDevice.hh"
#include "params/TestAmbaIntDevice.hh"

namespace gem5{
class TestAmbaPioDevice : public TestPioDevice, public AmbaDevice
{
  protected:
    uint64_t ambaId;

  public:
    PARAMS(TestAmbaPioDevice);
    TestAmbaPioDevice(Params &p);
};


class TestAmbaIntDevice : public TestAmbaPioDevice
{
  protected:
    ArmInterruptPin* const interrupt;
    Tick intDelay;

  public:
    PARAMS(TestAmbaIntDevice)
    TestAmbaIntDevice(Params &p);

    bool triggerInt();
    void generateInterrupt();
};

class TestAmbaDevice : public TestMaDevice, public AmbaDevice
{
  protected:
    uint64_t ambaId;
    ArmInterruptPin* const interrupt;

  public:
    PARAMS(TestAmbaDevice);
    TestAmbaDevice(Params &p);

    bool triggerInt();
    void generateInterrupt();
};

}