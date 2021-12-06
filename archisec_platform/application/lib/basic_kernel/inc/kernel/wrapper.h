#pragma once
#include "kernel/kernel.h"
#include "tools/device.h"
#include "kernel/stream.h"

//LIST INIT
bList_t* bKernel_reserve_list(bKernel_t* ker);
bList_t* bKernel_alloc_list(bKernel_t* ker);
void bKernel_free_list(bList_t* list);

//ALLOC
void bKernel_init_alloc_table(bKernel_t* ker, size_t s);
bThread_t* bKernel_create_thread(bKernel_t* ker, bPT_head_t* head, size_t size);
bThread_t* bKernel_thread_by_id(bKernel_t* ker, int id);

//KERNEL PAGE TABLE WRAPE


bPT_head_t* bKernel_init_pagetable(bKernel_t* ker, size_t size);
char* bKernel_allocate_phys_page(bKernel_t* ker, bPT_entry_t data, size_t size);
//map section in the TTBR0 pagetable
char* bKernel_map_section(bKernel_t* ker, bPT_MemSection_t* section);
char* bKernel_map_phys_with_PageEntry(bKernel_t* ker,char* addr,size_t size,enum bPageEntry_e en);
//char* bKernel_map_section(bKernel_t* ker, bPT_entry_t data,bMem_section_t* section);


char* bKernel_dev_vaddr(bKernel_t* ker,char* addr);



void* bKernel_alloc(bKernel_t* ker, size_t s);
void* bKernel_free(bKernel_t * ker, void* addr);
void* bKernel_user_alloc(bKernel_t* ker, size_t s);
void* bKernel_user_free(bKernel_t * ker, void* addr);

//PALLOC
void  bKernel_init_paged_alloc(bKernel_t* ker, size_t s);
void* bKernel_low_palloc(bKernel_t* ker, size_t s,BOOL kernel);
void* bKernel_palloc(bKernel_t* ker, size_t s,BOOL kernel);
void* bKernel_pfree(bKernel_t* ker, void* ptr);
void* bKernel_low_pfree(bKernel_t* ker, void* ptr);

//DTB/DEVICE WRAPPER
char* bKernel_get_boot_args(bKernel_t* ker);
void bKernel_dtb_extract(bKernel_t* ker);
void bKernel_uart_write(bKernel_t * ker,int idx,const char* s,int len);
void bKernel_uart_putchar(bKernel_t * ker,int idx,char c);
bUART_t* bKernel_get_uart(bKernel_t * ker,int idx);
void bKernel_extract_args(bKernel_t * ker);
//STREAM
bStream_t* bKernel_uart_stream(bKernel_t* ker,int uart_nb);

//CPU
void bKernel_init_default_exception(bKernel_t* ker);
void bKernel_init_cpus(bKernel_t* ker,int count);
void bKernel_vbar(bKernel_t* ker);