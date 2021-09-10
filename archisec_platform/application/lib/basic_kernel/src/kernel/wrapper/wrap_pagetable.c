#include "kernel/wrapper.h"
#include <string.h>
#include <stdarg.h>
#include <aarch64/kernel_macro.h>
//********************************************
//KERNEL PAGE TABLE WRAPER
//********************************************

bPT_head_t* bKernel_init_pagetable(bKernel_t* ker, size_t size) {
	bKernel_mutex_lock(ker);
	char* tmp = bReserve_nomap_unsafe(ker, size);
	char* tmp2 = bReserve_nomap_unsafe(ker, size);
	if (tmp != BAD_ADDR) {
		ker->phys_pt_head.v = bPT_init_size(tmp, size);
		ker->phys_pt_head.v->info.TTBR=2;//TTBR1
		ker->virt_pt_head.v = bPT_init_size(tmp2, size);
		ker->virt_pt_head.v->info.TTBR=1;//TTBR0
		bKernel_mutex_unlock(ker);
		return (bPT_head_t * )tmp;
	}
	else {
		bKernel_mutex_unlock(ker);
		return BAD_ADDR;
	}

}
char* bKernel_map_phys_with_PageEntry(bKernel_t* ker,char* addr,size_t size,enum bPageEntry_e en){
	bPT_entry_t entry={bPageEntry_entry(en)};
	bMem_section_t sec={{addr},size,{BAD_ADDR}};
	bPT_map_section_with_entry(PHY_(ker,phys_pt_head),&sec,&entry,0);
	return sec.virt_addr.ptr;
}
char* bKernel_map_sec_with_PageEntry(bKernel_t* ker,bMem_section_t* sec,enum bPageEntry_e en){
	bPT_entry_t entry={bPageEntry_entry(en)};
	bPT_map_section_with_entry(PHY_(ker,virt_pt_head),&sec,&entry,0);
	return sec->virt_addr.ptr;
}

char* bKernel_allocate_phys_page(bKernel_t* ker, bPT_entry_t data, size_t size) {
	bKernel_mutex_lock(ker);
	char* tmp = bPT_new_page(PHY_(ker,phys_pt_head), data, size);
	bKernel_mutex_unlock(ker);
	return tmp;
}

char* bKernel_map_section(bKernel_t* ker, bPT_MemSection_t* sec){
	bKernel_mutex_lock(ker);
	if(sec->mem.virt_addr.ptr!=BAD_ADDR && (sec->mem.virt_addr.raw & TABLE_SELECTION_MASK)==0){
		bPT_map_section(PHY_(ker,virt_pt_head),sec);
	}else{
		bPT_entry_t data=sec->template;
		//PT_RAW_ADDRESS_SET(data.raw,sec->mem.addr.raw);
		bPT_map_section_with_entry(PHY_(ker,phys_pt_head),sec,&data,0);
		//sec->mem.virt_addr.ptr=tmp;
	}
	bKernel_mutex_unlock(ker);
	return sec->mem.virt_addr.ptr;
}
char* bKernel_physmap_section(bKernel_t* ker, bPT_entry_t data,bMem_section_t* section) {
	bKernel_mutex_lock(ker);
	PT_RAW_ADDRESS_SET(data.raw,section->addr.raw);
	char* tmp = bPT_new_page(PHY_(ker,phys_pt_head), data, section->size);
	section->virt_addr.ptr=tmp;
	bKernel_mutex_unlock(ker);
	return tmp;
}

char* bKernel_softmap_section(bKernel_t* ker, bPT_entry_t data,bMem_section_t* section) {
	bKernel_mutex_lock(ker);
	PT_RAW_ADDRESS_SET(data.raw,section->addr.raw);
	char* tmp = bPT_new_page(PHY_(ker,virt_pt_head), data, section->size);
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



