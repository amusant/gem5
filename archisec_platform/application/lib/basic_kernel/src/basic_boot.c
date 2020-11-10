#include "kernel_wrapper.h"
#include <libfdt.h>



#ifdef __INTELLISENSE__ 
#define NO_SP_ATTRIBUTE 
#define NO_RETURN_ATTRIBUTE
#define GICV3
#else
#define NO_SP_ATTRIBUTE __attribute__((optimize("omit-frame-pointer"))) 
#define NO_RETURN_ATTRIBUTE __attribute__((noreturn))
#endif // INTELLISENSE

#if NO_PREFETCH_BEFORE_BOOT
#define kernel_printf_before_boot(...) ;
#else
#define kernel_printf_before_boot bKernel_printf
#endif
#ifndef GIC_DIST_BASE
#define GIC_DIST_BASE 0x2c000000
#endif // !1

#ifndef GIC_CPU_BASE
#define GIC_REDIST_BASE 0x2c010000
#endif // !1


NO_RETURN_ATTRIBUTE void all_exception_EL3() {
	dbg_printf("error\n");

	exit(0);
	__builtin_unreachable();
}
extern int main();
void init_CPU0(void* DTB_addr, void* cpu_count, void* ram_base, size_t ram_size, void* dev_base);
void init_CPUn(void* ram_base);
void _start_ns();
void call_first_function();
__asm(".align 4\n exception_table_el3:");
EXECPTION_TABLE0(all_exception_EL3, all_exception_EL3, all_exception_EL3, all_exception_EL3);
EXECPTION_TABLE0(all_exception_EL3, all_exception_EL3, all_exception_EL3, all_exception_EL3);
EXECPTION_TABLE0(all_exception_EL3, all_exception_EL3, all_exception_EL3, all_exception_EL3);
EXECPTION_TABLE0(all_exception_EL3, all_exception_EL3, all_exception_EL3, all_exception_EL3);

//tricking gem5 to believe that is a valid kernel
void panic(){
	exit(25);
}
void oops_exit(){
	exit(24);
}
void __udelay(){
	exit(23);
}
void __const_udelay(){
	exit(22);
}
char *unflatten_device_tree;



NO_SP_ATTRIBUTE  void _all_cpu_entry(void* DTB_addr, void* cpu_count, void* ram_base, size_t ram_size, void* dev_base) {
	if (GET_CPUID()==0) {
		SET_SREG_symbol(VBAR_EL3,DEFAULT_EXCEPTION_TABLE_BADDR);
		SET_SREG_symbol(VBAR_EL2, DEFAULT_EXCEPTION_TABLE_BADDR);
		SET_SREG_symbol(VBAR_EL1, DEFAULT_EXCEPTION_TABLE_BADDR);
		SET_SP(STACK_BOTTOM(KERNEL_AT(ram_base)));
		init_CPU0(DTB_addr,cpu_count, ram_base,ram_size, dev_base);
		
	}
	else {
		__asm("WFE\nWFE");
		SET_SP(STACK_BOTTOM(KERNEL_AT(ram_base)) - (0x100 * GET_CPUID()));
		init_CPUn(ram_base);
	}


}
void config_mair() {
	register long long v = 0x0LL |
		MAIR_TE(0, MAIR_DEV_nGnRnE) | //devices
		MAIR_TE(1, MAIR_MEM_IN_NC | MAIR_MEM_OUT_NC) | //kernel
		MAIR_TE(2, MAIR_MEM_IN_WB_RW | MAIR_MEM_OUT_WB_RW) | //bootmem
		MAIR_TE(3, MAIR_MEM_IN_WB_RW | MAIR_MEM_OUT_WB_RW) |//ram
		MAIR_TE(4, MAIR_MEM_IN_WT_R | MAIR_MEM_OUT_WT_R) |
		MAIR_TE(5, MAIR_MEM_IN_WT_R | MAIR_MEM_OUT_WT_R) |
		MAIR_TE(6, MAIR_MEM_IN_WB_TRANS_RW | MAIR_MEM_OUT_WB_TRANS_RW);
	SET_SREG(MAIR_EL2, v);
	SET_SREG(MAIR_EL1, v);
}

