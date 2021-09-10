#pragma once
#include "common_def.h"
#include "tools/list.h"
#include "aarch64/atomic.h"
#include "kernel/thread.h"
#include "aarch64/tools.h"
#include "tools/device.h"
#include "tools/uart.h"
#include "tools/palloc.h"
#include "kernel/phys_ptr.h"
#include "kernel/page_entry.h"
#include "kernel/cpu.h"
//bKernel
//basic kernel




typedef struct bKernel_S {
	char* this_addr;
	size_t kernel_space;//sizeof the kernel accounting for some allocation
	mutex_t kernel_m;
	char unsafe_operation;//don't lock mutex
	char kernel_mode;//kernel mode (kernel structure is after this position)
	event_t kernel_initied;
	//this is here taking into account the DTB position (0x80000000+0x100)
	//THE DTB is expected to fall somewhere inside the reserved space (not near the start)
	//THUS if the DTB is the first thing that have a kernel reserved memory allocation created
	//It will be possible to copy it to that allocated space without loosing data (maybe the end of the copy process will override the start)
	PHY_PTR(bAlloc_table_t) kernel_alloc_head;
	PHY_PTR(bPalloc_t) reserve_alloc_head;
	char KERNEL_RESERVED[KERNEL_RESERVED_SPACE];



	//executable structure
	bPT_MemSection_t exec_rw_section;//read write section
	bPT_MemSection_t user_ro_section;//read only section
	bPT_MemSection_t kernel_ro_section;//read only section
	int argc;
	char** argv;
	
	//sections
	bPT_MemSection_t bootmem_map;//boot mem
	bPT_MemSection_t kernel_map;
	bPT_MemSection_t dev_map;//Devices
	bPT_MemSection_t ram_map;//RAM
	bMem_section_t dtb;//remaped in ram


	bList_t* uart_list;//list of bUART_t
	
	//CPUS
	int cpu_count;
	PHY_PTR(PHY_PTR(bCPU_t)) cpus;//[cpu_count]
	int cpu_initied;
	bException_routine_table2_t main_exception_table_el1;
	bException_routine_table2_t main_exception_table_el2;
	bException_routine_table2_t main_exception_table_el3;


	PHY_PTR(bPT_head_t) virt_pt_head;//TTBR0
	PHY_PTR(bPT_head_t) phys_pt_head;//TTBR1

	PHY_PTR(bPT_head_t) pt_head_softspace;

	//threads
	PHY_PTR(bThread_table_t) th_head;
	uint32_t thread_count;
	PHY_PTR(bThread_t) th_array;//array
	uint32_t th_array_len;

	PHY_PTR(bAlloc_table_t) alloc_head;
	PHY_PTR(bPalloc_t) low_paged_alloc;//32 bit address (usable in EL2/EL3)
	PHY_PTR(bPalloc_t) paged_alloc;
	//terminal
	mutex_t terminal_m;
	PHY_PTR(char) terminal_dyn_alloc;
	size_t terminal_dyn_alloc_s;
	//debug UART
	bUART_t dbg_uart;//register main UART (not set addr= BAD_ADDR)
	char dbg_buffer[KERNEL_DBG_BUFFER_SIZE];
	//DBG
	
	char KERNEL_STACK[KER_STACK_SIZE];


	
	
	
	PHY_PTR(char) libc_sbrk;
	PHY_PTR(char) libc_sbrk_end;
	

	bMem_section_t unreserved_ram;//RAM that isn't reserved by the kernel
	bMem_section_t unused_ram;//RAM that can be allocated by the kernel (bKernel_ram_alloc => not freeable)
} bKernel_t;

#define KERNEL() bKernel_from_TPIDR()
#define KERNEL_TPIDR() bKernel_from_TPIDR()
#define STACK_BOTTOM(ker) (&(ker->KERNEL_STACK[0])+KER_STACK_SIZE-2*sizeof(size_t))
#define KERNEL_AT(addr) ((bKernel_t*)addr)
#define RESET_TPIDR() {\
switch(GET_EL()){\
case 3:SET_SREG(TPIDR_EL3, (size_t)BAD_ADDR); \
case 2:SET_SREG(TPIDR_EL2, (size_t)BAD_ADDR); \
case 1:SET_SREG(TPIDR_EL1, (size_t)BAD_ADDR); \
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

BOOL bKernel_is_valid(bKernel_t* ker);


//kernel mutex
void bKernel_mutex_lock(bKernel_t* ker);
void bKernel_mutex_unlock(bKernel_t* ker);

//TPIDR interaction
bKernel_t* bKernel_from_TPIDR();
void bKernel_set_TPIDR(bKernel_t* ker);

//terminal mutex
void bKernel_lock_terminal(void* ker);
void bKernel_unlock_terminal(void* ker);


/*kernel reserve*/
//KERNEL SPACE RESERVATION
char* bReserve_alloc_by_PageEntry(bKernel_t* ker,size_t s, enum bPageEntry_e en);
char* bReserve_alloc(bKernel_t* ker,size_t s);
char* bReserve_free(bKernel_t* ker,void* p);
char* bReserve_nomap_unsafe(bKernel_t* ker,size_t s);
char* bReserve_alloc_unsafe(bKernel_t* ker,size_t s);
char* bReserve_free_unsafe(bKernel_t* ker,void* p);
char* bReserve_alloc_by_PageEntry_unsafe(bKernel_t* ker,size_t s, enum bPageEntry_e en);