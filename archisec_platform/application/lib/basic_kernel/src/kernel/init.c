//BASIC KERNEL STRUCTURE
#include "kernel/kernel.h"

bKernel_t* bKernel_init(void* addr){
	register bKernel_t* this_k = (bKernel_t*)addr;
	this_k->this_addr = addr;
	this_k->kernel_space = sizeof(bKernel_t);
	this_k->kernel_m = CONST_INIT_MUTEX;
	this_k->terminal_m = CONST_INIT_MUTEX;
	this_k->virt_pt_head.v = BAD_ADDR;
	this_k->phys_pt_head.v = BAD_ADDR;
	this_k->th_head.v=BAD_ADDR;
	this_k->alloc_head.v = BAD_ADDR;
	this_k->kernel_alloc_head.v = BAD_ADDR;
	this_k->reserve_alloc_head.v=BAD_ADDR;
	this_k->unreserved_ram.addr.ptr = this_k->this_addr + this_k->kernel_space ;
	
	//this_k->dbg_buffer[KERNEL_DBG_BUFFER_SIZE-1];
	this_k->cpu_count = 0;
	this_k->cpu_initied = 0;
	this_k->thread_count = 0;
	//
	INIT_EVENT_f(this_k->kernel_initied,1);
	//UARTS
	this_k->uart_list=BAD_ADDR;
	this_k->dbg_uart.paddr=BAD_ADDR;
	this_k->dbg_uart.vaddr=BAD_ADDR;
	
	//bAlloc_init_table(this_k->kernel_alloc_head, KERNEL_RESERVED_SPACE);

	this_k->terminal_dyn_alloc.v=BAD_ADDR;
	this_k->terminal_dyn_alloc_s=BAD_ADDR_ULL;

	return this_k;
}