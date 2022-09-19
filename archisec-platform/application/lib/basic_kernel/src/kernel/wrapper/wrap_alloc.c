#include "kernel/wrapper.h"
#include <string.h>
#include <stdarg.h>
#include <aarch64/kernel_macro.h>

//*************************************
//ALLOC WRAPPER 
//*************************************

/*
void bKernel_init_alloc_table(bKernel_t* ker, size_t s) {

	bKernel_mutex_lock(ker);
	//buffer_printf_unsafe(buff_kernel, 100, "temp=%llx", temp);
	bMem_section_t sec=bKernel_ram_alloc(ker,s);
	ker->alloc_head.v = bAlloc_init_table(sec.virt_addr.ptr, sec.size);
	//buffer_printf_unsafe(buff_kernel, 100, "ker->alloc_head@%llx=%llx\n", &(ker->alloc_head), ker->alloc_head);
	bKernel_mutex_unlock(ker);

}
*/

void* bKernel_alloc(bKernel_t* ker, size_t s) {
	void* temp;
	bKernel_mutex_lock(ker);
	
	temp = bKernel_low_palloc(ker, s,TRUE);

	bKernel_mutex_unlock(ker);
	return temp;
}

void* bKernel_free(bKernel_t* ker, void* addr) {
	void* temp;
	bKernel_mutex_lock(ker);

	temp = bKernel_low_pfree(ker, addr);

	bKernel_mutex_unlock(ker);
	return temp;
}
