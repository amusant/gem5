
#include "kernel/kernel.h"
#include "kernel/page_entry.h"
#include "kernel/wrapper.h"
//*************************
//KERNEL SPACE RESERVATION
//*************************
#define DEFAULT_RESERVE_ENTRY {(PT_HIGH_PXN|PT_HIGH_UXN|PT_LOW_AF | PT_LOW_SH_INNER | PT_LOW_AP_RW_EL1 | PT_LOW_IDX3)}
#define MIN_PAGE_SIZE (4*1024)
#define INTER_PAGE_SIZE (2*1024 * 1024)

void bReserve_init(bKernel_t* ker){
	if(PHY_(ker,reserve_alloc_head)==BAD_ADDR)
		ker->reserve_alloc_head.v=bPalloc_init(ker->KERNEL_RESERVED, KERNEL_RESERVED_SPACE,4*1024);
}

void bReserve_new_page(bKernel_t* ker,size_t s,enum bPageEntry_e en){
	if(en==bPageEntry_MASTER_PAGE){
		s=4*1024;
	}else{
		if(s<MIN_PAGE_SIZE){
			s=MIN_PAGE_SIZE;
		}else if(s<INTER_PAGE_SIZE){
			s=INTER_PAGE_SIZE;
		}else{
			s=s;//don't change it
		}
	}
	char* tmp=bPalloc_get_new_page(PHY_(ker,reserve_alloc_head),s);
	bPT_entry_t entry={.raw=bPageEntry_entry(en)};
	if(entry.raw!=BAD_ADDR_ULL)bKernel_map_phys_with_PageEntry(ker,tmp,s,en);
	bPalloc_add_page(PHY_(ker,reserve_alloc_head),tmp,s,BAD_ADDR,bPageEntry_to_page_id(en));
}

void bReserve_clean(bKernel_t* ker) {
	bPalloc_page_info_t info;
	while(bPalloc_gc_page(PHY_(ker,reserve_alloc_head),&info)){
		enum bPageEntry_e en=bPageEntry_from_page_id(info.i_page_type);
		if(bPageEntry_entry(en)!=BAD_ADDR_ULL){
			bMem_section_t sec={{info.i_hpage_addr},info.i_hpage_size,{BAD_ADDR}};
			bPT_entry_t entry=DEFAULT_RESERVE_ENTRY;
			bPT_map_section_with_entry(PHY_(ker,phys_pt_head),&sec,&entry,0);
			/*unmap/restore default entry*/
		}		
	}
}


char* bReserve_alloc_by_PageEntry(bKernel_t* ker,size_t s, enum bPageEntry_e en){
	bKernel_mutex_lock(ker);
	char* tmp=bReserve_alloc_by_PageEntry(ker,s,en);
	bKernel_mutex_unlock(ker);
	return tmp;
}

char* bReserve_nomap(bKernel_t* ker,size_t s) {
	bKernel_mutex_lock(ker);
	char* tmp=bReserve_alloc_by_PageEntry_unsafe(ker, s,bPageEntry_NOMAP_PAGE);
	bKernel_mutex_unlock(ker);
	return tmp;
}

char* bReserve_alloc(bKernel_t* ker,size_t s) {
	bKernel_mutex_lock(ker);
	char* tmp=bReserve_alloc_unsafe(ker, s);
	bKernel_mutex_unlock(ker);
	return tmp;
}

char* bReserve_free(bKernel_t* ker,void* p) {
	bKernel_mutex_lock(ker);
	char* tmp=bReserve_free_unsafe(ker,p);
	bKernel_mutex_unlock(ker);
	return tmp;
}


char* bReserve_alloc_by_PageEntry_unsafe(bKernel_t* ker,size_t s, enum bPageEntry_e en){
	bReserve_init(ker);
	int error;char* ptr=BAD_ADDR,* vptr=BAD_ADDR;
	bPalloc_t* palloc=PHY_(ker,reserve_alloc_head);
	while(ptr==BAD_ADDR){
		ptr=bPalloc_alloc(palloc,s,bPageEntry_to_page_id(en),&error,&vptr);
		if(ptr==BAD_ADDR && error==0)return BAD_ADDR;
		if(ptr==BAD_ADDR && error==1){
			bReserve_new_page(ker,s,en);
		}
		if(ptr==BAD_ADDR && error==2){
			 bReserve_new_page(ker,MIN_PAGE_SIZE,bPageEntry_MASTER_PAGE);//new master page
		}
	}
	return ptr;//there are not virtual address (all adress are physical addresses)
}

char* bReserve_nomap_unsafe(bKernel_t* ker,size_t s) {
	char* tmp=bReserve_alloc_by_PageEntry_unsafe(ker,s, bPageEntry_NOMAP_PAGE);
	return tmp;
}

char* bReserve_alloc_unsafe(bKernel_t* ker,size_t s) {
	char* tmp=bReserve_alloc_by_PageEntry_unsafe(ker,s, bPageEntry_NOMAP_PAGE);
	return tmp;
}




char* bReserve_free_unsafe(bKernel_t* ker,void* p) {
	bPalloc_t* palloc=PHY_(ker,reserve_alloc_head);
	BOOL success=bPalloc_free(palloc, p);
	bReserve_clean(ker);
	return success?GOOD_ADDR:BAD_ADDR;
}