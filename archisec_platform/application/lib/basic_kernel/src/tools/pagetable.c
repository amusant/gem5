#include "tools/pagetable.h"
#include <stdio.h>
#include <stdlib.h>
#include "aarch64/kernel_macro.h"
#include "aarch64/registers.h"
#include "aarch64/mmu.h"
#include "common_def.h"

#define RESOLVE_TABLE_PTR(base,ptr) ((ptr!=BAD_ADDR_ULL&&base!=BAD_ADDR)?(bPT_table_t*)((size_t)base + (size_t)ptr):(bPT_table_t*)BAD_ADDR)
#define RESOLVE_PTR(base,ptr) ((ptr!=BAD_ADDR_ULL&&base!=BAD_ADDR)?(void*)((size_t)base + (size_t)ptr):(void*)BAD_ADDR)
#define COMPUTE_TABLE_PTR(base,ptr) ((ptr!=BAD_ADDR&&base!=BAD_ADDR)?(bPT_table_unresolved_ptr_t)((size_t)ptr - (size_t)base):(bPT_table_unresolved_ptr_t)BAD_ADDR)
#define COMPUTE_PTR(base,ptr) ((ptr!=BAD_ADDR&&base!=BAD_ADDR)?(bPT_unresolved_ptr_t)((size_t)ptr - (size_t)base):(bPT_unresolved_ptr_t)BAD_ADDR)

#define bPT_for_entries(i,granule_info) for(int i=0;i< granule_info.entry_count; i++)

void bPT_init_pagetable(bPT_table_t * table,bPT_head_t* head);
long long allocate_subroutine(bPT_table_t *lvl_t, bPT_entry_t data,size_t size, int lvl, bPT_head_t *head);

size_t bPT_va_ttbr_prefix(bPT_head_t *head,char* addr){
   if(head->info.TTBR==2){
      int bcount= TCR_T0SZ_MASK&((head->info.TCR_conf&TCR_TTBR1(TCR_T0SZ_MASK))>>16ull);//TCR_T1SZ
      size_t mask=1ull<<63;
      for(int i=1;i<bcount;i++){
        mask|=mask>>1;
      }
      return (size_t)(mask|(size_t)addr);
    }else{
      return (size_t)(addr);
    }
}


char* bPT_new_page(bPT_head_t *head, bPT_entry_t data, size_t size) {
  //allocating entries for the first table
  if(head->info.last_address==head->table)bPT_init_pagetable(RESOLVE_TABLE_PTR(head,head->table),head);

  long long addr = allocate_subroutine(RESOLVE_TABLE_PTR(head,head->table), data, size, 0, head);
  if (addr == -1) {
    dbg_printf(
                  "error : erreur d'allocation de page dans la table\n");
    return(char*)-1;
  } else {
     return (char*)bPT_va_ttbr_prefix(head,(char*)addr);
  }

}

bPT_page_info_t bPT_init_page_info(){
  bPT_page_info_t page_info;
  page_info.lvl[0]=BAD_ADDR;page_info.lvl[1]=BAD_ADDR;page_info.lvl[2]=BAD_ADDR;page_info.lvl[3]=BAD_ADDR;
  page_info.page_start=BAD_ADDR_ULL;
  page_info.page_size=BAD_ADDR_ULL;
  page_info.virt_addr=BAD_ADDR_ULL;
  return page_info;
}

bPT_granules_info_t bPT_get_granules_info(int lvl,size_t TCR){
  bPT_granules_info_t out;
  //4KB page TG=00
  out.entry_count= 512;
  out.granules_size=4*1024;
  out.granules_mask=out.granules_size-1;
  out.intermediate_size=48;
  out.max_lvl=3;
  switch (lvl) {//4KB
  case 0:
    out.block_entry_size = 512LL * 1024LL * 1024LL * 1024LL;
    out.block_entry_short = 128LL * 1024LL * 1024LL;
    out.index_rshift=39;
    break;
  case 1:
    out.block_entry_size = 1024 * 1024 * 1024;
    out.block_entry_short = 256 * 1024;
    out.index_rshift=30;
    break;
  case 2:
    out.block_entry_size = 2 * 1024 * 1024;
    out.block_entry_short = 512;
    out.index_rshift=21;
    break;
  case 3:
  default:
    out.block_entry_size = 4 * 1024;
    out.block_entry_short = 1;
    out.index_rshift=12;
    break;
  }
   out.index_mask=(out.entry_count-1)<<out.index_rshift;
   out.max_size = out.entry_count * out.block_entry_size;
  return out;
}

