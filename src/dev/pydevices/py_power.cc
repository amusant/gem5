#include "dev/pydevices/py_power.hh"
#include "cpu/base.hh"
#include "pybind11/pybind11.h"
#include "debug/PyPower.hh"
namespace gem5{

struct bool_lock{
    bool& _ref;
    bool_lock(bool& a):_ref(a){
        _ref=true;
    }
    ~bool_lock(){
        _ref=false;
    }
};
PyPowerState::PyPowerState(Params& p):PowerState(p) {
     _powered=(p.default_state!=enums::PwrState::FORCE_OFF);
    _incallback=false;
};
void
PyPowerState::set(enums::PwrState p){
    enums::PwrState oldp=PowerState::get();
    if(oldp==p)
        return;
    PowerState::set(p);
    callCallback();//true modification
    //updating power State from python might require specific handling
    switch (PowerState::get())
    {
    //only Force OFF activate the special logic
    case enums::PwrState::FORCE_OFF:
        if(_powered) {
            DPRINTF(PyPower, "Switching power OFF\n");
            powerOff();
        }
        break;
    case enums::PwrState::CLK_GATED:
    case enums::PwrState::SRAM_RETENTION:
    case enums::PwrState::OFF:
    case enums::PwrState::UNDEFINED:
    case enums::PwrState::ON:
    case enums::PwrState::FORCE_ON:
        if(!_powered){
            DPRINTF(PyPower, "Switching power ON\n");
            powerOn();
        }
        break;
    default:
        break;
    }
    
};
void
PyPowerState::powerOff(){
    _powered=false;
    ClockedObject* parent=getParent();
    //try casting to a CPU to suspend it 
    BaseCPU* cpu=dynamic_cast<BaseCPU*>(parent);
    if (cpu){
        for (int i=0;i<cpu->numContexts();i++){
            ThreadContext* tc=cpu->getContext(i);
            tc->suspend();
        }
        return;
    }
};
void
PyPowerState::powerOn(){
    _powered=true;
    ClockedObject* parent=getParent();
    //try casting to a CPU to activate it 
    BaseCPU* cpu=dynamic_cast<BaseCPU*>(parent);
    if (cpu){
        for (int i=0;i<cpu->numContexts();i++){
            ThreadContext* tc=cpu->getContext(i);
            tc->activate();
        }
        return;
    }
    
};
void 
PyPowerState::callCallback(){
    if(_incallback){
        DPRINTF(PyPower, "prevented a recursive callback call\n");
        return;
    }
    
    {
        [[maybe_unused]]bool_lock lock(_incallback);
        DPRINTF(PyPower, "callback call : _incallback=%i\n",_incallback);
        pyObj().attr("updateCallback")();
    }
    DPRINTF(PyPower, "callback return : _incallback=%i\n",_incallback);
}

ClockedObject*
PyPowerState::getParent(){
    //abusing name resolution?-> no
    //using pyObj
    auto parent=pyObj().attr("_parent").attr("getCCObject")().cast<ClockedObject*>();
    return parent;
}
}