void config_system_REG(){
	SET_SREG(scr_el3, (SCR_HCE | SCR_AARCH64|SCR_NSECURE));
	SET_SREG(scr_el3, (SCR_HCE | SCR_AARCH64|SCR_NSECURE));
	SET_SREG(cptr_el3, 0LL);// Disable copro. traps to EL3
	SET_SREG(CPTR_EL2,(0x3ull<<20)|(0x3ull<<16));//enabling SVE
	SET_SREG(CPACR_EL1,(0x3ull<<20)|(0x3ull<<16));//enabling SVE
	OR_SREG(S3_1_C15_C2_1, (0x1 << 6)); // The SMP bit.

	SET_SREG(HCR_EL2, HCR_E2H  | HCR_AArch64);
	SET_SREG(MDCR_EL2, 0x1f|(1<<7));
	SET_SREG(MDCR_EL3,(0x1f));
	SET_SREG(SCTLR_EL2, 0LL);
	SET_SREG(SCTLR_EL1, 0LL);
	OR_SREG(SCTLR_EL2, SCTLR_SPAN|SCTLR_UCI);
	OR_SREG(SCTLR_EL1, SCTLR_SPAN|SCTLR_UCI);
	OR_SREG(SCTLR_EL2, SCTLR_ICACHE |SCTLR_CACHE| SCTLR_MMU);
	OR_SREG(SCTLR_EL1, SCTLR_ICACHE | SCTLR_MMU);
	SET_SREG(VMPIDR_EL2,GET_SREG(MPIDR_EL1));//keeping the default value

	OR_SREG(PMCCFILTR_EL0, 1 << 27 | 1 << 26 | 1 << 30 | 1 << 31 | 1 << 29 | 1 << 28);
}


extern char _ebss, _sdata, _erodata, _stext,_sro_sections,_ero_sections,_srw_sections,_erw_sections ;

void GIC_init() {
#ifdef GICV3

	if (GET_CPUID() == 0) {
		int* gic_dist = (int*)GIC_DIST_BASE; // GICD_CTLR
		gic_dist[0] = 7; // EnableGrp0 | EnableGrp1NS | EnableGrp1S
	}
	// GICD_IGROUPR
	// GICv4=>(1 << 18)
	int* gic_dist_redist = (int*)(GIC_REDIST_BASE + 0x10000 + 0x80 +
		(1 << 18) * (GET_CPUID() & 0xff));
	gic_dist_redist[0] = ~0; // Grp1 interrupts

	if (GET_CPUID() == 0) {
		int* gic_dist_int = (int*)(GIC_DIST_BASE + 0x84);

		gic_dist_int[0] = ~0;
		gic_dist_int[1] = ~0;
		gic_dist_int[2] = ~0;
	}

	/* SRE & Disable IRQ/FIQ Bypass & Allow EL2 access to ICC_SRE_EL2 */
	OR_SREG(S3_6_C12_C12_5, 0xf); // enable 0xf
	__asm volatile("isb");
	SET_SREG(S3_0_c12_c12_6, 1); // ICC_IGRPEN0_EL1 Enable
	SET_SREG(S3_0_C12_C12_7, 1); // ICC_IGRPEN1_EL1 Enable

#else
	if (GET_CPUID() == 0) {
		int* gic_dist = (int*)GIC_DIST_BASE; // GICD_CTLR
		gic_dist[0] = 3;                      // EnableGrp0 | EnableGrp1
	}
	int* gic_dist_redist = (int*)(GIC_REDIST_BASE + 0x80);
	gic_dist_redist[0] = ~0;
	if (GET_CPUID() == 0) {
		gic_dist_redist[1] = ~0;
		gic_dist_redist[2] = ~0;
	}
	int* gic_cpu_base = (int*)GIC_CPU_BASE;
	gic_cpu_base[0] = 3;      // EnableGrp0 | EnableGrp1
	gic_cpu_base[2] = 1 << 7; // allow NS access to GICC_PMR

#endif

}

// UART base
void UART_init(void* uart) {
	int* uart_base = (int*)(0x0000ffffffffffff&(size_t)uart);
	uart_base[9] = 0x10;// ibrd
	uart_base[12] = 0xc300 | 0x0001;// cr
}
#define UART0_BASE_spec (0x0000ffffffffffff&UART0_BASE)

