#include "kernel_wrapper.h"
//********************************************
//KERNEL PAGE TABLE WRAPER
//********************************************

bPT_head_t* bKernel_init_pagetable(bKernel_t* ker, size_t size) {
	bKernel_mutex_lock(ker);
	char* tmp = bKernel_reserve_unsafe(ker, size);
	char* tmp2 = bKernel_reserve_unsafe(ker, size);
	if (tmp != BAD_ADDR) {
		ker->phys_pt_head = bPT_init_size(tmp, size);
		ker->phys_pt_head->info.TTBR=2;//TTBR1
		ker->virt_pt_head = bPT_init_size(tmp2, size);
		ker->virt_pt_head->info.TTBR=1;//TTBR0
		bKernel_mutex_unlock(ker);
		return (bPT_head_t * )tmp;
	}
	else {
		bKernel_mutex_unlock(ker);
		return BAD_ADDR;
	}

}


char* bKernel_allocate_phys_page(bKernel_t* ker, bPT_entry_t data, size_t size) {
	bKernel_mutex_lock(ker);
	char* tmp = bPT_new_page(ker->phys_pt_head, data, size);
	bKernel_mutex_unlock(ker);
	return tmp;
}

char* bKernel_map_section(bKernel_t* ker, bPT_entry_t data,bMem_section_t* section) {
	bKernel_mutex_lock(ker);
	PT_RAW_ADRESS_SET(data.raw,section->addr.raw);
	char* tmp = bPT_new_page(ker->virt_pt_head, data, section->size);
	section->virt_addr.ptr=tmp;
	bKernel_mutex_unlock(ker);
	return tmp;
}
char* bKernel_physmap_section(bKernel_t* ker, bPT_entry_t data,bMem_section_t* section) {
	bKernel_mutex_lock(ker);
	PT_RAW_ADRESS_SET(data.raw,section->addr.raw);
	char* tmp = bPT_new_page(ker->phys_pt_head, data, section->size);
	section->virt_addr.ptr=tmp;
	bKernel_mutex_unlock(ker);
	return tmp;
}

//********
//THREAD AND KERNEL WRAPER
//********






bThread_t* bKernel_create_thread(bKernel_t* ker, bPT_head_t* head, size_t s) {
	bKernel_mutex_lock(ker);
	//dbg_printf("size=%llx\n", s);
	//dbg_printf("ker->t_head=%llx\n", ker->th_head);
	char* mem = bKernel_reserve_unsafe(ker, sizeof(bThread_table_t));

	if (mem == BAD_ADDR) {
		bKernel_mutex_unlock(ker);
		return BAD_ADDR;
	}

	bThread_table_t* th_table = bThread_table_init(mem);
	bThread_t* t= &(th_table->th);
	//buffer_printf_unsafe(buff_kernel, 100, "ker->t_head=%llx\n", ker->th_head);
	//buffer_printf_unsafe(buff_kernel, 100, "ker->alloc_head=%llx\n", ker->alloc_head);
	//buffer_printf_unsafe(buff_kernel, 100, "size=%llx\n", s);
	t->heap_ptr = bAlloc_alloc(ker->alloc_head, s);
	//buffer_printf_unsafe(buff_kernel, 100, "ker->t_head=%llx\n", ker->th_head);
	//buffer_printf_unsafe(buff_kernel, 100, "t->heap_ptr=%llx\n", t->heap_ptr);
	t->stack_ptr = (void*)(((size_t)t->heap_ptr) + s);
	t->pt_head = head;
	//buffer_printf_unsafe(buff_kernel, 100, "ker->t_head=%llx\n", ker->th_head);
	if (ker->th_head == BAD_ADDR) {
		ker->th_head = th_table;

	}
	else {
		bThread_table_t* curr = ker->th_head;
		while (curr->next_th != BAD_ADDR)curr = curr->next_th;
		curr->next_th = th_table;

	}
	ker->thread_count += 1;
	bKernel_mutex_unlock(ker);
	
	return  t;
}
#define PHYS_TO_VIRT(a) ((char*)(0x0000ffffffffffff&(size_t)a))
bThread_t* bKernel_thread_by_id(bKernel_t* ker, int id) {

	//bKernel_mutex_lock(ker);
	register bThread_table_t* curr = (GET_EL()>1)?(bThread_table_t*)PHYS_TO_VIRT(ker->th_head):ker->th_head;
	if (curr != BAD_ADDR) {
		for (register int i = 0; i < id; i++) {
			if (curr->next_th == BAD_ADDR)goto error;
			curr = (GET_EL()>1)?(bThread_table_t*)PHYS_TO_VIRT(curr->next_th):curr->next_th;
		}
		//bKernel_mutex_unlock(ker);
		return (GET_EL()>1)?(bThread_t*)PHYS_TO_VIRT(&(curr->th)):&(curr->th);
	error:
		//bKernel_mutex_unlock(ker);
		return BAD_ADDR;
	}
	else {
		//bKernel_mutex_unlock(ker);
		return BAD_ADDR;
	}

}


