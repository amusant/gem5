#include "pyproto/pydevices/py_dma.hh"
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

class PyAmbaIntAbstract{
    protected:
    ArmInterruptPin* const interrupt;
    public:
    PyAmbaIntAbstract(ArmInterruptPinGen* interrupt);
    bool raiseInt();
    bool clearInt();
    bool isIntActive();
};

class PyAmbaIntDevice : public PyAmbaPioDevice, public PyAmbaIntAbstract
{
  
  public:
    PARAMS(PyAmbaIntDevice);
    PyAmbaIntDevice(Params &p);

};

class PyAmbaDmaDevice : public PyDmaDevice, public AmbaDevice
{
  protected:
    uint64_t ambaId;

  public:
    PARAMS(PyAmbaDmaDevice);
    PyAmbaDmaDevice(Params &p);
};


class PyAmbaDevice : public PyAmbaDmaDevice, public PyAmbaIntAbstract
{

  public:
    PARAMS(PyAmbaDevice);
    PyAmbaDevice(Params &p);
};

}