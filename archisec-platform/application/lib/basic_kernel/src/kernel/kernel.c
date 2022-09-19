#include "kernel/kernel.h"
#include "aarch64/kernel_macro.h"
#include <stdlib.h>
#include <memory.h>
#include <stdarg.h>

//********************************
//TOOLS
//********************************

void bKernel_init_ram(bKernel_t* ker,char* addr,size_t s,char* virt){
	ker->unreserved_ram.addr.ptr=addr;
	ker->unreserved_ram.size=s;
	ker->unreserved_ram.virt_addr.ptr=virt;
	ker->unused_ram.addr.ptr=addr;
	ker->unused_ram.size=s;
	ker->unused_ram.virt_addr.ptr=virt;
	//dbg_printf("init ram @ %llx s=%llx [VA=%llx]\n",addr,s,virt);
}
bMem_section_t bKernel_ram_alloc(bKernel_t* ker,size_t s){
	bMem_section_t out;
	if(s==BAD_ADDR_ULL)
		s=ker->unused_ram.size;
	if((s<=(ker->unused_ram.size))&& s>0){
		
		out.addr=ker->unused_ram.addr;
		out.size=s;
		out.virt_addr=ker->unused_ram.virt_addr;
		ker->unused_ram.addr.ptr+=s;
		ker->unused_ram.size-=s;
		ker->unused_ram.virt_addr.ptr+=s;
	}
	else{
		out.addr.ptr=BAD_ADDR;
		out.size=0;
		out.virt_addr.ptr=BAD_ADDR;
	}
	return out;
}


void bKernel_change_addr(void* addr){
	
}


void bKernel_register_cpu(bKernel_t* ker) {
	bKernel_mutex_lock(ker);
	ker->cpu_count = ker->cpu_count > GET_CPUID() ? ker->cpu_count : GET_CPUID();
	bKernel_mutex_unlock(ker);
}
void bKernel_init_cpu(bKernel_t* ker) {
	bKernel_mutex_lock(ker);
	ker->cpu_initied +=1;
	//__atomic_fetch_add(&(ker->cpu_initied), 1, __ATOMIC_ACQ_REL);
	__asm("SEV");
	bKernel_mutex_unlock(ker);
}

void bKernel_wait_intied(bKernel_t* ker) {
	wait_for_event(&(ker->kernel_initied), 0);
}

void bKernel_mutex_lock(bKernel_t* ker) {
	if (ker->unsafe_operation)
		noisy_mutex_lock(&ker->kernel_m);
	else
		mutex_lock(&ker->kernel_m);
}
void bKernel_mutex_unlock(bKernel_t* ker) {
	if(ker->unsafe_operation)
		noisy_mutex_unlock((volatile mutex_t *)&ker->kernel_m);
	else
		mutex_unlock((volatile mutex_t *)&ker->kernel_m);
}



bKernel_t* bKernel_from_TPIDR() {
	switch (GET_EL())
	{
	default:
	case 0:
		return KERNEL_AT(GET_SREG(TPIDRRO_EL0));
		break;
	case 1:
		return TR_PHYS(KERNEL_AT(GET_SREG(TPIDR_EL1)));
		break;
	case 2:
		return TR_PHYS(KERNEL_AT(GET_SREG(TPIDR_EL2)));
		break;
	case 3:
		return TR_PHYS(KERNEL_AT(GET_SREG(TPIDR_EL3)));
		break;
	}
}

BOOL bKernel_is_valid(bKernel_t* ker){
	return ker!=TR_PHYS(BAD_ADDR);
}

void bKernel_set_TPIDR(bKernel_t* ker) {
	switch (GET_EL())
	{
	case 3:
		SET_SREG(TPIDR_EL3, (size_t)ker);
	case 2:
		SET_SREG(TPIDR_EL2, (size_t)ker);
	case 1:
		SET_SREG(TPIDR_EL1, (size_t)ker->this_addr);
	default:
		SET_SREG(TPIDR_EL0, (size_t)ker->this_addr);
	case 0:
		;
	}
}


//kernel wrapers (kernel wraper protect acces from different CPU core)



//terminal
void bKernel_lock_terminal(void* ker) {
	if (!((bKernel_t*)ker)->unsafe_operation)
		mutex_lock(&(((bKernel_t*)ker)->terminal_m));
	else
		noisy_mutex_lock(&(((bKernel_t*)ker)->terminal_m));

}
void bKernel_unlock_terminal(void* ker) {
	if (!((bKernel_t*)ker)->unsafe_operation)
		mutex_unlock(&(((bKernel_t*)ker)->terminal_m));
	else
		noisy_mutex_unlock(&(((bKernel_t*)ker)->terminal_m));
	
}



void store_context(bThread_table_t* th,bContext_storage_t* context) {
	//STORE_CONTEXT_IN_S(context);
	//alloc table is already enable
	//store the corruptible register(same function as above)

}