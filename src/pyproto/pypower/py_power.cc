#include "pyproto/pypower/py_power.hh"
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
PyPowerState::PyPowerState(Params& p):PySimObject<PowerState>(p) {
    _incallback=false;
};
void
PyPowerState::pySet(enums::PwrState p){
    enums::PwrState oldp=PowerState::get();
    if(oldp==p)
        return;
    DPRINTF(PyPower,"py setting power state to %i \n",p);
    PowerState::set(p);
}


void
PyPowerState::set(enums::PwrState p){
    enums::PwrState oldp=PowerState::get();
    if(oldp==p)
        return;
    PowerState::set(p);
    callCallback();//true modification
    //DPRINTF(PyPower,"power state after callback= %i \n",get());
    
};

void 
PyPowerState::callCallback(){
    if(_incallback){
        DPRINTF(PyPower, "prevented a recursive callback call\n");
        return;
    }
    
    {
        [[maybe_unused]]bool_lock lock(_incallback);
        //DPRINTF(PyPower, "callback call : _incallback=%i\n",_incallback);
        pyObj().attr("updateCallback")();
    }
    //DPRINTF(PyPower, "callback return : _incallback=%i\n",_incallback);
}

ClockedObject*
PyPowerState::getParent(){
    //abusing name resolution?-> no
    //using pyObj
    auto parent=pyObj().attr("_parent").attr("getCCObject")().cast<ClockedObject*>();
    return parent;
}
}