//#define PT_DEBUG
#ifdef PT_DEBUG
#define pagetable_printf(...) buffer_uart_unsafe( UART1_BASE,__VA_ARGS__)
#else
#define pagetable_printf(...) ;
#endif // DEBUG

#define PA48_BIT_MASK 0x0000ffffffffffffULL


bPT_table_t* bPT_table_from_entry(bPT_entry_t entry,bPT_head_t *head){
    bPT_granules_info_t granules=bPT_get_granules_info(0,head->info.TCR_conf);//level independant information
    size_t mask=(PA48_BIT_MASK&~granules.granules_mask);
    char* original_space_entry=(char*)((entry.raw & mask)|((size_t)(head->table)&~PA48_BIT_MASK));
    
    return (bPT_table_t*)(original_space_entry-head->info.entry_base+(char*)head);
}

bPT_entry_t bPT_entry_from_table(bPT_entry_t entry,bPT_table_t* pagetable,bPT_head_t *head){
    bPT_granules_info_t granules=bPT_get_granules_info(0,head->info.TCR_conf);//level independant information
    size_t original_space_pagetable=((size_t)pagetable-(size_t)head)+(size_t)head->info.entry_base;
    entry.raw=( original_space_pagetable & (PA48_BIT_MASK&~granules.granules_mask))|(entry.raw&(~PA48_BIT_MASK|granules.granules_mask));
    entry.entry.entry_desc =PT_LOW_TABLE_DESC;
    return entry;
}



bPT_head_t* bPT_init(void* start_address) {
  

  bPT_head_t *head = (bPT_head_t *)start_address;
  uint64_t mask_addr = 
      (((unsigned long long)start_address+sizeof(bPT_head_t))+0xFFF) & 0xFFFFFFFFFFFFF000; // align 12 bit
  // defining lvl0 table
  bPT_table_t * table =(bPT_table_t *)(mask_addr);
  head->table =COMPUTE_TABLE_PTR(head,table); // next12 bit bondary
  table->entries[0] = ILLEGAL_TABLE_ENTRY;
  head->info.max_table_size = 10 * 1024 * 1024; // 10MB
  head->info.start_address = COMPUTE_TABLE_PTR(head,start_address);//use start address;
  head->info.last_address = COMPUTE_TABLE_PTR(head,(void*)(mask_addr));//creating the table (entries will be allocated later)
  head->info.TCR_conf = DEFAULT_TCR_CONF;
  head->info.EL = ELt0|ELt1|ELt2|ELt3;
  head->info.default_entry.raw=PT_LOW_AF | PT_LOW_SH_OUTER | PT_LOW_AP_RW_EL0 | PT_LOW_IDX3;
  head->info.TTBR = 1;
  head->info.CNP=1;
  head->info.table_list=COMPUTE_TABLE_PTR(head,BAD_ADDR);
  head->info.table_list_len=0;
  head->info.asid=0;
  head->info.entry_base=start_address;
  return head;
}

void bPT_init_table(bPT_table_t* table,bPT_head_t* head){
  
}

void bPT_mmu(bPT_head_t* head) {
   //dbg_printf("MMU: TCR_conf=%llx, TTBR=%i\n",head->info.TCR_conf,head->info.TTBR);

    if (head->info.TTBR) {//TTBR
        register int mmu_en=0;
        register size_t tcr=head->info.TCR_conf;
        //register size_t tcr_3=head->info.tcr_el3_conf.raw;
        register size_t ttbr=TTBR(head->info.asid, (size_t)RESOLVE_TABLE_PTR(head,head->table),head->info.CNP);
        if ((head->info.EL & ELt3)!=0 && GET_EL()>3) {
           if(IS_MMU_ENABLED_EL(3)){
             mmu_en=1;
             DISABLE_MMU_EL(3);
           }else mmu_en=0;
            SET_SREG(TCR_EL3, tcr);
            //TTBR0
            SET_SREG(TTBR0_EL3, ttbr);
            //only TTBR0
            if(mmu_en)ENABLE_MMU_EL(3);
        }
        if ((head->info.EL & ELt2)!=0) {
            
            if (head->info.TTBR & 0x1u) {//TTBR0
               if(IS_MMU_ENABLED_EL(2)){
                mmu_en=1;
                DISABLE_MMU_EL(2);
               }else mmu_en=0;

                SET_SREG(TCR_EL2,tcr);
                SET_SREG(TTBR0_EL2, ttbr);
               if(mmu_en)ENABLE_MMU_EL(2);
                
            }
            if (head->info.TTBR & 0x2u) {//TTBR1
                if(IS_MMU_ENABLED_EL(2)){
                  mmu_en=1;
                  DISABLE_MMU_EL(2);
                }else mmu_en=0;
                
                SET_SREG(TCR_EL2,tcr);
                SET_SREG(TTBR0_EL2,ttbr);//TTBR1 never enabled
                
                if(mmu_en)ENABLE_MMU_EL(2);
            }
        }
        if ((head->info.EL & ELt1)!=0) {
          
            if (head->info.TTBR & 0x1u) {//TTBR0
                if(IS_MMU_ENABLED_EL(1)){
                  mmu_en=1;
                  DISABLE_MMU_EL(1);
                }else mmu_en=0;

                SET_SREG(TCR_EL1, tcr);
                SET_SREG(TTBR0_EL1, ttbr);
                if(mmu_en)ENABLE_MMU_EL(2);
            }
            if (head->info.TTBR & 0x2u) {//TTBR1
                if(IS_MMU_ENABLED_EL(1)){
                  mmu_en=1;
                  DISABLE_MMU_EL(1);
                }else mmu_en=0;

                SET_SREG(TCR_EL1, tcr);
                SET_SREG(TTBR1_EL1,ttbr);
                if(mmu_en)ENABLE_MMU_EL(2);
                
            }
            
        }
        //no EL0 table
    }
    else {//VTTBR
        if ((head->info.EL & ELt2)!=0) {
            //VTTBR not supported
        }
        else {
            //error 
            return;
        }
    }
}



