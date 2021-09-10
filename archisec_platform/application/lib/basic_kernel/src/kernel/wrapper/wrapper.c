#include "kernel/wrapper.h"
#include <string.h>
#include <stdarg.h>
#include <aarch64/kernel_macro.h>

bList_t* bKernel_reserve_list(bKernel_t* ker){
	return bList_init((bList_allocator_t)bReserve_alloc,ker,(bList_deallocator_t)bReserve_free,ker);
}
bList_t* bKernel_alloc_list(bKernel_t* ker){
	return bList_init((bList_allocator_t)bKernel_alloc,ker,(bList_deallocator_t)bKernel_free,ker);
}
void bKernel_free_list(bList_t* list){
	bList_clean(list,0);
}
