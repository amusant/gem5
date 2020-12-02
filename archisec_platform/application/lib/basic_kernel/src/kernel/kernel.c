#include "kernel/kernel.h"
#include "aarch64/kernel_macro.h"
#include <stdlib.h>
#include <memory.h>
#include <stdarg.h>

//********************************
//TOOLS
//********************************


//BASIC KERNEL STRUCTURE
bKernel_t* bKernel_init(void* addr){
	bKernel_t* this_k = (bKernel_t*)addr;
	this_k->kernel_space = sizeof(bKernel_t);
	this_k->kernel_m = CONST_INIT_MUTEX;
	this_k->terminal_m = CONST_INIT_MUTEX;
	this_k->virt_pt_head = BAD_ADDR;
	this_k->phys_pt_head = BAD_ADDR;
	this_k->th_head=BAD_ADDR;
	this_k->alloc_head = BAD_ADDR;
	this_k->kernel_alloc_head = BAD_ADDR;
	this_k->unreserved_ram.addr.ptr = this_k->this_addr + this_k->kernel_space ;
	this_k->this_addr = addr;
	//this_k->dbg_buffer[KERNEL_DBG_BUFFER_SIZE-1];
	this_k->cpu_count = 0;
	this_k->cpu_initied = 0;
	this_k->thread_count = 0;
	//
	INIT_EVENT_f(this_k->kernel_initied,1);

	//bAlloc_init_table(this_k->kernel_alloc_head, KERNEL_RESERVED_SPACE);
	return this_k;
}
void bKernel_init_ram(bKernel_t* ker,char* addr,size_t s,char* virt){
	ker->unreserved_ram.addr.ptr=addr;
	ker->unreserved_ram.size=s;
	ker->unreserved_ram.virt_addr.ptr=virt;
	ker->unused_ram.addr.ptr=addr;
	ker->unused_ram.size=s;
	ker->unused_ram.virt_addr.ptr=virt;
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

void dbg_printf( const char* format, ...) {
	char bdg_ker_buff[KERNEL_DBG_BUFFER_SIZE];
	va_list args;
	va_start(args, format);
	size_t len = vsnprintf(bdg_ker_buff, (size_t)KERNEL_DBG_BUFFER_SIZE, format, args);
	naked_gem5_print(TR_PHYS_ADDR((volatile unsigned char *)UART1_BASE), bdg_ker_buff, len);
	va_end(args);
}


void bKernel_printf(bKernel_t* ker, const char* format, ...)
{
	bKernel_mutex_lock(ker);
	va_list args;
	va_start(args, format);
	size_t len = vsnprintf(ker->dbg_buffer, KERNEL_DBG_BUFFER_SIZE, format, args);
	naked_gem5_print((volatile unsigned char *)UART0_BASE, ker->dbg_buffer, len);
	va_end(args);
	bKernel_mutex_unlock(ker);
}

bKernel_t* bKernel_from_TPIDR() {
	switch (GET_EL())
	{
	default:
	case 0:
		return KERNEL_AT(GET_SREG(TPIDRRO_EL0));
	case 1:
		return KERNEL_AT(GET_SREG(TPIDR_EL1));
	case 2:
		return KERNEL_AT(GET_SREG(TPIDR_EL2));
	case 3:
		return KERNEL_AT(GET_SREG(TPIDR_EL3));
	}
}

int bKernel_is_kernel(bKernel_t* ker){
	return bKernel_from_TPIDR()==BAD_ADDR;
}

void bKernel_set_TPIDR(bKernel_t* ker) {
	switch (GET_EL())
	{
	case 3:
		SET_SREG(TPIDR_EL3, (size_t)ker);
	case 2:
		SET_SREG(TPIDR_EL2, (size_t)ker->this_addr);
	case 1:
		SET_SREG(TPIDR_EL1, (size_t)ker->this_addr);
	default:
		SET_SREG(TPIDR_EL0, (size_t)ker->this_addr);
	case 0:
		;
	}
}

//*************************
//KERNEL SPACE RESERVATION
//*************************
char* bKernel_reserve(bKernel_t* ker,size_t s) {
	bKernel_mutex_lock(ker);
	if(ker->kernel_alloc_head==BAD_ADDR)
		ker->kernel_alloc_head=bAlloc_init_table(ker->KERNEL_RESERVED, KERNEL_RESERVED_SPACE);
	char* tmp=bAlloc_alloc(ker->kernel_alloc_head, s);
	bKernel_mutex_unlock(ker);
	return tmp;
}
char* bKernel_unreserve(bKernel_t* ker,void* p) {
	bKernel_mutex_lock(ker);
	char* tmp=bAlloc_free(ker->kernel_alloc_head, p);
	bKernel_mutex_unlock(ker);
	return tmp;
}

char* bKernel_reserve_unsafe(bKernel_t* ker,size_t s) {
	if(ker->kernel_alloc_head==BAD_ADDR)
		ker->kernel_alloc_head=bAlloc_init_table(ker->KERNEL_RESERVED, KERNEL_RESERVED_SPACE);
	char* tmp=bAlloc_alloc(ker->kernel_alloc_head, s);
	return tmp;
}
char* bKernel_unreserve_unsafe(bKernel_t* ker,void* p) {
	char* tmp=bAlloc_free(ker->kernel_alloc_head, p);
	return tmp;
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