#pragma once
#include <stddef.h>
#include "common_def.h"
typedef struct bList_elem_S bList_elem_t;
struct bList_elem_S{
    void* data;//pointer to the data allocated with the list allocator
    size_t size;//size of the data
    bList_elem_t * next;
    bList_elem_t * prev;
};


//size_t:size
//void* params
typedef void* (*bList_allocator_t)(void* params,size_t size);

//void* address
//void* params
typedef void* (*bList_deallocator_t)(void* params,void* ptr);

typedef struct bList_S{
    bList_elem_t* head;
    bList_elem_t* tail;
    size_t length;
    bList_allocator_t allocator;
    void* allocator_params;
    bList_deallocator_t deallocator;
    void* deallocator_params;
} bList_t;

//all pointer have to point to valid data as long as the structure is used.
//it is however possible to ask when destroying the structure to have the destructor also deallocating the params (using the provided deallocator).
bList_t* bList_init(bList_allocator_t allocator,void* allocator_params,bList_deallocator_t deallocator,void* deallocator_params);
void bList_clean(bList_t* list,int free_params);
bList_t* bList_addr_op(bList_t* list,void* (*addr_op)(void* addr,void* params),void* params);

inline size_t bList_len(bList_t* list){return list->length;}

void* bList_allocate(bList_t* list,size_t size);
void bList_deallocate(bList_t* list,void* ptr);

bList_elem_t* bList_index_e(bList_t* list,int index);
void* bList_index(bList_t* list,int index);

bList_elem_t* bList_search_elem(bList_t* list,void* data_ptr);
bList_elem_t* bList_extract(bList_t* list,bList_elem_t* elem);

void bList_insert_after_e(bList_t* list,bList_elem_t* ref,bList_elem_t* elem);
void bList_insert_before_e(bList_t* list,bList_elem_t* ref,bList_elem_t* elem);

void bList_remove_e(bList_t* list,bList_elem_t* elem);
void bList_remove(bList_t* list,void* data_ptr);
void bList_remove_i(bList_t* list,int index);

void* bList_push(bList_t* list,size_t s);
#define bList_push_o(list,OBJ) {__typeof__(&OBJ) tmp=bList_push(list,sizeof(OBJ)); *tmp=OBJ;}
void* bList_pop(bList_t* list, size_t* size_p);
#define bList_pop_o(list,OBJ) {OBJ=*(__typeof__(OBJ)*)bList_pop(list,NULL);}

#define bList_foreach(elem,list) for(bList_elem_t* elem=list->head;elem!=BAD_ADDR;elem=elem->next)


//return an array of pointer to the element of the list
bList_elem_t** bList_flatten_e(bList_t* list, size_t* len_p);
void** bList_flatten(bList_t* list, size_t* len_p);

//conert list into an array
//each element data have to be the same size
//(the first element size will determine what will be kept for the other)
//the list can be safely clean after that (the array contain copy of each data)
void* bList_to_array(bList_t* list, size_t* len_p);