bPT_head_t* bPT_init_size(void* start_address, size_t size) {
    bPT_head_t* head = bPT_init( start_address);
    head->info.max_table_size = size; 
    return head;
}

void bPT_init_pagetable(bPT_table_t * table,bPT_head_t* head){
  bPT_granules_info_t granules=bPT_get_granules_info(0,head->info.TCR_conf);
  for(int i=0;i<granules.entry_count;i++){
    table->entries[i]=ILLEGAL_TABLE_ENTRY;
  }
  if(RESOLVE_PTR(head,head->info.last_address)==(void*)table){//if last_adress is the same as the table (unallocated table)
    head->info.last_address+=granules.entry_count*sizeof(bPT_entry_t);//force allocation 
    //in some case we want to have allocated table (TCR might change)
  }
}



bPT_table_t *bPT_create_sub_pagetable(bPT_head_t* head) {
  bPT_unresolved_ptr_t newlocation = head->info.last_address;
  // checking max size
  if ((newlocation - head->info.start_address) <
      head->info.max_table_size) {
	    bPT_table_t * new_pt=(bPT_table_t *)RESOLVE_PTR(head,newlocation);
	    bPT_init_pagetable(new_pt,head);
      head->info.table_list_len+=1;
      
      if(RESOLVE_TABLE_PTR(head,head->info.table_list)==BAD_ADDR){
        //head->info.table_list=new_pt;
        head->info.table_list=COMPUTE_PTR(head,new_pt);
      }
	    return new_pt;
  } else {
    return NULL;
  }
}

//create missing : create the tables that don't exist
bPT_page_info_t bPT_explore_table(bPT_table_t *lvl_t,int lvl,int rq_lvl,size_t rq_addr,int create_missing,bPT_head_t *head){
     bPT_page_info_t page_info;
     bPT_granules_info_t granules=bPT_get_granules_info(lvl,head->info.TCR_conf);
     if(lvl==0){//initing the page info structure
         page_info=bPT_init_page_info();
     }
      
     int index=(rq_addr&granules.index_mask)>>granules.index_rshift;
     bPT_entry_t* entry=&(lvl_t->entries[index]);
    
     if(rq_lvl>lvl){//we have to go to a higher lvl
        bPT_table_t* subtable;
        page_info.lvl[lvl]=entry;
        page_info.virt_addr=BAD_ADDR_ULL;
        if(entry->entry.entry_desc==PT_LOW_ILLEGAL_DESC){//entry is illegal  
           if(!create_missing){//if we can't create missing entry we can't do anything else
              return page_info;
            }
              //creating the subtable
              subtable=bPT_create_sub_pagetable(head);
              if(!subtable) return page_info;//if we canrt create the page table
        }else if(entry->entry.entry_desc==PT_LOW_BLCK_DESC){
            goto last_level;
        }else{
          subtable=bPT_table_from_entry(*entry,head);
        }
        page_info=bPT_explore_table(subtable,lvl+1,rq_lvl,rq_addr,create_missing,head);
        page_info.virt_addr|=(rq_addr&granules.index_mask);//rebuilding the virt_adrr 

        return page_info;
     }

     last_level:
       //last lvl
        page_info.last_level=lvl;
       
       size_t offset_mask=granules.index_mask;
       while((offset_mask&1)==0)offset_mask|=offset_mask>>1;

       size_t page_mask=granules.index_mask;
       while((page_mask&(1<<granules.intermediate_size))==0)page_mask|=page_mask<<1;
       
       //rebuilding the virt_adrr 
       page_info.virt_addr=(rq_addr&offset_mask);//offset and page index are taken into account

       page_info.lvl[lvl]=entry;

       page_info.page_start=(rq_addr&page_mask);
       page_info.page_size=granules.block_entry_size;
       
       return page_info;
         
}
size_t sub_bPT_map_section_with_entry(bPT_head_t* head,bPT_table_t* lvl_t,size_t vaddr,size_t size_to_map,bPT_entry_t*entry,int as_one_block,bPT_page_info_t* info,int lvl);


