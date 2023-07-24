#include "dev/pydevices/py_dma.hh"
#include "dev/arm/amba_device.hh"

#include "params/PyAmbaPioDevice.hh"
#include "params/PyAmbaDevice.hh"
#include "params/PyAmbaIntDevice.hh"

namespace gem5{
class PyAmbaPioDevice : public PyPioDevice, public AmbaDevice
{
  protected:
    uint64_t ambaId;

  public:
    PARAMS(PyAmbaPioDevice);
    PyAmbaPioDevice(Params &p);
};


class PyAmbaIntDevice : public PyAmbaPioDevice
{
  protected:
    ArmInterruptPin* const interrupt;
    Tick intDelay;

  public:
    PARAMS(PyAmbaIntDevice)
    PyAmbaIntDevice(Params &p);

    bool triggerInt();
    void generateInterrupt();
};

class PyAmbaDevice : public PyDmaDevice, public AmbaDevice
{
  protected:
    uint64_t ambaId;
    ArmInterruptPin* const interrupt;

  public:
    PARAMS(PyAmbaDevice);
    PyAmbaDevice(Params &p);

    bool triggerInt();
    void generateInterrupt();
};

}