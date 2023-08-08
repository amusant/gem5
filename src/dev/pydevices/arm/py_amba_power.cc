#include "dev/pydevices/arm/py_amba_power.hh"
#include "cpu/base.hh"
#include "arch/arm/isa.hh"
namespace gem5
{
void 
PyAmbaPowerState::powerOff()
{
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
}
void
PyAmbaPowerState::powerOn()
{
    _powered=true;
    ClockedObject* parent=getParent();
    //try casting to a CPU to activate it 
    BaseCPU* cpu=dynamic_cast<BaseCPU*>(parent);
    if (cpu){
        for (int i=0;i<cpu->numContexts();i++){
            ThreadContext* tc=cpu->getContext(i);
            ArmISA::Reset().invoke(tc);
            tc->activate();
        }
        return;
    }
}
} // namespace gem5
