#include "dev/pydevices/py_power.hh"
#include "cpu/base.hh"
#include "pybind11/pybind11.h"
namespace gem5{
PyPowerState::PyPowerState(Params& p):PowerState(p) {};
void PyPowerState::set(enums::PwrState p){
    enums::PwrState oldp=PowerState::get();
    PowerState::set(p);
    if(oldp==p)
        return;
    //updating power State from python might require specific handling
    switch (PowerState::get())
    {
    case enums::PwrState::CLK_GATED:
    case enums::PwrState::SRAM_RETENTION:
    case enums::PwrState::OFF:
    case enums::PwrState::FORCE_OFF:
        powerOff();
        break;
    case enums::PwrState::UNDEFINED:
    case enums::PwrState::ON:
        powerOn();
        break;
    default:
        break;
    }
    
};
void PyPowerState::powerOff(){
    ClockedObject* parent=getParent();
    //try casting to a CPU to suspend it 
    BaseCPU* cpu=dynamic_cast<BaseCPU*>(parent);
    if (cpu){
        for (int i=0;i<cpu->numContexts();i++){
            cpu->getContext(i)->suspend();
        }
        return;
    }
};
void PyPowerState::powerOn(){
    ClockedObject* parent=getParent();
    //try casting to a CPU to activate it 
    BaseCPU* cpu=dynamic_cast<BaseCPU*>(parent);
    if (cpu){
        for (int i=0;i<cpu->numContexts();i++){
            cpu->getContext(i)->activate();
        }
        return;
    }
    
};
ClockedObject* PyPowerState::getParent(){
    //abusing name resolution?-> no
    //using pyObj
    auto parent=pyObj().attr("_parent").attr("getCCObject")().cast<ClockedObject*>();
    return parent;
}
}