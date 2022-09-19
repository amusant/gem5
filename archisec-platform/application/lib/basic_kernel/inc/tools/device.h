#pragma once
#include <stddef.h>
#include "aarch64/atomic.h"
#include "tools/section.h"
#include "tools/list.h"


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
const char* bDTB_get_boot_args(void* dft);
//get the section where the device tree blob is located
bMem_section_t bDTB_get_section(void* dft);
bMem_section_t bDTB_get_ram(void* dft);
bMem_section_t bDTB_get_device_bound(void* dft);

void bDTB_extract_device(bList_t*list,void* dft,const char* device_type, const char* compatible,const char * device_name);

