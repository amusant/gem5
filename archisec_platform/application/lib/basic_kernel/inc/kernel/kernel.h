#pragma once
#include "common_def.h"
#include "basic/list.h"
#include "aarch64/atomic.h"
#include "kernel/thread.h"
//bKernel
//basic kernel


typedef struct bKernel_S {
	char* this_addr;
	size_t kernel_space;//sizeof the kernel accounting for some allocation
	mutex_t kernel_m;
	char unsafe_operation;//don't lock mutex

	//this is here taking into account the DTB position (0x80000000+0x100)
	//THE DTB is expected to fall somewhere inside the reserved space (not near the start)
	//THUS if the DTB is the first thing that have a kernel reseved memory allocation created
	//It will be possible to copy it to that allocated space withou loosing data (maybe the end of the copy process will override the start)
	char KERNEL_RESERVED[KERNEL_RESERVED_SPACE];



	//executable structure
	bPT_MemSection_t exec_rw_section;//read write section
	bPT_MemSection_t exec_ro_section;//read only section
	int argc;
	char** argv;
	
	bPT_MemSection_t bootmem_map;//boot mem
	bPT_MemSection_t dev_map;//Devices
	bPT_MemSection_t ram_map;//RAM
	

	bMem_section_t dtb;
	bList_t* uart_list;
	

	int cpu_count;


	int cpu_initied;
	event_t kernel_initied;


	bPT_head_t* virt_pt_head;//TTBR0
	bPT_head_t* phys_pt_head;//TTBR1

	bPT_head_t* pt_head_softspace;

	bThread_table_t* th_head;
	uint32_t thread_count;
	bThread_t** th_array;//array
	uint32_t th_array_len;

	bAlloc_table_t* alloc_head;

	mutex_t terminal_m;
	char dbg_buffer[KERNEL_DBG_BUFFER_SIZE];

	char KERNEL_STACK[KER_STACK_SIZE];


	bAlloc_table_t* kernel_alloc_head;
	


	

	bMem_section_t unreserved_ram;
	bMem_section_t unused_ram;
} bKernel_t;

#define KERNEL() bKernel_from_TPIDR()
#define KERNEL_TPIDR() bKernel_from_TPIDR()
#define STACK_BOTTOM(ker) (&(ker->KERNEL_STACK[0])+KER_STACK_SIZE-1)
#define KERNEL_AT(addr) ((bKernel_t*)addr)
#define RESET_TPIDR() {\
switch(GET_EL()){\
case 3:SET_SREG(TPIDR_EL3, (size_t)BAD_ADDR); \
case 2:SET_SREG(TPIDR_EL3, (size_t)BAD_ADDR); \
case 1:SET_SREG(TPIDR_EL3, (size_t)BAD_ADDR); \
SET_SREG(TPIDR_EL0, (size_t)BAD_ADDR);\
case 0: ;default: ;}\
}


void bKernel_printf(bKernel_t* ker, const char* format, ...);

//alloc on stack
void bKernel_init_ram(bKernel_t* ker,char* addr,size_t s,char* virt);
bMem_section_t bKernel_ram_alloc(bKernel_t* ker,size_t s);//unfreeable ram alloc

void* alloc_on_stack(void** sp_ptr, size_t s);

bKernel_t* bKernel_init(void* addr);
void bKernel_wait_intied(bKernel_t* ker);
void bKernel_register_cpu(bKernel_t* ker);
void bKernel_init_cpu(bKernel_t* ker);


//KERNEL SPACE RESERVATION
char* bKernel_reserve(bKernel_t* ker, size_t s);
char* bKernel_unreserve(bKernel_t* ker, void* p);
char* bKernel_reserve_unsafe(bKernel_t* ker, size_t s);
char* bKernel_unreserve_unsafe(bKernel_t* ker, void* p);


//kernel mutex
void bKernel_mutex_lock(bKernel_t* ker);
void bKernel_mutex_unlock(bKernel_t* ker);

//TPIDR interaction
bKernel_t* bKernel_from_TPIDR();
void bKernel_set_TPIDR(bKernel_t* ker);

//terminal mutex
void bKernel_lock_terminal(void* ker);
void bKernel_unlock_terminal(void* ker);