
#ifndef __ASSEMBLER__
	#include <stdint.h>
	#include <stdlib.h>
	#include <stddef.h>
	#include "aarch64/tools.h"
#endif
#pragma once
#include "aarch64/kernel_def.h"
#include "tools/section.h"

#define str1(x) #x
#define str(x) str1(x)


//pagtable LOW_attribute
//pagetable descriptor
#define PT_LOW_TABLE_DESC 0x3
#define PT_LOW_BLCK_DESC 0x1
#define PT_LOW_BLCK3_DESC 0x3
#define PT_LOW_ILLEGAL_DESC 0x0
//***************
//attribute
//*************
//index => MAIR_ELn
#define PT_LOW_IDX0 (0x00)
#define PT_LOW_IDX1 (0x04) 
#define PT_LOW_IDX2 (0x08)
#define PT_LOW_IDX3 (0x0C)
#define PT_LOW_IDX4 (0x10)
#define PT_LOW_IDX5 (0x14) 
#define PT_LOW_IDX6 (0x18)
#define PT_LOW_IDX7 (0x1C)
//NON secure security (secure EL1 or EL3) 
#define PT_LOW_NS (1<<5)
//Acces permision(EL1-> no acces for EL0)
#define PT_LOW_AP_RW_EL1  (0x00) 
#define PT_LOW_AP_RW_EL0  (0x40)
#define PT_LOW_AP_R_EL1   (0x80)
#define PT_LOW_AP_R_EL0   (0xC0)
//Shareability
#define PT_LOW_SH_NONE   (0x000)
#define PT_LOW_SH_OUTER   (0x200)
#define PT_LOW_SH_INNER  (0x300)
//ACCES FLAG
#define PT_LOW_AF  (0x400)

//pagetable HIGH 
//PXN=>  Privileged eXecute NeveR
#define PT_HIGH_PXN  (0x1<<21)
//UXN => Unprivileged eXecute Never
#define PT_HIGH_UXN  (0x1<<22)






#define TTBR(ASID, BADDR, CNP) ((((ASID&0xFFFFULL)<<48) |(BADDR&0xFFFFFFFFFFFEULL)) | (CNP ? 0x1LL : 0x0LL))
#define TTBR_sym(ASID, sym_addr, CNP)({register uint64_t tmp; asm volatile("ldr %0, ="str(sym_addr):"=r"(tmp));tmp|= TTBR(ASID,0,CNP); tmp;})
#define ADDRMASK_IN_TABLE_ENTRY 0x0000fffffffff000uLL
#define PT_RAW_ADDRESS_SET(entry_raw,addr) {entry_raw=(((size_t)addr)&ADDRMASK_IN_TABLE_ENTRY)|(entry_raw&~ADDRMASK_IN_TABLE_ENTRY);}
#define PT_GET_PHYS_ADDRESS(entry) (entry.raw&ADDRMASK_IN_TABLE_ENTRY)

//POINTER FROM REFERENCE
/*
#define PT_REF_PTR(type) union bPT_ref_ ## type ## _ptr_t {type* const v; size_t raw;}
#define PT_REF_PTR_T(type) union bPT_ref_ ## type ## _ptr_t 
#define PT_RESOLVE_PTR(ref,obj_ptr)\
 (obj_ptr.raw!=BAD_ADDR_ULL)?\
 ((typeof(obj_ptr.v))(((size_t)ref+obj_ptr.raw))):\
((typeof(obj_ptr.v))BAD_ADDR)
#define PT_COMPUTE_PTR(dest,ref,ptr) dest.raw=(size_t)ptr-(size_t)ref
#define PT_RESOLVE_(ref,arrow_obj) (PT_RESOLVE_REF(ref,ref->arrow_obj))
#define PT_RESOLVE_d(ref,dot_obj) (PT_RESOLVE_REF(ref,ref.dot_obj))
*/
/*
typedef const void* bPT_table_unresolved_ptr_t;
typedef const void* bPT_unresolved_ptr_t;
*/
typedef size_t bPT_table_unresolved_ptr_t;
typedef size_t  bPT_unresolved_ptr_t;

//elem are allocation element that are use to represent


#ifndef __ASSEMBLER__
struct bPT_entry_s {
        unsigned char entry_desc:2;
		unsigned short low_attr:10;
        unsigned long long address : 44;
		unsigned char high_attr:8;
};

