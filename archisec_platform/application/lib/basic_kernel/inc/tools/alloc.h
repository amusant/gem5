#include "common_def.h"
#include <stdint.h>
#include <stddef.h>


typedef void* bAlloc_unresolved_elem_ptr_t; 

typedef struct bAlloc_elem_S bAlloc_elem_t;
struct bAlloc_elem_S {
	size_t PROTECTION1;
	size_t size;
	bAlloc_unresolved_elem_ptr_t next;//have to be translated (base=head)
	bAlloc_unresolved_elem_ptr_t prev;//have to be translated (base=head)
	size_t PROTECTION2;
};
typedef struct bAlloc_table_S {
	size_t total_size;
	bAlloc_unresolved_elem_ptr_t head;//have to be translated (base=table_t)
	bAlloc_unresolved_elem_ptr_t tail;//have to be translated (base=table_t)
}bAlloc_table_t;
//alloc
//basic allocation tool ()

//BAD ALLOC is BAD_ADDR
bAlloc_table_t* bAlloc_init_table(void* start, size_t s);
void* bAlloc_alloc(bAlloc_table_t* head, size_t s);
void* bAlloc_free(bAlloc_table_t* head, void* addr);
void* bAlloc_realloc(bAlloc_table_t* head, void* addr, size_t s);
bAlloc_elem_t* bAlloc_info(void* addr);
void bAlloc_addr_op(bAlloc_table_t* head,char*(*addr_op)(char*));