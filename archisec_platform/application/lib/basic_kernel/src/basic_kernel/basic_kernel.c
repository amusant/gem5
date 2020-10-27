#include "basic_kernel.h"
#include <stdlib.h>
#include <memory.h>
#include <stdarg.h>
#include <arm_neon.h>
#include "aarch64_kernel_macro.h"

//*************************************
//Memsection
//*************************************
bMem_section_t bMem_section_init(char* start,char* end){
	bMem_section_t temp={.addr=start,.size=(end-start),.virt_addr=BAD_ADDR};
	return temp;
}
#define COPY_BLOCK_TYPE uint64x2x4_t
void bMem_section_copy(bMem_section_t* dest,const bMem_section_t* src){
	size_t o=0;
	for(;((o+sizeof(COPY_BLOCK_TYPE))<dest->size && (o+sizeof(COPY_BLOCK_TYPE))<src->size);o+=sizeof(COPY_BLOCK_TYPE)){
		*((COPY_BLOCK_TYPE*)&(dest->addr[o]))=*((COPY_BLOCK_TYPE*)&src->addr[o]);
	}
	for(;((o<dest->size) && (o<src->size));o++){
		dest->addr[o]=src->addr[o];
	}
}

void bMem_section_set(bMem_section_t* sec,char c){
	size_t o=0;size_t big;
	char* big_ptr=(char*)&big;
	big_ptr[0]=c;big_ptr[1]=c;big_ptr[2]=c;big_ptr[3]=c;big_ptr[4]=c;big_ptr[5]=c;big_ptr[6]=c;big_ptr[7]=c;
	for(;o<sec->size;o+=sizeof(size_t)){
		*((size_t*)&(sec->addr[o]))=big;
	}
	if(o!=sec->size) o-=sizeof(size_t);
	for(;o<sec->size;o++){
		sec->addr[o]=c;
	}
}

void bMem_section_info(bMem_section_t* sec){
	dbg_printf("section @%llx:\n",sec);
	dbg_printf("\taddr=%llx\n",sec->addr);
	dbg_printf("\tsize=%llx\n",sec->size);
	dbg_printf("\tvirt_addr=%llx\n",sec->virt_addr);
	dbg_printf("\tphys[%llx:%llx]\n",sec->addr,sec->addr+sec->size);
	dbg_printf("\tvirt[%llx:%llx]\n",sec->virt_addr,sec->virt_addr+sec->size);
}
//********************************
//TOOLS
//********************************
extern char _skernel_ro,_ekernel_ro,_skernel_rw ,_ekernel_rw;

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
	this_k->unreserved_ram.addr = this_k->this_addr + this_k->kernel_space ;
	this_k->this_addr = addr;
	//this_k->dbg_buffer[KERNEL_DBG_BUFFER_SIZE-1];
	this_k->cpu_count = 0;
	this_k->cpu_initied = 0;
	this_k->thread_count = 0;
	//
	this_k->kernel_ro.addr=&_skernel_ro;
	this_k->kernel_ro.size=&_ekernel_ro-&_skernel_ro;
	this_k->kernel_rw.addr=&_skernel_rw;
	this_k->kernel_rw.size=&_ekernel_rw-&_skernel_rw;
	INIT_EVENT_f(this_k->kernel_initied,1);

	//bAlloc_init_table(this_k->kernel_alloc_head, KERNEL_RESERVED_SPACE);
	return this_k;
}
void bKernel_init_ram(bKernel_t* ker,char* addr,size_t s,char* virt){
	ker->unreserved_ram.addr=addr;
	ker->unreserved_ram.size=s;
	ker->unreserved_ram.virt_addr=virt;
	ker->unused_ram.addr=addr;
	ker->unused_ram.size=s;
	ker->unused_ram.virt_addr=virt;
}
bMem_section_t bKernel_ram_alloc(bKernel_t* ker,size_t s){
	bMem_section_t out;
	if(s==BAD_ADDR_ULL)
		s=ker->unused_ram.size;
	if((s<=(ker->unused_ram.size))&& s>0){
		
		out.addr=ker->unused_ram.addr;
		out.size=s;
		out.virt_addr=ker->unused_ram.virt_addr;
		ker->unused_ram.addr+=s;
		ker->unused_ram.size-=s;
		ker->unused_ram.virt_addr+=s;
	}
	else{
		out.addr=BAD_ADDR;
		out.size=0;
		out.virt_addr=BAD_ADDR;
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
char bdg_ker_buff[KERNEL_DBG_BUFFER_SIZE];
void dbg_printf( const char* format, ...) {
	
	va_list args;
	va_start(args, format);
	size_t len = vsnprintf(bdg_ker_buff, KERNEL_DBG_BUFFER_SIZE, format, args);
	naked_gem5_print(TR_PHYS_ADDR((volatile unsigned char *)UART1_BASE), bdg_ker_buff, len);
	va_end(args);
}


void bKernel_printf(bKernel_t* ker, const char* format, ...)
{
	bKernel_mutex_lock(ker);
	va_list args;
	va_start(args, format);
	size_t len = vsnprintf(ker->dbg_buffer, KERNEL_DBG_BUFFER_SIZE, format, args);
	naked_gem5_print((volatile unsigned char *)UART1_BASE, ker->dbg_buffer, len);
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
	case 0:
		SET_SREG(TPIDR_EL0, (size_t)ker->this_addr);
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