//correct MemSection has to be according to mapping and page
//@as_one_block : map only one section as one block
bPT_page_info_t bPT_map_section_with_entry(bPT_head_t* head,bMem_section_t* section,bPT_entry_t*entry,int as_one_block){
  bPT_page_info_t info=bPT_init_page_info();
  bPT_granules_info_t granules=bPT_get_granules_info(0,head->info.TCR_conf);
  if(head->info.last_address==head->table)
        bPT_init_pagetable(RESOLVE_TABLE_PTR(head,head->table),head);
  if(section->virt_addr.ptr==BAD_ADDR)
      section->virt_addr.raw=section->addr.raw;

  section->size+=granules.granules_mask&section->addr.raw;//extracting granules offset 
  //to keep the size of the table 
  section->addr.raw&=~granules.granules_mask;//forcing allignment (PA)
  section->virt_addr.raw&=~granules.granules_mask;//forcing allignment(VA)
  section->virt_addr.raw=bPT_va_ttbr_prefix(head,section->virt_addr.ptr);//adding the prefix(11...111 or 000...00)
  section->size=(section->size%granules.granules_size!=0)?
        (section->size-(section->size%granules.granules_size)+granules.granules_size):
        section->size;//forcing to have a size that is a multiple of the page size
  PT_RAW_ADDRESS_SET(entry->raw, section->addr.raw);
  //checking section->addr and section->virt_addr to respect the table Boundaries
  

  //go going recursively (maybe a while loop?) to the good page in the table (creating the missing tables at the same times)
  size_t mapped_size=0;
  bPT_table_t* lvl_t=RESOLVE_TABLE_PTR(head,head->table);
  //size_t effective_address=PA48_BIT_MASK&section->virt_addr.raw;
  //dbg_printf("effective_address=%llx\n",effective_address);
  //dbg_printf("entry=%llx\n",entry->raw);
  //dbg_printf("size_to_map=%llx\n",section->size);
  info.page_start=section->addr.raw;
  mapped_size=sub_bPT_map_section_with_entry(head,lvl_t,section->virt_addr.raw,section->size,entry,as_one_block,&info,0);
  //dbg_printf("mapped_size=%llx (target=%llx)\n",mapped_size,section->size);

  return info;
}

bPT_page_info_t bPT_map_section(bPT_head_t* head,bPT_MemSection_t* sec){
  bPT_page_info_t info=bPT_map_section_with_entry(head,&sec->mem,&sec->template,0);
  return info;
}
void bPT_fill_table_with_entry(bPT_head_t* head,bPT_table_t* table,int lvl,bPT_entry_t base_entry,BOOL incr_addr){
     bPT_granules_info_t granules=bPT_get_granules_info(lvl,head->info.TCR_conf);
     bPT_for_entries(i,granules){
       table->entries[i]=base_entry;
       if(incr_addr)base_entry.raw+=granules.block_entry_size;
     }
}