char* phys_to_virt(char* a){ return (char*)(0xffff000000000000|(size_t)a) ;}
char* phys_to_virt_a(char* a,void* params){ return (char*)(0xffff000000000000|(size_t)a) ;}

NO_SP_ATTRIBUTE void init_CPU0(void* DTB_addr, void* cpu_count, void* ram_base,size_t ram_size,void* dev_base) {
	//TODO protect DTB adress and retrieve information
	//stack se
	bMem_section_t  src_dtb=bDTB_get_section(DTB_addr);
	register bKernel_t* ker = bKernel_init((void*)ram_base);
	ker->unsafe_operation=1;
	
	
	//copying the DTB
	ker->dtb.addr.ptr=bKernel_reserve(ker,src_dtb.size);
	ker->dtb.size=src_dtb.size;
	bMem_section_copy(&ker->dtb,&src_dtb);
	ker->dtb.virt_addr.ptr=phys_to_virt(ker->dtb.addr.ptr);
	bKernel_init_pagetable(ker, 1 * 1024 * 1024);
	bKernel_set_TPIDR(ker);
	ker->kernel_space = (sizeof(bKernel_t) + 0xFFFll) & (~0xFFF);//giving the full page to the kernel
	
	bKernel_dtb_extract(ker);
	/*
	ker->cpu_count = bDTB_count_CPU(ker->dtb.addr.ptr);
	
	
	ker->bootmem.addr.raw=0;
	ker->bootmem.size=(size_t)dev_base;
	ker->devmem.addr.ptr =dev_base;
	ker->devmem.size =(size_t)ram_base-(size_t)dev_base;
	ker->ram.addr.ptr=ram_base;
	ker->ram.size=ram_size;
	*/

	
	//unused ram init
	bKernel_init_ram(ker,ker->ram_map.mem.addr.raw+ker->kernel_space,ker->ram_map.mem.size-ker->kernel_space,phys_to_virt(ker->ram_map.mem.size+ker->kernel_space));
	//handling executable writable data
	
	
	//buffer_uart_unsafe(UART0_BASE_spec,ker->dbg_buffer,100,"ker->unreserved_ram=%llx\n",ker->unreserved_ram.addr);

	/*
	kernel_printf_before_boot(ker, "CPU COUNT=%i\n", ker->cpu_count);
	bKernel_init_pagetable(ker, 1 * 1024 * 1024);//1MB

	//non writable data
	bPT_entry_t boot_entry = DEFAULT_TABLE_ENTRY;
	PT_RAW_ADRESS_SET(boot_entry.raw, ker->bootmem.addr.raw);//this page have nececerly the address 0
	boot_entry.raw |= PT_LOW_AF | PT_LOW_SH_INNER | PT_LOW_AP_RW_EL1 | PT_LOW_IDX2;
	ker->bootmem.virt_addr.ptr = bKernel_allocate_phys_page(ker, boot_entry, ker->bootmem.size);
	kernel_printf_before_boot(ker, "bootmem@%llx\n", ker->bootmem.addr);
	kernel_printf_before_boot(ker, "bootmem_size=%llx\n", ker->bootmem.size);


	//device mem
	bPT_entry_t dev_entry = DEFAULT_TABLE_ENTRY;
	PT_RAW_ADRESS_SET(dev_entry.raw, ker->devmem.addr.raw);
	dev_entry.raw |= PT_LOW_AF | PT_LOW_SH_INNER | PT_LOW_AP_RW_EL0 | PT_LOW_IDX0;
	ker->devmem.virt_addr.ptr = bKernel_allocate_phys_page(ker, dev_entry, ker->devmem.size);
	kernel_printf_before_boot(ker, "device@%llx => size=%llx\n", ker->devmem.addr, ker->devmem.size);

	//ugly copy
	/*register char* d = ker->bss_data.addr;
	register char* o = &_sdata;
	while (o < &_ebss) {
		*d = *o;
		d++; o++;
	}
	register char* d = ker->bss_data.addr;
	register char* o = &_sdata;
	while (o < &_ebss) {
		*d = *o;
		d++; o++;
	}
	*/
	/*
	kernel_printf_before_boot(ker, "ram allocation\n");
	bPT_entry_t ram_entry = DEFAULT_TABLE_ENTRY;
	PT_RAW_ADRESS_SET(ram_entry.raw, ker->ram.addr.ptr);
	ram_entry.raw |= PT_LOW_AF | PT_LOW_SH_INNER | PT_LOW_AP_RW_EL0 | PT_LOW_IDX3;

	char* ram_addr = bKernel_allocate_phys_page(ker, ram_entry, ker->ram.size);
	kernel_printf_before_boot(ker, "ram@%llx\n", ram_addr);
	*/

	/*bPT_entry_t kernel_entry = DEFAULT_TABLE_ENTRY;
	PT_RAW_ADRESS_SET(kernel_entry.raw, ram_base);
	kernel_entry.raw |= PT_LOW_AF | PT_LOW_SH_INNER | PT_LOW_AP_RW_EL0 | PT_LOW_IDX1;
	size_t ker_addr = (size_t)bKernel_allocate_new_page(ker, kernel_entry, ker_page);
	*/
	//kernel_printf_before_boot(ker, "ker sp=%llx pa=%llx\n", STACK_BOTTOM(ker), STACK_BOTTOM(ker));
	//PT_RAW_ADRESS_SET(kernel_entry.raw, kernel_section.addr);
	//ker->this_addr=bKernel_allocate_phys_page(ker, kernel_entry, kernel_section.size);
	//kernel_printf_before_boot(ker,"new addr=%llx\n",ker->this_addr);

	bMem_section_t exec_ro_section=bMem_section_init(&_sro_sections,&_ero_sections);
	bMem_section_t exec_rw_section=bMem_section_init(&_srw_sections,&_erw_sections); 
	ker->exec_ro_section.mem=bKernel_ram_alloc(ker,exec_ro_section.size);
	ker->exec_rw_section.mem=bKernel_ram_alloc(ker,exec_rw_section.size);


	//ker->exec_ro_section=exec_ro_section;
	//ker->exec_rw_section=exec_rw_section;
	bMem_section_copy(&ker->exec_ro_section.mem,&exec_ro_section);
	bMem_section_copy(&ker->exec_rw_section.mem,&exec_rw_section);
	ker->exec_ro_section.mem.virt_addr=exec_ro_section.addr;
	ker->exec_rw_section.mem.virt_addr=exec_rw_section.addr;

	ker->exec_ro_section.template.raw=PT_LOW_AF | PT_LOW_SH_INNER | PT_LOW_AP_R_EL0 | PT_LOW_IDX2;
	ker->exec_rw_section.template.raw=PT_LOW_AF | PT_LOW_SH_INNER | PT_LOW_AP_RW_EL0 | PT_LOW_IDX2;
	bKernel_map_section(ker,&ker->exec_ro_section);
	bKernel_map_section(ker,&ker->exec_rw_section);
	
	//buffer_uart_unsafe(UART0_BASE_spec,ker->dbg_buffer,100,"ker->r\n",ker->unreserved_ram.addr);
	//bMem_section_info(&ker->exec_ro_section.mem);
	//bPT_head_dbg_info(ker->phys_pt_head,0);
	//bPT_head_dbg_info(ker->virt_pt_head,0);	
	//bPT_entry_t kernel_entry = DEFAULT_TABLE_ENTRY;
	//bMem_section_t kernel_section={.addr=ker,.size=sizeof(bKernel_t)};
	//kernel_entry.raw |= PT_LOW_AF | PT_LOW_SH_INNER | PT_LOW_AP_RW_EL0 | PT_LOW_IDX2;
	//ker->this_addr=bKernel_map_section(ker,kernel_entry,&kernel_section);
	ker->this_addr=(char*)(0xffff000000000000|(size_t)ker->this_addr);
	
	bKernel_set_TPIDR(ker);
	//kernel_printf_before_boot(ker, "afterk=%llx\n", after_ker);

	//SREG CONFIGURATION
	config_system_REG();
	arm_v8_timing_init();
	UART_init((char*)UART0_BASE);
	GIC_init();
	config_mair();
	
	void* start_addr =((char*)_start_ns-exec_ro_section.addr.ptr)+ker->exec_ro_section.mem.virt_addr.ptr;
	

	pstate_t kernel_boot_state = ZERO_PSTATE;
	kernel_boot_state.info.CurrentEL = 1;
	kernel_boot_state.info.SPSel = 1;
	kernel_boot_state.info.D = 1;
	kernel_boot_state.info.A = 1;
	kernel_boot_state.info.I = 1;
	kernel_boot_state.info.F = 1;
	kernel_boot_state.info.RW = 0;
	
	ker->phys_pt_head->info.EL = ELt2 | ELt1 | ELt0;
	ker->virt_pt_head->info.EL = ELt2 | ELt1 | ELt0;
	bPT_mmu(ker->virt_pt_head);
	bPT_mmu(ker->phys_pt_head);
	SET_SREG(SP_EL2, (size_t)STACK_BOTTOM(ker));
	SET_SREG(SP_EL1, (size_t)STACK_BOTTOM(((bKernel_t*)(ker->this_addr))));
#if !NO_PREFETCH_BEFORE_BOOT
	dbg_printf("PMCCNTR_EL0=%llx\n", GET_SREG(PMCCNTR_EL0));
	dbg_printf("PMCCNTR_EL0=%llx\n", GET_SREG(PMCCNTR_EL0));
#endif // NO_PREFETCH_BEFORE_BOOT
	__asm volatile(
	"mov	x21, %1\n"/* Return after mode switch*/
	"mov	x20, %0\n"
	"msr	elr_el3, x21\n"
	"msr	spsr_el3, x20\n"
	"ldr	x0, =0xa0000000\n"
	"eret\n"::"r"(kernel_boot_state.raw),"r"(start_addr));

}

