#include "pyproto/pypower/py_power.hh"
#include "params/PyAmbaPowerState.hh"

namespace gem5{
class PyAmbaPowerState: public PyPowerState{
    public:
    PARAMS(PyAmbaPowerState);
    PyAmbaPowerState(Params &p):PyPowerState(p){}
    public:
    void setStandByWfi();//this function calls are sent back to python
    void clearStandByWfi();//this function calls are sent back to python
    bool setWakeRequest();//this function calls are sent back to python
    void clearWakeRequest();//this function calls are sent back to python

    //CPU functions
    //reset an associated CPU
    void cpuReset();
    // Handle supending an associated CPU
    void cpuSuspend();
    // Handle resuming an associated CPU
    void cpuResume();
};

}