//return mapped_size
size_t sub_bPT_map_section_with_entry(bPT_head_t* head,bPT_table_t* lvl_t,size_t vaddr,size_t size_to_map,bPT_entry_t*entry,int as_one_block,bPT_page_info_t* info,int lvl){
    size_t effective_address=PA48_BIT_MASK&vaddr;
    bPT_granules_info_t granules=bPT_get_granules_info(lvl,head->info.TCR_conf);
    unsigned int index=((effective_address&granules.index_mask)>>granules.index_rshift);
    size_t mapped_size=0;
    //mapping pre_table
    //dbg_printf("table@%llx => lvl=%i (t=%llx):\n",lvl_t,lvl,size_to_map);
    if(effective_address%granules.block_entry_size!=0){//if effective_address is not aligned
      //dbg_printf("pre_table[%i]\n",index);
      bPT_table_t* newtable;
      //dbg_printf("pre_table->%i :",sub_index);
        if(lvl_t->entries[index].entry.entry_desc!= PT_LOW_TABLE_DESC){
          
            newtable=bPT_create_sub_pagetable(head);
            if(lvl_t->entries[index].entry.entry_desc==PT_LOW_BLCK_DESC)//reproducing in the sub table the replaced entry
              bPT_fill_table_with_entry(head,newtable,lvl+1,lvl_t->entries[index],TRUE);
            lvl_t->entries[index]=bPT_entry_from_table(*entry,newtable,head);
           }else{
            newtable=bPT_table_from_entry(lvl_t->entries[index],head);
           }
           //going into the sub table
            info->lvl[lvl]=&lvl_t->entries[index];
            size_t sub_size=size_to_map%granules.block_entry_size;
            mapped_size+=sub_bPT_map_section_with_entry(head,newtable,vaddr,sub_size,entry,as_one_block,info,lvl+1);
      index++;
    }
    //mapping block_s (not lvl0)
    if(lvl!=0){
      //dbg_printf("mapping_block : \n");
      for(;
        index<granules.entry_count &&
        mapped_size+granules.block_entry_size<=size_to_map;
        mapped_size+=granules.block_entry_size
      ){
        //dbg_printf("block[%u]=>s=%llx\n",index,mapped_size);
        lvl_t->entries[index]=*entry;
        lvl_t->entries[index].entry.entry_desc = (lvl<granules.max_lvl)?PT_LOW_BLCK_DESC:PT_LOW_BLCK3_DESC;
        if(info->lvl[lvl]==BAD_ADDR){
          info->lvl[lvl]=&lvl_t->entries[index];
          size_t addr_mask=granules.index_mask;
          while(((1ULL<<63)&addr_mask)==0)addr_mask|=addr_mask<<1;
        }
        entry->entry.address+=granules.block_entry_short;
        //dbg_printf("[%u]\n",index);
        index++;
        //dbg_printf("[%u]\n",index);
      }
    }
    //mapping post table
    if((size_to_map-mapped_size)!=0 && index<granules.entry_count){//if we have not mapped everything
      //dbg_printf("post_table[%i]\n",index);
      bPT_table_t* newtable;
      //dbg_printf("pre_table->%i :",sub_index);
        if(lvl_t->entries[index].entry.entry_desc!= PT_LOW_TABLE_DESC){
            newtable=bPT_create_sub_pagetable(head);
            if(lvl_t->entries[index].entry.entry_desc==PT_LOW_BLCK_DESC){//reproducing in the sub table the replaced entry
              bPT_fill_table_with_entry(head,newtable,lvl+1,lvl_t->entries[index],TRUE);
            }
            lvl_t->entries[index]=bPT_entry_from_table(*entry,newtable,head);
           }else{
            newtable=bPT_table_from_entry(lvl_t->entries[index],head);
           }
           //going into the sub table
            info->lvl[lvl]=&lvl_t->entries[index];
            //mapping from the offset to the
            size_t sub_size=(size_to_map-mapped_size)%granules.block_entry_size;
            mapped_size+=sub_bPT_map_section_with_entry(head,newtable,vaddr+mapped_size,sub_size,entry,as_one_block,info,lvl+1);
    }
    return mapped_size;
}



