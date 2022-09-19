#include "kernel/wrapper.h"
#include <string.h>
#include <stdarg.h>
#include <aarch64/kernel_macro.h>




//
//
//

//page_id (palloc)
//1 -> kernel level alloc
#define PALLOC_KERNEL_PAGE_ENTRY \
	 (PT_HIGH_PXN|PT_HIGH_UXN|PT_LOW_AF | PT_LOW_SH_INNER | PT_LOW_AP_RW_EL1 | PT_LOW_IDX3)
//2-> thread level alloc (vmap on the virt table)
#define PALLOC_USER_PAGE_ENTRY \
	 (PT_HIGH_PXN|PT_HIGH_UXN|PT_LOW_AF | PT_LOW_SH_INNER | PT_LOW_AP_RW_EL0 | PT_LOW_IDX3)
//3-> kernel level alloc (executable)
#define PALLOC_KERNEL_EXEC_PAGE_ENTRY \
	 (PT_LOW_AF|PT_HIGH_UXN| PT_LOW_SH_INNER | PT_LOW_AP_RW_EL1 | PT_LOW_IDX3)
enum bWrapper_alloc_e {
	KERNEL_PAGE,
	USER_PAGE,
	KERNEL_EXEC_PAGE
};


#define USER_VMAP_ORIGIN 0x100000000ULL
#define GRANULAR_S (4*1024)
#define NEW_PAGE_SIZE (16*1024)
#define NEW_PAGE_SIZE_2 (2 * 1024 * 1024)
#define NEW_MASTER_PAGE_SIZE (8*1024)

#define MIN(A,B) (A<B ?A:B)

bPalloc_t* bKernel_palloc_select(bKernel_t* ker){
	if (BAD(PHY_(ker,paged_alloc))){
		return PHY_(ker,low_paged_alloc);
	}else{
		return PHY_(ker,paged_alloc);
	}
}
void bKernel_init_paged_alloc(bKernel_t* ker, size_t s) {
	bKernel_mutex_lock(ker);
	//buffer_printf_unsafe(buff_kernel, 100, "temp=%llx", temp);
	bMem_section_t sec=bKernel_ram_alloc(ker,s);
	if(sec.addr.raw<0x100000000ull){
		size_t max_32bit_s=0x100000000ull-sec.addr.raw;
		bMem_section_t lowsec={{.raw=sec.addr.raw},.size=MIN(max_32bit_s,sec.size),{.raw=sec.virt_addr.raw}};
		sec.addr.raw+=lowsec.size;
		sec.virt_addr.raw+=lowsec.size;
		sec.size-=lowsec.size;
		ker->low_paged_alloc.v = bPalloc_init(lowsec.virt_addr.ptr,lowsec.size,GRANULAR_S);
		dbg_printf("low page alloc initied @%llx, s=%llx\n", lowsec.virt_addr.ptr,lowsec.size);
	}
	if(sec.size>0)
		ker->paged_alloc.v = bPalloc_init(sec.virt_addr.ptr,sec.size,GRANULAR_S);
	else 
		ker->paged_alloc.v=BAD_ADDR;
	dbg_printf("page alloc initied @%llx, s=%llx\n", sec.virt_addr.ptr,sec.size);
	//buffer_printf_unsafe(buff_kernel, 100, "ker->alloc_head@%llx=%llx\n", &(ker->alloc_head), ker->alloc_head);
	bKernel_mutex_unlock(ker);

}

void bKernel_low_palloc_new_master_page(bKernel_t* ker){
	char* page_base=bPalloc_get_new_page(PHY_(ker,paged_alloc),NEW_MASTER_PAGE_SIZE);
	bPalloc_add_page(PHY_(ker,low_paged_alloc),page_base,NEW_MASTER_PAGE_SIZE,BAD_ADDR,0);
}

void bKernel_palloc_new_master_page(bKernel_t* ker){
	char* page_base=bPalloc_get_new_page(PHY_(ker,paged_alloc),NEW_MASTER_PAGE_SIZE);
	bPalloc_add_page(PHY_(ker,paged_alloc),page_base,NEW_MASTER_PAGE_SIZE,BAD_ADDR,0);
}


