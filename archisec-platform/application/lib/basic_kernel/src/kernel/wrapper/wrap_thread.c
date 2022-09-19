#include "kernel/wrapper.h"
#include <string.h>
#include <stdarg.h>
#include <aarch64/kernel_macro.h>

//******************************************
//THREAD AND KERNEL WRAPPER
//******************************************

bThread_t* bKernel_create_thread(bKernel_t* ker, bPT_head_t* head, size_t s) {
	bKernel_mutex_lock(ker);
	//dbg_printf("size=%llx\n", s);
	//dbg_printf("ker->t_head=%llx\n", ker->th_head);
	char* mem = bReserve_alloc_unsafe(ker, sizeof(bThread_table_t));

	if (mem == BAD_ADDR) {
		bKernel_mutex_unlock(ker);
		return BAD_ADDR;
	}

	bThread_table_t* th_table = bThread_table_init(mem);
	bThread_t* t= &(th_table->th);
	//buffer_printf_unsafe(buff_kernel, 100, "ker->t_head=%llx\n", ker->th_head);
	//buffer_printf_unsafe(buff_kernel, 100, "ker->alloc_head=%llx\n", ker->alloc_head);
	//buffer_printf_unsafe(buff_kernel, 100, "size=%llx\n", s);
	t->heap_ptr.v = bKernel_alloc(ker, s);
	//buffer_printf_unsafe(buff_kernel, 100, "ker->t_head=%llx\n", ker->th_head);
	//buffer_printf_unsafe(buff_kernel, 100, "t->heap_ptr=%llx\n", t->heap_ptr);
	t->stack_ptr.v =(void*)((((size_t)PHY_(t,heap_ptr)) + s -sizeof(void*))& ~0xf);
	t->pt_head.v = head;
	//buffer_printf_unsafe(buff_kernel, 100, "ker->t_head=%llx\n", ker->th_head);
	if (PHY_(ker,th_head) == BAD_ADDR) {
		ker->th_head.v = th_table;

	}
	else {
		bThread_table_t* curr = PHY_(ker,th_head);
		while (PHY_(curr,next_th) != BAD_ADDR)curr = PHY_(curr,next_th);
		curr->next_th.v = th_table;

	}
	ker->thread_count += 1;
	bKernel_mutex_unlock(ker);
	
	return  t;
}
#define PHYS_TO_VIRT(a) ((char*)(0x0000ffffffffffff&(size_t)a))

bThread_t* bKernel_thread_by_id(bKernel_t* ker, int id) {

	//bKernel_mutex_lock(ker);
	register bThread_table_t* curr = PHY_(ker,th_head);// (GET_EL()>1)?(bThread_table_t*)PHYS_TO_VIRT(ker->th_head):ker->th_head;
	if (curr != BAD_ADDR){
		for (register int i = 0; i < id; i++) {
			if (PHY_(curr,next_th) == BAD_ADDR)goto error;
			curr =PHY_(curr,next_th); // (GET_EL()>1)?(bThread_table_t*)PHYS_TO_VIRT(curr->next_th):curr->next_th;
		}
		//bKernel_mutex_unlock(ker);
		return &(curr->th); //(GET_EL()>1)?(bThread_t*)PHYS_TO_VIRT(&(curr->th)):&(curr->th);
	error:
		//bKernel_mutex_unlock(ker);
		return BAD_ADDR;
	}
	else {
		//bKernel_mutex_unlock(ker);
		return BAD_ADDR;
	}

}