NO_SP_ATTRIBUTE void init_CPUn(void* ram_base) {
	register bKernel_t* ker = KERNEL_AT(ram_base);
	ker->unsafe_operation = 0;
	if (GET_CPUID() < ker->cpu_count)
		;//for (register int i = 0; i < GET_CPUID(); i++)__asm("nop");
	else
		__asm("WFI\n WFI\n B .\n");
	
	bKernel_set_TPIDR(ker);
	bPT_mmu(ker->phys_pt_head);
	bPT_mmu(ker->virt_pt_head);
	
	register bThread_t* t = bKernel_thread_by_id(ker, GET_CPUID());
	if(t==BAD_ADDR) __asm("WFI\n WFI\n B .\n");
	
	
	config_system_REG();
	config_mair();
	arm_v8_timing_init();
	OR_SREG(SCTLR_EL2, SCTLR_ICACHE |SCTLR_CACHE| SCTLR_MMU);
	OR_SREG(SCTLR_EL1, SCTLR_CACHE | SCTLR_ICACHE | SCTLR_MMU);
	__asm volatile("DSB SY\n ISB\n");
	#if !FAST_BOOT
	noisy_mutex_lock(&ker->kernel_m);
	bThread_debug_info(t);
	#endif
	bThread_launch_in_exception(t);
	__asm("SEV\n");
}

