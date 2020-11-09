
#include "basic_device.h"

void bKernel_init_alloc_table(bKernel_t* ker, size_t s);
bThread_t* bKernel_create_thread(bKernel_t* ker, bPT_head_t* head, size_t size);
bThread_t* bKernel_thread_by_id(bKernel_t* ker, int id);

//KERNEL PAGE TABLE WRAPE



bPT_head_t* bKernel_init_pagetable(bKernel_t* ker, size_t size);
char* bKernel_allocate_phys_page(bKernel_t* ker, bPT_entry_t data, size_t size);
//map section in the TTBR1 pagetable
char* bKernel_map_section(bKernel_t* ker, bPT_entry_t data,bMem_section_t* section);

void bKernel_init_alloc_table(bKernel_t* ker, size_t s);
void* bKernel_alloc(bKernel_t* ker, size_t s);
void* bKernel_free(bKernel_t * ker, void* addr);


//DTB/DEVICE WRAPPER
void bKernel_dtb_extract(bKernel_t* ker);