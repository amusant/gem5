#include "kernel/wrapper.h"
#include <string.h>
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

char* bKernel_map_section(bKernel_t* ker, bPT_MemSection_t* sec){
	bKernel_mutex_lock(ker);
	if(sec->mem.virt_addr.raw!=BAD_ADDR){
		bPT_map_section(ker->virt_pt_head,sec);
	}else{
		bPT_entry_t data=sec->template;
		PT_RAW_ADRESS_SET(data.raw,sec->mem.addr.raw);
		char* tmp = bPT_new_page(ker->virt_pt_head, data, sec->mem.size);
		sec->mem.virt_addr.ptr=tmp;
		bKernel_mutex_unlock(ker);
	}
	
	return sec->mem.virt_addr.ptr;
}
char* bKernel_physmap_section(bKernel_t* ker, bPT_entry_t data,bMem_section_t* section) {
	bKernel_mutex_lock(ker);
	PT_RAW_ADRESS_SET(data.raw,section->addr.raw);
	char* tmp = bPT_new_page(ker->phys_pt_head, data, section->size);
	section->virt_addr.ptr=tmp;
	bKernel_mutex_unlock(ker);
	return tmp;
}

char* bKernel_dev_vaddr(bKernel_t* ker,char* addr){
	if(ker->dev_map.mem.addr.ptr!=BAD_ADDR){
		return (char*)(addr-ker->dev_map.mem.addr.raw)+ker->dev_map.mem.virt_addr.raw;
	}else{
		return addr;
	}
}


bList_t* bKernel_reserve_list(bKernel_t* ker){
	return bList_init(bKernel_reserve,ker,bKernel_unreserve,ker);
}
bList_t* bKernel_alloc_list(bKernel_t* ker){
	return bList_init(bKernel_alloc,ker,bKernel_free,ker);
}
void bKernel_free_list(bList_t* list){
	bList_clean(list,0);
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
	t->heap_ptr = bKernel_alloc(ker, s);
	//buffer_printf_unsafe(buff_kernel, 100, "ker->t_head=%llx\n", ker->th_head);
	//buffer_printf_unsafe(buff_kernel, 100, "t->heap_ptr=%llx\n", t->heap_ptr);
	t->stack_ptr = (void*)(((size_t)t->heap_ptr) + s-sizeof(void*));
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
	void* dtb=bMem_section_CurrAddr(&ker->dtb).ptr;
	ker->cpu_count = bDTB_count_CPU(dtb);
	//bDTB_dbg_info(ker->dtb.virt_addr.ptr);
	//bPT_head_t* demo_table = bPT_init_size(bKernel_alloc(ker,10*1024*1024),10*1024*1024);
	//demo_table->info.TTBR= 2;
	//bPT_MemSection_t bootmem_map;
	//bPT_MemSection_t devices_map;
	//bPT_MemSection_t ram_map;

	ker->bootmem_map.mem=bMem_section_init(&_bootmem_start,&_bootmem_end);
	ker->dev_map.mem=bDTB_get_device_bound(dtb);
	ker->ram_map.mem=bDTB_get_ram(dtb);


	ker->bootmem_map.mem.virt_addr.raw=ker->bootmem_map.mem.addr.raw;
	ker->dev_map.mem.virt_addr.raw=ker->dev_map.mem.addr.raw;
	ker->ram_map.mem.virt_addr.raw=ker->ram_map.mem.addr.raw;

	bPT_entry_t ram_entry=DEFAULT_TABLE_ENTRY,dev_entry=DEFAULT_TABLE_ENTRY,boot_entry=DEFAULT_TABLE_ENTRY;
	ker->ram_map.template.raw|= PT_LOW_AF | PT_LOW_SH_OUTER | PT_LOW_AP_RW_EL1 | PT_LOW_IDX1;
	ker->dev_map.template.raw|= PT_LOW_AF | PT_LOW_SH_OUTER  | PT_LOW_AP_RW_EL1 | PT_LOW_IDX0;
	ker->bootmem_map.template.raw|= PT_LOW_AF | PT_LOW_SH_OUTER  | PT_LOW_AP_R_EL1 | PT_LOW_IDX1;
	bPT_page_info_t ram_info=bPT_map_section(ker->phys_pt_head,&ker->ram_map);
	bPT_page_info_t dev_info=bPT_map_section(ker->phys_pt_head ,&ker->dev_map);
	bPT_page_info_t boot_info=bPT_map_section(ker->phys_pt_head ,&ker->bootmem_map);
	//bPT_head_dbg_info(demo_table,0);

	bList_t* list=bKernel_reserve_list(ker);
	bDTB_extract_device(list,dtb,NULL,NULL,"uart");


	ker->uart_list=bKernel_reserve_list(ker);
	bList_foreach(item,list){
		bDevice_t* dev=item->data;
		dev->vaddr=bKernel_dev_vaddr(ker,dev->paddr);
		bUART_t uart=bUART_init(dev,dtb);
		*((bUART_t*)bList_push(ker->uart_list,sizeof(bUART_t)))=uart;
		bUART_t* uart2=ker->uart_list->tail->data; 
	}
	bKernel_free_list(list);
}

