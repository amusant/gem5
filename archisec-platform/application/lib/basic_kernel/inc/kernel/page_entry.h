#pragma once
#include <stddef.h>
#include "tools/pagetable.h"
//page_id (palloc)
//0 -> kernel level alloc
#define BPE_MASTER_PAGE_ENTRY \
	 (PT_HIGH_PXN|PT_HIGH_UXN|PT_LOW_AF | PT_LOW_SH_INNER | PT_LOW_AP_RW_EL1 | PT_LOW_IDX3)
//1 -> ignore map => don't map anything
#define BPE_NOMAP_PAGE_ENTRY \
	BAD_ADDR_ULL
//2 -> kernel level alloc
#define BPE_KERNEL_PAGE_ENTRY \
	 (PT_HIGH_PXN|PT_HIGH_UXN|PT_LOW_AF | PT_LOW_SH_INNER | PT_LOW_AP_RW_EL1 | PT_LOW_IDX3)
//3-> thread level alloc (vmap on the virt table)
#define BPE_USER_PAGE_ENTRY \
	 (PT_HIGH_PXN|PT_HIGH_UXN|PT_LOW_AF | PT_LOW_SH_INNER | PT_LOW_AP_RW_EL0 | PT_LOW_IDX3)
//4-> kernel level alloc (executable)
#define BPE_KERNEL_EXEC_PAGE_ENTRY \
	 (PT_LOW_AF|PT_HIGH_UXN| PT_LOW_SH_INNER | PT_LOW_AP_RW_EL1 | PT_LOW_IDX3)
//5-> thread level alloc (executable)	 
#define BPE_USER_EXEC_PAGE_ENTRY \
	 (PT_LOW_AF | PT_LOW_SH_INNER | PT_LOW_AP_R_EL0 | PT_LOW_IDX3)
#define BPE_USER_PAGETABLE_PAGE_ENTRY \
	 (PT_HIGH_PXN|PT_HIGH_UXN|PT_LOW_AF | PT_LOW_SH_INNER | PT_LOW_AP_RW_EL1 | PT_LOW_IDX3)

enum bPageEntry_e {
	bPageEntry_MASTER_PAGE=0,
	bPageEntry_NOMAP_PAGE=1,
	bPageEntry_KERNEL_PAGE=2,
	bPageEntry_USER_PAGE=3,
	bPageEntry_KERNEL_EXEC_PAGE=4,
	bPageEntry_USER_EXEC_PAGE=5,
	bPageEntry_SECURE_PAGE=6,
	bPageEntry_SECURE_EXEC_PAGE=7,
	bPageEntry_PAGETABLE_PAGE=8//not
};

inline int bPageEntry_to_page_id(enum bPageEntry_e page_enum){
	return (int)page_enum;
}
inline int bPageEntry_from_page_id(int page_id){
	return (enum bPageEntry_e)page_id;
}
inline size_t bPageEntry_entry(enum bPageEntry_e page_enum){
	switch(page_enum) {
		case bPageEntry_MASTER_PAGE:
			return BPE_MASTER_PAGE_ENTRY;
		break;
		case bPageEntry_NOMAP_PAGE:
			return BPE_NOMAP_PAGE_ENTRY;
		break;
		case bPageEntry_KERNEL_PAGE:
			return BPE_KERNEL_PAGE_ENTRY;
		break;
		case bPageEntry_USER_PAGE:
			return BPE_USER_PAGE_ENTRY;
		break;
		case bPageEntry_KERNEL_EXEC_PAGE:
			return BPE_KERNEL_EXEC_PAGE_ENTRY;
		break;
		case bPageEntry_USER_EXEC_PAGE:
			return BPE_USER_EXEC_PAGE_ENTRY;
		break;
		case bPageEntry_SECURE_EXEC_PAGE:
			return BPE_KERNEL_EXEC_PAGE_ENTRY;
		break;
		case bPageEntry_SECURE_PAGE:
			return BPE_KERNEL_PAGE_ENTRY;
		break;
		case bPageEntry_PAGETABLE_PAGE:
			return BAD_ADDR_ULL;//don't return the good entry voluntarily(avoid automatic page allocation)
		break;
	}
	return BPE_NOMAP_PAGE_ENTRY;
}