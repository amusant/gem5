#include "kernel/exception.h"
#include "tools/alloc.h"
#include "tools/pagetable.h"
#include <string.h>
#include "kernel/phys_ptr.h"
#include "common_def.h"
#include "kernel/stream.h"
#include "kernel/cpu.h"
typedef enum bThread_state_e {
	STARTED = 0x1,
	SUSPENDED = 0x2,
	NONE = 0
} bThread_state_t;
typedef struct bThread_S {
	PHY_PTR(bPT_head_t) pt_head;
	PHY_PTR(bAlloc_table_t) alloc_head;
	PHY_PTR(bStream_t) _stdin;
	PHY_PTR(bStream_t) _stdout;
	PHY_PTR(void) heap_ptr;//stack limit ptr
	PHY_PTR(void) stack_ptr;//stack default
	bContext_storage_t ctx;
	bThread_state_t state;
	//PHY_PTR(bCPU_t) current_cpu;//BAD_ADDR if none
} bThread_t;


typedef struct bThread_table_S bThread_table_t;
struct bThread_table_S {
	PHY_PTR(bThread_table_t) next_th;
	bThread_t th;
};





//create a thread 
bThread_t* bThread_init(void* addr);


bThread_t* bThread_create(void* th_mem, size_t s, bPT_head_t* pt_head);
void bThread_setup(bThread_t* t, void* fun, pstate_t p);

void bThread_launch_in_exception(bThread_t* t);
void* bThread_build_alloc_table(bThread_t* t, size_t s);
void bThread_debug_info(bThread_t* t);

//thread contex interaction
void bThread_store(bThread_t* th, bContext_storage_t* context);
void bThread_restore_context(bThread_t* th);
void bThread_store_context(bThread_t* th);


bThread_table_t* bThread_table_init(void* addr);

bThread_table_t* bThread_table_extract(bThread_table_t* th);