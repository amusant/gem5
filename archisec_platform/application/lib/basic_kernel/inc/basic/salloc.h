#include <stddef.h>
#include "section.h"
typedef enum {
  ELEM_USED=0x1,
  MASTER_GRANULE=0x2
} bSAlloc_elem_status_t;

typedef struct bSAlloc_elem_S bSAlloc_elem_t;
struct bSAlloc_elem_S{
    void* ptr;
    
    size_t size;
    bSAlloc_elem_t* next;
    bSAlloc_elem_t* master_granule;
    bSAlloc_elem_status_t status;
};
//the master granule will hold the pointer to the actual memory allocation
//while other elem will hold pointer containing the translated address.


typedef struct bSalloc_S{
    bMem_section_t mem;
    bSAlloc_elem_t* first;

    bSAlloc_elem_t* linear_table;

    size_t granular_s;//VALID if NOT NULL
    
}bSAlloc_t;

bSAlloc_t* bSAlloc_init(bMem_section_t* mem);

void* bSAlloc_alloc(bSAlloc_t* salloc, size_t s);
void* bSAlloc_free(bSAlloc_t* salloc, void* ptr);