char* bKernel_get_boot_args(bKernel_t* ker){
	return bDTB_get_boot_args(bMem_section_CurrAddr(&ker->dtb).ptr);
}
void bKernel_extract_args(bKernel_t * ker){
	
	char* bootargs=bKernel_get_boot_args(ker);
	//dbg_printf("%s\n",bootargs);
	char* commandline=bootargs;
	char* pch=strpbrk ( commandline,"\" '");

	char* comma_start=NULL;
	char* comma_end=NULL;
	char* last_pch=commandline;
	bList_t* arg_list=bKernel_alloc_list(ker);
	while(*last_pch!='\0'){
		if(*(pch)=='\"' || *(pch)=='\''){
			if(comma_start==NULL){
				comma_start=pch;
			}else if(comma_end==NULL){
			  comma_end=pch;
			}
		}else{
			int len=0;
			if(comma_start==NULL && comma_end==NULL){
				len=pch-last_pch;
				comma_start=last_pch;
				comma_end=pch;
				
			}else if(comma_start!=NULL && comma_end!=NULL){
				len=comma_end-comma_start;
			}
			if(len>0){
				char* arg;
				arg=bKernel_alloc(ker,len);
				strncpy(arg,comma_start+1,len);
				arg[len-1]='\0';
				*((char**)bList_push(arg_list,sizeof(char*)))=arg;
			}
			if(comma_start!=NULL && comma_end!=NULL){
				comma_start=NULL;
				comma_end=NULL;
			}				
		}
		last_pch=pch;
		if(pch!=NULL)pch=strpbrk (pch+1,"\" '");
		if(pch==NULL)pch=commandline+strlen(commandline);
	}
	size_t len;
	ker->argv=bList_to_array(arg_list,&len);
	ker->argc=len;
	bKernel_free_list(arg_list);
	
}

//kernel UART
int bKernel_have_uart(bKernel_t* ker){
	return (ker->uart_list!=BAD_ADDR && ker->uart_list->length>0);
}

bUART_t* bKernel_get_uart(bKernel_t * ker,int i){
	if(i<ker->uart_list->length){
		return (bUART_t*)bList_index(ker->uart_list,i);
	}else{
		return BAD_ADDR;
	}
	 
}

void bKernel_uart_write(bKernel_t * ker,int i,char* s,int len){
	bUART_t* uart;
	
	if(i<ker->uart_list->length){
		uart=bList_index(ker->uart_list,i);
	}else{
		uart=bList_index(ker->uart_list,0);
	}
	if(uart!=BAD_ADDR){
		bUART_write(uart,s,len);
	}	 
}

void bKernel_uart_putchar(bKernel_t * ker,int i,char c){
	bUART_t* uart;
	if(i<ker->uart_list->length){
		uart=bList_index(ker->uart_list,i);
	}else{
		uart=bList_index(ker->uart_list,0);
	}
	if(uart!=BAD_ADDR){
		bUART_putchar(uart,c);
	}	 
}