#define ENUM_ALLOC_SWITCH(PAGE_ENTRY,page_id) \
	entry.raw=PAGE_ENTRY;\
	bPT_map_section_with_entry(PHY_(ker,virt_pt_head),&sec,&entry,FALSE);\
	bPalloc_add_page(palloc,page_base,s,page_vbase,page_id);

void bWrapper_palloc_new_page(bKernel_t* ker,bPalloc_t* palloc,size_t s,enum bWrapper_alloc_e type){
	if(s>NEW_PAGE_SIZE_2){
		size_t mask=(GRANULAR_S-1);
		s=(~mask)&(s+mask);
	}else if(s<NEW_PAGE_SIZE){
		s=NEW_PAGE_SIZE;//s<NEW_PAGE_SIZE
	}else{
		s=NEW_PAGE_SIZE_2;//s<NEW_PAGE_SIZE_2;
	}
	char* page_base=bPalloc_get_new_page(palloc,s);//asking for palloc for the space for a new page
	char* page_vbase=(char*)USER_VMAP_ORIGIN+bPalloc_offset_from_base(palloc,(size_t)page_base);
	bMem_section_t sec; sec.addr.ptr=page_base;sec.size=s;sec.virt_addr.ptr=page_vbase;
	bPT_entry_t entry;
	switch(type){
		case KERNEL_EXEC_PAGE: 
			ENUM_ALLOC_SWITCH(PALLOC_KERNEL_EXEC_PAGE_ENTRY,3);
		break;
		case KERNEL_PAGE:
			ENUM_ALLOC_SWITCH(PALLOC_KERNEL_PAGE_ENTRY,1);
		break;
		case USER_PAGE: 
			ENUM_ALLOC_SWITCH(PALLOC_USER_PAGE_ENTRY,2);
		break;
	}
	bPalloc_dbg_info(palloc);
	
}




void* bKernel_palloc(bKernel_t* ker, size_t s,BOOL kernel){
	int error;char* ptr=BAD_ADDR,*vptr;
	int page_type=(kernel)?1:2;
	bPalloc_t* palloc=bKernel_palloc_select(ker);
	bPalloc_t* low_palloc=PHY_(ker,low_paged_alloc);
	while(ptr==BAD_ADDR){
		ptr=bPalloc_alloc(palloc,s,page_type,&error,&vptr);
		if(error==0)return BAD_ADDR;
		if(error==1){
			bWrapper_palloc_new_page(ker,palloc,s,kernel?KERNEL_PAGE:USER_PAGE);
		}
		if(error==2){
			if(low_palloc==palloc)
				bKernel_low_palloc_new_master_page(ker);
			else
			 	bKernel_palloc_new_master_page(ker);
		}
	}
	return (kernel?ptr:vptr);
}

void* bKernel_low_palloc(bKernel_t* ker, size_t s,BOOL kernel){
	int error;char* ptr=BAD_ADDR,* vptr=BAD_ADDR;
	int page_type=(kernel)?1:2;
	bPalloc_t* palloc=PHY_(ker,low_paged_alloc);
	while(ptr==BAD_ADDR){
		ptr=bPalloc_alloc(palloc,s,page_type,&error,&vptr);
		if(ptr==BAD_ADDR && error==0)return BAD_ADDR;
		if(ptr==BAD_ADDR && error==1){
			bWrapper_palloc_new_page(ker,palloc,s,kernel?KERNEL_PAGE:USER_PAGE);
		}
		if(ptr==BAD_ADDR && error==2){
			bKernel_low_palloc_new_master_page(ker);
		}
	}
	return (kernel?ptr:vptr);
}
void* bKernel_low_pfree(bKernel_t* ker, void* ptr){
	bPalloc_t* palloc=PHY_(ker,low_paged_alloc);
	BOOL tmp=bPalloc_free(palloc,ptr);
	return tmp?GOOD_ADDR:BAD_ADDR;
}
void* bKernel_pfree(bKernel_t* ker, void* ptr){
	bPalloc_t* palloc=bKernel_palloc_select(ker);
	BOOL tmp=bPalloc_free(palloc,ptr);
	return tmp?GOOD_ADDR:BAD_ADDR;
}