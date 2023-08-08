#include "dev/pydevices/py_power.hh"
#include "params/PyAmbaPowerState.hh"

namespace gem5{
class PyAmbaPowerState: public PyPowerState{
    public:
    PARAMS(PyAmbaPowerState);
    PyAmbaPowerState(Params &p):PyPowerState(p){}
    protected:
    virtual void powerOn() override;
    virtual void powerOff() override;
};

}