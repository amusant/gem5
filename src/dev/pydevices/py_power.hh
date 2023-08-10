


#include <unordered_map>
#include "sim/power_state.hh"
#include "sim/power_domain.hh"
#include "sim/clocked_object.hh"
#include <cassert>

#include "base/logging.hh"
#include "sim/cur_tick.hh"
#include "sim/serialize.hh"
#include "base/trace.hh"
#include "params/PyPowerState.hh"


//Operation on power domain and power state
namespace gem5 {
class PyPowerState: public PowerState {
    bool _incallback;
    protected:
    void callCallback();
    protected:
    //indicate if the device is receiving power from external sources
    bool _powered;
    public:
    PARAMS(PyPowerState);
    PyPowerState(Params& p);
    void set(enums::PwrState p)override;
    protected:
    ClockedObject* getParent();
    //Powered on routine: what happens when external power is turned on
    virtual void powerOn();

    //Powered off routine :what happens when external power is removed
    virtual void powerOff();
};
}