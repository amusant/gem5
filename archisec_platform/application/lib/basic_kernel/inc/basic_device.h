#include <stddef.h>
#include "basic_kernel.h"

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
bMem_section_t bDTB_get_ram(void* dft);
bMem_section_t bDTB_get_device_bound(void* dft);
bList_t* bDTB_extract_device(void* dft,const char* device_type, const char* compatible,const char * device_name);