void bDTB_dbg_info(void* dft);
void _start_ns() {
	pstate_t kernel_boot_state = ZERO_PSTATE;
	kernel_boot_state.info.CurrentEL = 1;
	kernel_boot_state.info.SPSel = 1;
	kernel_boot_state.info.D = 1;
	kernel_boot_state.info.A = 1;
	kernel_boot_state.info.I = 1;
	kernel_boot_state.info.F = 1;
	kernel_boot_state.info.RW = 0;
	bKernel_t* ker = KERNEL_TPIDR();
	if (GET_CPUID() == 0) {
		//char* start_addr= ((char*)_start_ns-ker->exec_ro_section.addr)+ker->exec_ro_section.virt_addr;
		//bKernel_printf(ker, "ker @ %llx \n", ker);
		kernel_printf_before_boot(ker, "cpu_count=%i\n", ker->cpu_count);
		kernel_printf_before_boot(ker, "ker->th_head=%llx\n", ker->th_head);
		bAlloc_addr_op(ker->kernel_alloc_head,phys_to_virt);
		bList_addr_op(ker->uart_list,phys_to_virt_a,NULL);
		ker->kernel_alloc_head=phys_to_virt(ker->kernel_alloc_head);
		ker->uart_list=phys_to_virt(ker->uart_list);
		//bKernel_printf(ker, "ker->unreserved_ram=[%llx:%llx] VA=%llx \n", ker->unreserved_ram.addr, ker->unreserved_ram.addr + ker->unreserved_ram.size,ker->unreserved_ram.virt_addr);
		bKernel_init_alloc_table(ker, BAD_ADDR_ULL);
		kernel_printf_before_boot(ker, "ker->alloc_head=%llx\n", ker->alloc_head);
		for (int i = 0; i < ker->cpu_count; i++) {

			bThread_t* t = bKernel_create_thread(ker, ker->virt_pt_head, 0x1000000);

			kernel_printf_before_boot(ker, "created_thread %i\n", i);

			bThread_setup(t,_start_ns, kernel_boot_state);
			//bThread_debug_info(t);
		}
		
		
		
		bThread_t* t = bKernel_thread_by_id(ker, 0);
		if (t == BAD_ADDR)__asm("WFI\n WFI\n B .\n");
		bThread_setup(t, call_first_function, kernel_boot_state);
		#if !FAST_BOOT 
			bThread_debug_info(t);
		#endif
		OR_SREG(SCTLR_EL1, SCTLR_CACHE | SCTLR_ICACHE | SCTLR_MMU);
		__asm volatile("ISB\n DSB SY");
		//bKernel_dtb_extract(ker);
		bKernel_printf(ker, "MAIN : kernel @%llx, size=%llx\n", ker,ker->kernel_space);
		bKernel_printf(ker, "MAIN : DTB @%llx, size=%llx\n", ker->dtb.addr,ker->dtb.size);
		bKernel_printf(ker, "MAIN : KERNEL_RESERVED @%llx \n", ker->KERNEL_RESERVED);
		bKernel_printf(ker, "MAIN : th_head %llx\n", ker->th_head);
		bKernel_printf(ker, "MAIN : waiting for %i cpu\n", ker->cpu_count);
		bKernel_printf(ker,"MAIN : ro section VA=%llx PA=%llx\n",ker->exec_ro_section.mem.virt_addr,ker->exec_ro_section.mem.addr);
		bKernel_printf(ker,"MAIN : rw section VA=%llx PA=%llx\n",ker->exec_rw_section.mem.virt_addr,ker->exec_rw_section.mem.addr);
		
		bThread_launch_in_exception(t);
	}
	else {
		#if FAST_BOOT 
			bKernel_printf(ker, "CPU [%i] with thread:%llx\n", GET_CPUID(), bKernel_thread_by_id(ker, GET_CPUID()));
		#else
			dbg_printf("CPU [%i] with thread:%llx\n", GET_CPUID(), bKernel_thread_by_id(ker, GET_CPUID()));
			noisy_mutex_unlock(&ker->kernel_m);
		#endif
			

	}
	call_first_function();
}