//*************************************
//ALLOC WRAPPER 
//*************************************

void bKernel_init_alloc_table(bKernel_t* ker, size_t s) {

	bKernel_mutex_lock(ker);
	//buffer_printf_unsafe(buff_kernel, 100, "temp=%llx", temp);
	bMem_section_t sec=bKernel_ram_alloc(ker,s);
	ker->alloc_head = bAlloc_init_table(sec.virt_addr.ptr, sec.size);
	//buffer_printf_unsafe(buff_kernel, 100, "ker->alloc_head@%llx=%llx\n", &(ker->alloc_head), ker->alloc_head);
	bKernel_mutex_unlock(ker);

}


void* bKernel_alloc(bKernel_t* ker, size_t s) {
	void* temp;
	bKernel_mutex_lock(ker);

	temp = bAlloc_alloc(ker->alloc_head, s);

	bKernel_mutex_unlock(ker);
	return temp;
}

void* bKernel_free(bKernel_t* ker, void* addr) {
	void* temp;
	bKernel_mutex_lock(ker);

	temp = bAlloc_free(ker->alloc_head, addr);

	bKernel_mutex_unlock(ker);
	return temp;
}


//*****************************************************************
//DTB/DEVICE WRAPPER
//*****************************************************************
extern char _bootmem_start,_bootmem_end;
void bKernel_dtb_extract(bKernel_t* ker){
	//ker->cpu_count = bDTB_count_CPU(ker->dtb.addr.ptr);
	
	//bDTB_dbg_info(ker->dtb.virt_addr.ptr);
	bPT_head_t* demo_table = bPT_init_size(bKernel_alloc(ker,10*1024*1024),10*1024*1024);
	demo_table->info.TTBR= 2;
	bMem_section_t boot_sec=bMem_section_init(&_bootmem_start,&_bootmem_end);
	bMem_section_t dev_sec=bDTB_get_device_bound(ker->dtb.virt_addr.ptr);
	bMem_section_t ram_sec=bDTB_get_ram(ker->dtb.virt_addr.ptr);
	ram_sec.virt_addr.raw=ram_sec.addr.raw;
	dev_sec.virt_addr.raw=dev_sec.addr.raw;
	boot_sec.virt_addr.raw=boot_sec.addr.raw;

	bPT_entry_t ram_entry=DEFAULT_TABLE_ENTRY,dev_entry=DEFAULT_TABLE_ENTRY,boot_entry=DEFAULT_TABLE_ENTRY;
	dbg_printf("ram_entry=%llx,dev_entry=%llx,boot_entry=%llx\n",ram_entry.raw,dev_entry.raw,boot_entry.raw);
	ram_entry.raw|= PT_LOW_AF | PT_LOW_SH_INNER | PT_LOW_AP_RW_EL1 | PT_LOW_IDX2;
	dev_entry.raw|= PT_LOW_AF | PT_LOW_SH_INNER | PT_LOW_AP_RW_EL1 | PT_LOW_IDX0;
	boot_entry.raw|= PT_LOW_AF | PT_LOW_SH_INNER | PT_LOW_AP_R_EL1 | PT_LOW_IDX3;
	bPT_page_info_t ram_info=bPT_map_section(demo_table ,&ram_sec,&ram_entry,0);
	bPT_page_info_t dev_info=bPT_map_section(demo_table ,&dev_sec,&dev_entry,0);
	bPT_page_info_t boot_info=bPT_map_section(demo_table ,&boot_sec,&boot_entry,0);
	bMem_section_info(&ram_sec);
	bMem_section_info(&dev_sec);
	bMem_section_info(&boot_sec);
	//bPT_head_dbg_info(demo_table,0);

	bList_t* list=bDTB_extract_device(ker->dtb.virt_addr.raw,NULL,NULL,"uart");
	dbg_printf("list[%lli]=>h=%llx,t=%llx\n",list->length,list->head,list->tail);
	bList_foreach(item,list){
		bDevice_t* dev=item->data;
		dbg_printf("dev PA=%llx;VA=%llx\n",dev->paddr,dev->range);
	}
	bPT_dbg_page_info(&ram_info);
	bPT_dbg_page_info(&dev_info);
	bPT_dbg_page_info(&boot_info);
}