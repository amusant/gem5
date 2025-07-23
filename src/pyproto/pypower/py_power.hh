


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
#include "pyproto/py_sim_object.hh"


//Operation on power domain and power state
namespace gem5 {
class PyPowerState: public PySimObject<PowerState>{
    bool _incallback;
    protected:
    void callCallback();
    public:
    PARAMS(PyPowerState);
    PyPowerState(Params& p);
    void set(enums::PwrState p)override;
    void pySet(enums::PwrState p);
    protected:
    ClockedObject* getParent();
};
}