//DEBUG
void bPT_table_dbg_info(bPT_table_t * table,int lvl, size_t TCR_conf){
  bPT_granules_info_t granules=bPT_get_granules_info((lvl<4 &&lvl>0)?lvl:0,TCR_conf);
  dbg_printf("table[%i]@%llx:\n",granules.entry_count,table);
  for (int i = 0; i < granules.entry_count; i++)
  {
    
    size_t masked_entry=PA48_BIT_MASK&table->entries[i].raw&~granules.granules_mask;
   switch(table->entries[i].entry.entry_desc){
     case PT_LOW_TABLE_DESC:
        dbg_printf("  entry[%i]=%llx :",i,table->entries[i].raw);
        if((lvl<4 && lvl>0)){
          if(lvl<granules.max_lvl){
            dbg_printf("table:@%llx\n",masked_entry);
          }else{//PT_LOW_BLCK3_DESC
            dbg_printf("blk:PA@%llx",masked_entry);
            dbg_printf(" size=%llx\n",granules.block_entry_size);
          }
        }else{
          dbg_printf("table/blkPA @%llx\n",masked_entry);
        } 
      break;
     case PT_LOW_BLCK_DESC:
        dbg_printf("  entry[%i]=%llx :",i,table->entries[i].raw);
        dbg_printf("blk:PA@%llx",masked_entry);
        if((lvl<4 &&lvl>0)){
            dbg_printf(" size=%llx\n",granules.block_entry_size);
        }else{
          dbg_printf("\n");
        }
      break;
     default:
     case PT_LOW_ILLEGAL_DESC://omiting illegal entry
        //dbg_printf("illegal\n");
      break;
   }
       
    
  }
  
}
void bPT_sub_table_explore(bPT_head_t * head,bPT_table_t* table,int lvl,size_t virt_addr,int fuse_entry){
    bPT_granules_info_t granules=bPT_get_granules_info(lvl,head->info.TCR_conf);
    size_t va=virt_addr;
    size_t ps,pe,vs,ve;
      for(size_t i=0;i<granules.entry_count;i++){
          va=virt_addr+(i*granules.block_entry_size);
          if((table->entries[i].entry.entry_desc==PT_LOW_BLCK_DESC) ||
            (lvl>=3 && table->entries[i].entry.entry_desc==PT_LOW_BLCK3_DESC)){
              for(int j=0;j<lvl+1;j++)dbg_printf("\t");
              dbg_printf("-entry[lvl=%i,%i]@%llx:\n",lvl,i,&table->entries[i]);
              
              ps=PT_GET_PHYS_ADDRESS(table->entries[i]);
              pe=ps+granules.block_entry_size;
              vs=va;
              ve=vs+granules.block_entry_size;
              for(int j=0;j<lvl+1;j++)dbg_printf("\t");
              dbg_printf("\t-entry=%llx\n",table->entries[i]);
              for(int j=0;j<lvl+1;j++)dbg_printf("\t");
              dbg_printf("\t-[%llx:%llx]->v:[%llx:%llx]\n",ps,pe,vs,ve);
          }else{
              if(table->entries[i].entry.entry_desc==PT_LOW_TABLE_DESC && lvl<3){
              bPT_table_t* low_table=bPT_table_from_entry(table->entries[i],head);
              for(int j=0;j<lvl+1;j++)dbg_printf("\t");
              dbg_printf("-table[lvl=%i]@%llx:\n",lvl,low_table);
              bPT_sub_table_explore(head,low_table,lvl+1,va,fuse_entry);
            }else{
            //for(int j=0;j<lvl+1;j++)dbg_printf("\t");
            //dbg_printf("-entry[lvl=%i]@%llx=%llx\n",lvl,&table->entries[i],table->entries[i]);
            }
          }
    }
}


void bPT_head_dbg_info(bPT_head_t * head,int explore){
    dbg_printf("PT structure @%llx :\n",head);
    dbg_printf("  info:\n");
    dbg_printf("  head_table=%llx\n",head->table);
    dbg_printf("  [%llx,%llx]\n",head->info.start_address,head->info.last_address);
    dbg_printf("  max_size=%llx\n",head->info.max_table_size);
    dbg_printf("  TCR_conf=%llx, TTBR=%i\n",head->info.TCR_conf,head->info.TTBR);
    dbg_printf("  EL=%i\n",head->info.EL);
    if(explore){
      dbg_printf("exploring table:\n");
      bPT_sub_table_explore(head,RESOLVE_TABLE_PTR(head,head->table),0,0,0);
    }else{
      
      bPT_table_t* table = RESOLVE_TABLE_PTR(head,head->table);
      dbg_printf("head@%llx:\n",table);
      bPT_table_dbg_info(table,0, head->info.TCR_conf);
      dbg_printf("tables[%lli]@%llx:\n",head->info.table_list_len,head->info.table_list);
      bPT_table_t* table_list = RESOLVE_TABLE_PTR(head,head->info.table_list);
      for(size_t i=0;i<head->info.table_list_len;i++){
        bPT_table_dbg_info(&table_list[i],0, head->info.TCR_conf);
      }

    }
    
       
}

void bPT_dbg_page_info(bPT_page_info_t* page_info){
    dbg_printf("page:VA=%llx\n",page_info->virt_addr);
    dbg_printf("\t-PA=%llx,size=%llx\n",page_info->page_start,page_info->page_size);
    dbg_printf("\t-lvl=%i =>\n",page_info->last_level);
    for(int i=0;i<=page_info->last_level;i++){
      dbg_printf("\t\t-lvl[%i]=%llx\n",i,page_info->lvl[i]->raw);
    }
}

//***********************************************************
//MAPPABLE SECTION
//***********************************************************