void call_first_function() {
	register bKernel_t* ker = KERNEL_TPIDR();
	AND_SREG(SCTLR_EL1, ~SCTLR_CACHE);
	__asm("DSB SY");
	OR_SREG(SCTLR_EL1, SCTLR_CACHE | SCTLR_ICACHE | SCTLR_MMU);
	ker->unsafe_operation = 0;
	arm_v8_timing_init();
	__asm("SEV\n");
	__asm volatile("ISB\n DSB SY");
	bKernel_init_cpu(ker);
	if (GET_CPUID() == 0) {
		// path
		while (ker->cpu_initied < ker->cpu_count) {
			__asm volatile("ISB\n DSB SY");
			__asm("wfe\n wfe");
			__asm volatile("ISB\n DSB SY");
		}
		dbg_printf("Boot finished\n");
		printf("CPU initied=%i/%i\n", ker->cpu_initied, ker->cpu_count);// to continue execution
		bKernel_printf(ker, "CPU initied=%i/%i\n", ker->cpu_initied, ker->cpu_count);
		set_event((event_t*)&(ker->kernel_initied));
		__asm("SEV\n");
		ker->unsafe_operation = 0;
	}
	else {
		bKernel_wait_intied(ker);
	}
	
	__asm volatile("DSB SY\n ISB\n");
	main();

	bKernel_mutex_lock(ker);
	ker->cpu_initied-=1;
	bKernel_mutex_unlock(ker);
	if(ker->cpu_initied==0)exit(0);
	__asm volatile("wfi\n wfi\n B .");
}