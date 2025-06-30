#include "pyproto/pypower/arm/py_amba_power.hh"
#include "cpu/base.hh"
#include "arch/arm/isa.hh"
#include "pybind11/pybind11.h"
namespace gem5
{


void 
PyAmbaPowerState::cpuResume(){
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
}
void 
PyAmbaPowerState::cpuSuspend(){
    ClockedObject* parent=getParent();
    //try casting to a CPU to activate it 
    BaseCPU* cpu=dynamic_cast<BaseCPU*>(parent);
    if (cpu){
        for (int i=0;i<cpu->numContexts();i++){
            ThreadContext* tc=cpu->getContext(i);
            tc->suspend();
        }
        return;
    }
}
void 
PyAmbaPowerState::cpuReset(){
    ClockedObject* parent=getParent();
    //try casting to a CPU to activate it 
    BaseCPU* cpu=dynamic_cast<BaseCPU*>(parent);
    if (cpu){
        for (int i=0;i<cpu->numContexts();i++){
            ThreadContext* tc=cpu->getContext(i);
            ArmISA::Reset().invoke(tc);
        }
        return;
    }
}
void PyAmbaPowerState::setStandByWfi(){
     pyObj().attr("setStandByWfi")();
}
void PyAmbaPowerState::clearStandByWfi(){
     pyObj().attr("clearStandByWfi")();
}
bool PyAmbaPowerState::setWakeRequest(){
    //returning true generally implies that the GIC will reset the CPU
     return pyObj().attr("setWakeRequest")().cast<bool>();
}
void PyAmbaPowerState::clearWakeRequest(){
     pyObj().attr("clearWakeRequest")();
}
} // namespace gem5
