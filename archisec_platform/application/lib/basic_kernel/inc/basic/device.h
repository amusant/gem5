#pragma once
#include <stddef.h>
#include "aarch64/atomic.h"
#include "basic/section.h"
#include "basic/list.h"

typedef struct bDevice_S{
    void* paddr;
    void* vaddr;
    size_t range;
    int dft_node_offset;
} bDevice_t;
//DEVICE functions
//outptu a list of devices
//bList_t* bDTB_extract_device(void* dft,const char* device_type);




//DTB function
int bDTB_count_CPU(void* dft);
void bDTB_dbg_info(void* dft);
char* bDTB_get_boot_args(void* dft);
//get the section where the device tree blob is located
bMem_section_t bDTB_get_section(void* dft);
bMem_section_t bDTB_get_ram(void* dft);
bMem_section_t bDTB_get_device_bound(void* dft);

void bDTB_extract_device(bList_t*list,void* dft,const char* device_type, const char* compatible,const char * device_name);

//UART
typedef struct bUART_S{
    void* paddr;
    void* vaddr;
    size_t range;
    mutex_t m;//mutex for private access
} bUART_t;

char* bUART_addr(bUART_t * uart);
void bUART_putchar(bUART_t* uart,char c);
void bUART_write(bUART_t* uart,char* s,int len);
bUART_t bUART_init(bDevice_t* dev,void* dtb);
void bUART_lock(bUART_t * uart);
void bUART_unlock(bUART_t * uart);