union bPT_entry_u {
  unsigned long long raw;
  struct bPT_entry_s entry;
};
typedef union bPT_entry_u bPT_entry_t;


#define ILLEGAL_TABLE_ENTRY (bPT_entry_t){.entry={.entry_desc=0}}//don't use as default entry value
#define DEFAULT_TABLE_ENTRY (bPT_entry_t){.raw=0LL}//use as default entry value (also an illegal entry)

#define MAX_TABLE_SIZE_PER_LEVEL sizeof(long long)*512//9bit (4kB block)
#define DEFAULT_TCR_CONF_0 (TCR_IPS_48|TCR_TG0_4KB|TCR_SH0_OUT |TCR_ORGN0_WB_RW|TCR_IRGN0_WB_RW |(0x10ull & TCR_T0SZ_MASK))
#define DEFAULT_TCR_CONF ((DEFAULT_TCR_CONF_0) | TCR_TTBR1(DEFAULT_TCR_CONF_0))

typedef struct bPT_table_S {
  bPT_entry_t entries[512];
} bPT_table_t;

struct bPT_info_S {
  bPT_unresolved_ptr_t start_address;//start adress is the first adress of the bPT_header_S
  bPT_unresolved_ptr_t last_address;//the first adress that is unoccupied by data 
  unsigned short asid;
  char CNP;//????????
  size_t max_table_size;//max size for the table structure
  size_t TCR_conf;
  TCR_EL3_t tcr_el3_conf;
  unsigned int TTBR;//TTBR0=1 TTBR1=2 VTTBR=0 
  bPT_entry_t default_entry;//this has to contain an illegal descriptor
  bPT_table_unresolved_ptr_t table_list;//first table isn't in the list
  size_t table_list_len;//
  char* entry_base;//this is is use to translate entry correctly to the resolved space 
  //(allow accessing the table from different virtual address space)
  EL_t EL;
};
typedef struct bPT_info_S bPT_info_t;
typedef struct bPT_header_S {
    bPT_info_t info;
	  bPT_table_unresolved_ptr_t table;//the table continue after this addr 
} bPT_head_t;

typedef struct bPT_page_info_S{
  int last_level;
  bPT_entry_t* lvl[4];//entry for each tab
  size_t virt_addr;
  size_t page_start;//physical address
  size_t page_size;
} bPT_page_info_t;

typedef struct bPT_granules_info_S{
  //block is the size that a entry represent at lvl i (i can be an actual block 
  //(a non subdivisible big page) or another table)
  size_t block_entry_size;//size in Bytes
  size_t block_entry_short;//size in granular page (as a number of pages)
  size_t max_size;//max size of a level in bytes
  size_t entry_count;//number of entries for a table
  size_t index_mask;//
  size_t index_rshift;
  size_t granules_size;//size of a granular page (minimum size)
  size_t granules_mask;//mask to extract the offset in a granular page
  int intermediate_size;//size of intermediate address space in bit (48bit)
  int max_lvl;//last level for the current granularity setting (lvl3)
}bPT_granules_info_t;

typedef struct bPT_MemSection_S{
  bMem_section_t mem;
  bPT_entry_t template;
}bPT_MemSection_t;



void bPT_mmu(bPT_head_t* head);//only set TTBR 

bPT_head_t* bPT_init(void *start_address);
bPT_head_t* bPT_init_size(void* start_address, size_t size);
char* bPT_new_page(bPT_head_t*head, bPT_entry_t data, size_t size);
bPT_page_info_t bPT_get_page(bPT_head_t*head,void* addr);//head is BAD_ADDR use the CURR_TTBR
bPT_page_info_t bPT_map_page(bPT_head_t*head,bPT_entry_t data,int lvl,void* phys_addr);


//map a bPT_mem_section (containing an entry and a virtual address) or a BMem_section and an entry
//if virtual address is not specified we supposed virtual address=physical address
bPT_page_info_t bPT_map_section(bPT_head_t* head,bPT_MemSection_t* sec);
bPT_page_info_t bPT_map_section_with_entry(bPT_head_t* head,bMem_section_t* section,bPT_entry_t*entry,int as_one_block);


//debug
void bPT_head_dbg_info(bPT_head_t * head,int explore);
void bPT_dbg_page_info(bPT_page_info_t* page_info);
#endif