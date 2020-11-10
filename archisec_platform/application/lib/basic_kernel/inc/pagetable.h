
#ifndef __ASSEMBLER__
	#include <stdint.h>
	#include <stdlib.h>
	#include <stddef.h>
	#include "aarch64_tools.h"
#endif
#include "aarch64_kernel_def.h"
#include "basic_section.h"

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
//security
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
//UXN => Unprivileged eXecute Never
#define PT_HIGH_PXN  (0x1<<21)
#define PT_HIGH_UXN  (0x1<<22)






#define TTBR(ASID, BADDR, CNP) (((ASID&0xFFFFULL)<<48) |BADDR&0xFFFFFFFFFFFEULL | (CNP ? 0x1LL : 0x0LL))
#define TTBR_sym(ASID, sym_addr, CNP)({register uint64_t tmp; asm volatile("ldr %0, ="str(sym_addr):"=r"(tmp));tmp|= TTBR(ASID,0,CNP); tmp;})
#define ADDRMASK_IN_TABLE_ENTRY 0x0000fffffffff000uLL
#define PT_RAW_ADRESS_SET(entry_raw,addr) {entry_raw=(((size_t)addr)&ADDRMASK_IN_TABLE_ENTRY)|(entry_raw&~ADDRMASK_IN_TABLE_ENTRY);}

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
#define DEFAULT_TCR_CONF_0 (TCR_IPS_48|TCR_TG0_4KB|TCR_SH0_OUT |TCR_ORGN0_WT_R |TCR_IRGN0_WT_R |(0x10 & TCR_T0SZ_MASK))
#define DEFAULT_TCR_CONF ((DEFAULT_TCR_CONF_0) | TCR_TTBR1(DEFAULT_TCR_CONF_0))

typedef struct bPT_table_S {
  bPT_entry_t entries[512];
} bPT_table_t;

struct bPT_info_S {
  void *start_address;//start adress is the first adress of the bPT_header_S
  void *last_address;//the first adress that is unoccupied by data 
  
  size_t max_table_size;//max size for the table structure
  size_t TCR_conf;
  unsigned int TTBR;//TTBR0=1 TTBR1=2 VTTBR=0 
  bPT_entry_t default_entry;//this has to contain an illegal descriptor
  bPT_table_t* table_list;//first table isn't in the list
  size_t table_list_len;//
  EL_t EL;
};
typedef struct bPT_info_S bPT_info_t;
typedef struct bPT_header_S {
    bPT_info_t info;
	bPT_table_t* table;//the table continue after this addr 
} bPT_head_t;

typedef struct bPT_page_info_S{
  int last_level;
  bPT_entry_t* lvl[4];//entry for each tab
  size_t virt_addr;
  size_t page_start;//physical address
  size_t page_size;
} bPT_page_info_t;

typedef struct bPT_granules_info_S{
  size_t block_entry_size;//size in Bytes
  size_t block_entry_short;//size in granular page (as a number of pages)
  size_t max_size;//max size of a level in bytes
  size_t entry_count;//number of entries for a table
  size_t index_mask;//
  size_t index_rshift;
  size_t granules_size;//size of a granular page (minimum size)
  size_t granules_mask;//mask to extract the offset in a granular page
  int intermediate_size;//size of intermediate address space in bit (48bit)
  int max_lvl;//last level for the current granularity setting
}bPT_granules_info_t;

typedef struct bPT_MemSection_S{
  bMem_section_t section;
  bPT_entry_t template_entry;
}bPT_MemSection_t;



void bPT_mmu(bPT_head_t* head);//only set TTBR 

bPT_head_t* bPT_init(void *start_address);
bPT_head_t* bPT_init_size(void* start_address, size_t size);
char* bPT_new_page(bPT_head_t*head, bPT_entry_t data, size_t size);
bPT_page_info_t bPT_get_page(bPT_head_t*head,void* addr);//head is BAD_ADDR use the CURR_TTBR
bPT_page_info_t bPT_map_page(bPT_head_t*head,bPT_entry_t data,int lvl,void* phys_addr);

bPT_page_info_t bPT_map_section(bPT_head_t* head,bPT_MemSection_t* sec);
bPT_page_info_t bPT_map_section_with_entry(bPT_head_t* head,bMem_section_t* section,bPT_entry_t*entry,int as_one_block);


//debug
void bPT_head_dbg_info(bPT_head_t * head,int explore);
void bPT_dbg_page_info(bPT_page_info_t* page_info);
#endif