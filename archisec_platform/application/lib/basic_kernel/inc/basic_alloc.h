#include "basic_kernel_def.h"
#include <stdint.h>
#include <stddef.h>

typedef struct bAlloc_elem_S bAlloc_elem_t;
struct bAlloc_elem_S {
	char* ptr;
	size_t size;
	bAlloc_elem_t* next;
	bAlloc_elem_t* prev;
};
typedef struct bAlloc_table_S {
	char* start_ptr;
	size_t total_size;
	bAlloc_elem_t* head;
	bAlloc_elem_t* tail;
}bAlloc_table_t;
//alloc
//basic allocation tool ()

bAlloc_table_t* bAlloc_init_table(void* start, size_t s);
void* bAlloc_alloc(bAlloc_table_t* head, size_t s);
void* bAlloc_free(bAlloc_table_t* head, void* addr);
void* bAlloc_realloc(bAlloc_table_t* head, void* addr, size_t s);
bAlloc_elem_t* bAlloc_info(void* addr);
void bAlloc_addr_op(bAlloc_table_t* head,char*(*addr_op)(char*));