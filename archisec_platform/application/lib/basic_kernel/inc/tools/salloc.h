#include <stddef.h>
#include "section.h"
typedef enum {
  ELEM_FREE =0,
  ELEM_USED=0x1,
  MASTER_GRANULE=0x2
} bSAlloc_elem_status_t;

typedef struct bSAlloc_elem_S bSAlloc_elem_t;
struct bSAlloc_elem_S{
    void* ptr;
    
    size_t size;
    bSAlloc_elem_t* next;//next==BAD_ADDR=>last_block
    bSAlloc_elem_status_t status;

    //granules handling
    bSAlloc_elem_t* master_granule;
    int subgranule_count; //count of elem that reference the master
};
//the master granule will hold the pointer to the actual memory allocation
//actual memory allocation are always relative to the mem section of sAlloc
//while other elem will hold pointer containing the translated address.


typedef struct bSAlloc_S{
    bMem_section_t mem;
    bAddr_t block_tab_end;//first byte after the block tab

    bSAlloc_elem_t* first;//head of the block list

    bSAlloc_elem_t* elem_array;
    size_t array_size;

    size_t granular_s;//VALID if NOT NULL () //DONT CHANGE IT AFTER INITIALIZATION
    
}bSAlloc_t;

//----------------------------(section start)
//bSalloc_S:
// **atribute**
//place pointed bSalloc_blockstart()-> start of the blocks 
// --block--
// --block--
//..............................
//-- last block--
//-- free space--
// bSalloc_elem_list_end()-> : bSAlloc_elem_S
// --non allocated elem--
// -- bSAlloc_elem_S -- (maybe allocated see status)
// -- bSAlloc_elem_S --
// -- bSAlloc_elem_S --
// ............................
// bSalloc_elem_list_start()-> -- first bSAlloc_elem_S --

bSAlloc_t* bSAlloc_init(bMem_section_t* mem,size_t granular_s);//init a memory space as a Safe alloc
void* bSAlloc_alloc(bSAlloc_t* salloc, size_t s);
void* bSAlloc_free(bSAlloc_t* salloc, void* ptr);

//
bAddr_t bSalloc_base_address(bSAlloc_t* salloc);//return the base address for the bSAlloc_t 
// the top address (this the address where the struct is located)

//blocks tab
char* bSAlloc_blockstart(bSAlloc_t* salloc);//start of the block tabs (first address that)
size_t bSAlloc_available_size(bSAlloc_t* salloc);//size available for the blocks tab when accounting for the elem_array
//elem->next have to be set in order to register or unregister the block
void bSAlloc_register_blockspace(bSAlloc_t* salloc,bSAlloc_elem_t* elem);//register a block to update salloc struct
void bSAlloc_unregister_blockspace(bSAlloc_t* salloc,bSAlloc_elem_t* elem);

//init elem()
bSAlloc_elem_t* bSAlloc_init_elem(bSAlloc_elem_t* elem);
//elem property
int bSAlloc_isUsed(bSAlloc_elem_t* elem);

//elem_array
bSAlloc_elem_t* bSAlloc_elem_array_end(bSAlloc_t* salloc);//point on the first free elem
bSAlloc_elem_t* bSAlloc_elem_array_start(bSAlloc_t* salloc);//point on the first elem of the list
bSAlloc_elem_t* bSAlloc_elem_array(bSAlloc_t* salloc,size_t i);//acces the i-th element of the array
size_t bSAlloc_get_elem_index(bSAlloc_t* salloc,bSAlloc_elem_t* elem);//return the index of the element in the array

bSAlloc_elem_t* bSAlloc_add_new_elem(bSAlloc_t* salloc);//add a new element to the array
void bSAlloc_free_elem(bSAlloc_t* salloc,bSAlloc_elem_t* elem);//free an elem (maybe delete it if it reduce array size)
bSAlloc_elem_t* bSAlloc_find_free_elem(bSAlloc_t* salloc);//find a free element in the array, creating a new one if necessary
bSAlloc_elem_t* bSAlloc_find_elem(bSAlloc_t* salloc,char* ptr);//find an elem that matches ptr

//--allocating new block (no granular_s)
// * search using the elem list for the first place which can fit the new block
// * search for an free elem in the array to store the new block information
// * returning block pointer


//search for the first place which can fit the new block return the element just before the place to fit the block
bSAlloc_elem_t* bSAlloc_first_fit_ng(bSAlloc_t* salloc,size_t s);//without accounting for granule

//allocate new block of size s without account for granular_s
char* bSAlloc_allocate_ng(bSAlloc_t* salloc,size_t s);
void* bSAlloc_deallocate_ng(bSAlloc_t* salloc,void* ptr);//return GOOD_ADDR if no problems
//--allocating new block granular_s
//--


char* bSAlloc_allocate_g(bSAlloc_t* salloc,size_t s);
void* bSAlloc_deallocate_g(bSAlloc_t* salloc,void* ptr);//return GOOD_ADDR if no problems