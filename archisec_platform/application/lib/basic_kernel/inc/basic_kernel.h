#include "basic_kernel_def.h"
#include "aarch64_tools.h"
#include "basic_thread.h"

//bKernel
//basic kernel
typedef struct bMem_section_S {
	char* addr;
	size_t size;
	char* virt_addr;
} bMem_section_t;
void bMem_section_copy(bMem_section_t* dest, const bMem_section_t* src);
bMem_section_t bMem_section_init(char* start,char* end);
void bMem_section_info(bMem_section_t* sec);

typedef struct bKernel_S {
	char* this_addr;
	size_t kernel_space;//sizeof the kernel accounting for some allocation
	mutex_t kernel_m;
	char unsafe_operation;//don't lock mutex

	//this is here taking into account the DTB position (0x80000000+0x100)
	//THE DTB is expected to fall somewhere inside the reserved space (not near the start)
	//THUS if the DTB is the first thing that have a kernel reseved memory allocation created
	//It will be possible to copy it to that allocated space withou loosing data (maybe the end of the copy process will override the start)
	char KERNEL_RESERVED[KERNEL_RESERVED_SPACE];



	//executable structure
	bMem_section_t text_rodata;
	bMem_section_t bss_data;
	bMem_section_t bss_data_bootmem;

	bMem_section_t kernel_ro;//text+rodata
	bMem_section_t kernel_rw;//bss+data
	bMem_section_t kernel_rw_bootmem;

	bMem_section_t exec_rw_section;
	bMem_section_t exec_ro_section;
	
	bMem_section_t bootmem;//boot mem
	bMem_section_t devmem;//Devices
	bMem_section_t ram;//RAM
	bMem_section_t dtb;

	int cpu_count;


	int cpu_initied;
	event_t kernel_initied;


	bPT_head_t* virt_pt_head;
	bPT_head_t* phys_pt_head;//TTBR1

	bPT_head_t* pt_head_softspace;

	bThread_table_t* th_head;
	uint32_t thread_count;
	bThread_t** th_array;//array
	uint32_t th_array_len;

	bAlloc_table_t* alloc_head;

	mutex_t terminal_m;
	char dbg_buffer[KERNEL_DBG_BUFFER_SIZE];

	char KERNEL_STACK[KER_STACK_SIZE];


	bAlloc_table_t* kernel_alloc_head;
	


	

	bMem_section_t unreserved_ram;
	bMem_section_t unused_ram;
} bKernel_t;

#define KERNEL() bKernel_from_TPIDR()
#define KERNEL_TPIDR() bKernel_from_TPIDR()
#define STACK_BOTTOM(ker) (&(ker->KERNEL_STACK[0])+KER_STACK_SIZE-1)
#define KERNEL_AT(addr) ((bKernel_t*)addr)


void bKernel_printf(bKernel_t* ker, const char* format, ...);

//alloc on stack
void bKernel_init_ram(bKernel_t* ker,char* addr,size_t s,char* virt);
bMem_section_t bKernel_ram_alloc(bKernel_t* ker,size_t s);//unfreeable ram alloc

void* alloc_on_stack(void** sp_ptr, size_t s);

bKernel_t* bKernel_init(void* addr);
void bKernel_wait_intied(bKernel_t* ker);
void bKernel_register_cpu(bKernel_t* ker);
void bKernel_init_cpu(bKernel_t* ker);


//KERNEL SPACE RESERVATION
char* bKernel_reserve(bKernel_t* ker, size_t s);
char* bKernel_unreserve(bKernel_t* ker, void* p);
char* bKernel_reserve_unsafe(bKernel_t* ker, size_t s);
char* bKernel_unreserve_unsafe(bKernel_t* ker, void* p);


//kernel mutex
void bKernel_mutex_lock(bKernel_t* ker);
void bKernel_mutex_unlock(bKernel_t* ker);

//TPIDR interaction
bKernel_t* bKernel_from_TPIDR();
void bKernel_set_TPIDR(bKernel_t* ker);

//terminal mutex
void bKernel_lock_terminal(void* ker);
void bKernel_unlock_terminal(void* ker);