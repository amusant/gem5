#include "arm_tools.h"
#include "pagetable.h"





typedef volatile struct basic_kernel_S {
	char* this_addr;
	size_t kernel_space;
	mutex_t kernel_m;
	char unsafe_operation;//don't lock mutex

	//executable structure
	char* text_rodata;
	size_t text_rodata_size;
	
	char* bss_data;
	size_t bss_data_size;
	
	//Device
	char* dev_base_addr;
	size_t dev_mem_size;

	int cpu_count;
	int cpu_initied;
	event_t kernel_initied;


	bPT_head_t* pt_head;
	bPT_head_t* pt_head_softspace;
	
	bThread_state_t* th_head;
	int thread_count;
	bThread_state_t** th_flatten_table;
	
	bAlloc_table_t* alloc_head;



	mutex_t terminal_m;
	char dbg_buffer[KERNEL_DBG_BUFFER_SIZE];

	
	bAlloc_table_t kernel_alloc_head;
	char KERNEL_RESERVED[KERNEL_RESERVED_SPACE];
	
	
	char KERNEL_STACK[KER_STACK_SIZE];

	
	char* unreserved_ram; //RAM that is unused by the kernel
} bKernel_t;


#define STACK_BOTTOM(ker) (&(ker->KERNEL_STACK[0])+KER_STACK_SIZE-1)

void kernel_printf(bKernel_t* ker, const char* format, ...);
void dbg_printf(const char* format, ...);
//alloc on stack
void* alloc_on_stack(void ** sp_ptr,size_t s);

bKernel_t* bKernel_init(void* addr);
void bKernel_wait_intied(bKernel_t* ker);
void bKernel_register_cpu(bKernel_t* ker);
void bKernel_init_cpu(bKernel_t* ker);
//KERNEL SPACE RESERVATION
char* bKernel_reserve(bKernel_t* ker, size_t s);
char* bKernel_unreserve(bKernel_t* ker, void* p);




//create a thread 
bThread_state_t* create_thread(void* th_mem, size_t s, bPT_head_t* pt_head);
void setup_thread(bThread_state_t* t, void* fun, pstate_t p);
void launch_thread_in_exception(bThread_state_t* t);
void* thread_build_alloc_table(bThread_state_t* t, size_t s);
void thread_debug_info(bThread_state_t* t);

//context function
void restore_context_in_exception(context_storage_t* ctx, int EL);
void store_exception_in_context(context_storage_t* ctx, size_t* reg_frame, int EL);
void store_context(bThread_state_t* th, context_storage_t* context);
void restore_thread_context(bThread_state_t* th);
void store_thread_context(bThread_state_t* th);





//terminal mutex
void bkernel_kernel_lock_terminal(void* ker);
void bkernel_kernel_unlock_terminal(void* ker);