//*************************************************************
long long allocate_subroutine(bPT_table_t *lvl_tab, bPT_entry_t data,
                              size_t size, int lvl, bPT_head_t *head) {

  bPT_granules_info_t granules=bPT_get_granules_info(lvl,head->info.TCR_conf);
  //char tmp_buffer[100];
  pagetable_printf(tmp_buffer, 100, "start alloc for lvl=%i,size=%llx,", lvl, size);
  pagetable_printf(tmp_buffer, 100, "with entry=%llx in table@%llx\n", data.raw, lvl_t);
  


  // block have to be allocated in this level tab
  int i;
  uint64_t start_addr;
  start_addr = 0;
  for (i = 0; i < granules.entry_count; i++) {
    if (lvl_tab->entries[i].entry.entry_desc == PT_LOW_ILLEGAL_DESC)
      break;
    start_addr += granules.block_entry_size;
  }
  if (i == granules.entry_count) { // this table is full
      pagetable_printf(tmp_buffer, 50,"error : table_full (index) \n");
	  return -1;
  }
  if (((long long)granules.max_size - (long long)start_addr) < (long long)size) { // if we don't have enought space
      pagetable_printf(tmp_buffer, 50,"error : table_full (size)\n");
	  return -1;
  }
  // we found an illegal entry
  size_t allocated_block_size = 0;
  size_t allocated_table_size = 0;
  size_t allocated_in_uncomplete_table_size = 0;
  bPT_table_t *newtable;
  uint64_t subtable_offset = 0;
  uint64_t pre_subtable_offset = 0;
  long long ret_val;

//completing_last_table:
  
  if (i > 0 && lvl < 3) {//if we found at least one entry
      //if the last entry in the table is a subtable
      if (lvl_tab->entries[i - 1].entry.entry_desc == PT_LOW_TABLE_DESC && (size % granules.block_entry_size)>0) {

          newtable = bPT_table_from_entry(lvl_tab->entries[i - 1],head);
          pagetable_printf(tmp_buffer, 100, "allocating in an already use table lvl=%i index=%i=>@%llx\n", lvl, i-1, &(lvl_t->entries[i - 1]));
          pagetable_printf(tmp_buffer, 100, "\t desc=%llx\n", (lvl_tab->entries[i-1]));
          ret_val = allocate_subroutine(newtable, data, size % granules.block_entry_size, lvl + 1, head);
          if (ret_val != -1) {
              pre_subtable_offset = ret_val;
              allocated_in_uncomplete_table_size += size % granules.block_entry_size;
          }//if we fail to bad
      }
  }



allocating_block:
  if (size >= granules.block_entry_size) { // if we need block to allocate the size
    // if we have enought space to place it
      size_t b;

      if (lvl == 0) { // special case we can't allocate block here

        for (b = granules.block_entry_size; b <= size; b += granules.block_entry_size) {
          if (i > granules.entry_count)
            break;
          bPT_table_t *newtable = bPT_create_sub_pagetable(head);
          if (newtable == 0) // can 't create table but we are at lvl 0 ='(
            return -1;
          lvl_tab->entries[i] = data;
          pagetable_printf(tmp_buffer, 100,"allocating tab at lvl=%i,with size=%llx @%llx\n",lvl,block_entry_size, newtable);
          lvl_tab->entries[i] = bPT_entry_from_table(lvl_tab->entries[i] ,newtable,head);
		      lvl_tab->entries[i].entry.entry_desc = PT_LOW_TABLE_DESC;
          ret_val = allocate_subroutine(newtable, data, granules.block_entry_size,
                                        lvl + 1, head);
          if (ret_val == -1) // big failure => can't recover from that
            return -1;
          data.entry.address += granules.block_entry_short;
          i++;
        }
      } else { // allocating block as usual
        for (b = granules.block_entry_size; b <= size; b += granules.block_entry_size) {
          if (i > granules.entry_count)
            break;
          lvl_tab->entries[i] = data;
          pagetable_printf(tmp_buffer, 100,"allocating block[%i]@%llx at lvl=%i ",i,&(lvl_tab->entries[i]),lvl);
          pagetable_printf(tmp_buffer, 100,",with size=%llx @PA=%llx000 \n",granules.block_entry_size, data.entry.address);
          lvl_tab->entries[i].entry.entry_desc =(lvl == 3) ? PT_LOW_BLCK3_DESC : PT_LOW_BLCK_DESC;
          data.entry.address += granules.block_entry_short;
		  pagetable_printf(tmp_buffer, 100,"\t index=%i entry@%llx=%llx , filtered=%llx\n",i,lvl_tab->entries[i],lvl_tab->entries[i].raw,lvl_t->entries[i].raw&(~0x0000fffffffff000LL));
          i++;
        }
      }
	  if (i > granules.entry_count || b < size) {
          pagetable_printf(tmp_buffer, 100,"error : strange behavior when allocating block in lvl=%i\n",lvl);
		  return -1; // big error
	  }
      allocated_block_size = b-granules.block_entry_size;
  }


//allocating_subtable: // we have less than
                     // block_entry_size to allocate
  if (lvl != 0 && (size - allocated_block_size) >= granules.block_entry_size) {
      pagetable_printf(tmp_buffer, 100,"error : incomplete allocation at lvl=%i ,size=%llx,alloc_size=%llx,index=%i",lvl,size,allocated_block_size,i);
      pagetable_printf(tmp_buffer, 100,"error : block_entr_size=%llx\n",block_entry_size);
	  return -1; // if it's not the case => error
  }
    
  if ((size - allocated_block_size - allocated_in_uncomplete_table_size) != 0) {//we still have things to allocate
      if (lvl < 3) { // we can only have table if lvl is not 3
          if (lvl_tab->entries[i - 1].entry.entry_desc == PT_LOW_TABLE_DESC) { // is the last entry a table
              // it is
              goto old_table;
          }
          else {
              goto new_table_creation;
          }
      }
      else{
          if (i >= granules.entry_count)goto finishing;
          lvl_tab->entries[i] = data;
          pagetable_printf(tmp_buffer, 100, "allocating block[%i] at lvl=%i,with size=%llx \n",i ,lvl, block_entry_size);
          lvl_tab->entries[i].entry.entry_desc = (lvl == 3) ? PT_LOW_BLCK3_DESC : PT_LOW_BLCK_DESC;
          data.entry.address += granules.block_entry_short;
          allocated_block_size += granules.block_entry_size;
          i++;// incrementing i counter so i corresponds to an illegal entry
      }
  }
  // if we can't have more block in subtable => finishing
  goto finishing;

old_table:;
  newtable =bPT_table_from_entry(lvl_tab->entries[i - 1],head);
  ret_val = allocate_subroutine(newtable, data, size - allocated_block_size,
                                lvl + 1, head);
  if (ret_val != -1) {
    allocated_table_size += size - allocated_block_size;
    subtable_offset = ret_val;
    goto finishing;
  } else
    goto new_table_creation;

new_table_creation:; // we are allocating a new table as a new entry

  newtable = bPT_create_sub_pagetable(head);
  if (newtable == 0)
    goto failure_of_table;
  lvl_tab->entries[i] = data;
  lvl_tab->entries[i]= bPT_entry_from_table(lvl_tab->entries[i],newtable,head);
  lvl_tab->entries[i].entry.entry_desc = PT_LOW_TABLE_DESC;
  pagetable_printf(tmp_buffer, 100,"allocating sub table at lvl=%i,with size=%llx",lvl,granules.block_entry_size);
  pagetable_printf(tmp_buffer, 100," for %llx entry@%llx\n",size - allocated_block_size, &(lvl_tab->entries[i]));
  pagetable_printf(tmp_buffer, 100, "\t desc=%llx\n",(lvl_tab->entries[i]));
  //buffer_printf(tmp_buffer, 100,"	with entry=%llx index=%i => @%llx\n",data.raw,i,newtable);
  ret_val = allocate_subroutine(newtable, data, size - allocated_block_size,
                                lvl + 1, head); // side effect here
  if (ret_val != -1) {
    allocated_table_size += size - allocated_block_size;
    subtable_offset = ret_val;
    i += 1; // incrementing i counter so i corresponds to an illegal entry
    goto finishing;
  } else
    goto failure_of_table;

failure_of_table:
  // if we land here any operation involving subtable failed => in last
  // ressource we try to allocate a biger block
  size = granules.block_entry_size;
  goto allocating_block;


  //we have try everithing we can to allocate the pages
finishing:

  // from here there should not be anymore size to allocate
  if (size <= allocated_table_size + allocated_block_size+allocated_in_uncomplete_table_size) { // everything is allocated
    // we make sure that the last entry is an illegal entry
      if (i < granules.entry_count) { // it's not the last entry for this table
          pagetable_printf(tmp_buffer, 100, "illegal entry placed for table@%llx=>[%i]@%llx \n", lvl_tab, i, lvl_tab->entries[i]);
          lvl_tab->entries[i] = ILLEGAL_TABLE_ENTRY;
      }
    int64_t output = start_addr + pre_subtable_offset + (pre_subtable_offset > 0 ? - granules.block_entry_size : 0LL) + (allocated_block_size > 0 ? 0LL : subtable_offset);
    //pagetable_printf(tmp_buffer, 100, "start_addr=%llx,\n pre_subtable_offset=%llx\n subtable_offset=%llx\n", start_addr, pre_subtable_offset, subtable_offset);
    pagetable_printf(tmp_buffer, 100, "ouput at lvl=%i =>%llx \n", lvl, output);
    return output;
  } else {
   //buffer_printf(tmp_buffer, 100,"error : incomplete allocation at lvl=%i alloc=>%lli\n",lvl,allocated_table_size + allocated_block_size);
    return -1;
  }

  
}