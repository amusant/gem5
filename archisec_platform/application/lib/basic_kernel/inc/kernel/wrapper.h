#pragma once
#include "kernel/kernel.h"
#include "basic/device.h"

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
//char* bKernel_map_section(bKernel_t* ker, bPT_entry_t data,bMem_section_t* section);


char* bKernel_dev_vaddr(bKernel_t* ker,char* addr);


void bKernel_init_alloc_table(bKernel_t* ker, size_t s);
void* bKernel_alloc(bKernel_t* ker, size_t s);
void* bKernel_free(bKernel_t * ker, void* addr);



//DTB/DEVICE WRAPPER
char* bKernel_get_boot_args(bKernel_t* ker);
void bKernel_dtb_extract(bKernel_t* ker);
void bKernel_uart_write(bKernel_t * ker,int idx,char* s,int len);
void bKernel_uart_putchar(bKernel_t * ker,int idx,char c);
bUART_t* bKernel_get_uart(bKernel_t * ker,int idx);
void bKernel_extract_args(bKernel_t * ker);