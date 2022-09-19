#include "kernel/wrapper.h"
#include "aarch64/kernel_macro.h"
#include "kernel/debug.h"
#include "aarch64/mmu.h"
#include "aarch64/cache.h"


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
extern int main(int argc,char* argv[]);
void init_CPU0(void* DTB_addr,void* kernel_pos);
void init_CPUn(void* kernel_pos);
void _start_ns();
void call_first_function();
//__asm(".align 4\n exception_table_el3:");
//EXECPTION_TABLE0(all_exception_EL3, all_exception_EL3, all_exception_EL3, all_exception_EL3);
//EXECPTION_TABLE0(all_exception_EL3, all_exception_EL3, all_exception_EL3, all_exception_EL3);
//EXECPTION_TABLE0(all_exception_EL3, all_exception_EL3, all_exception_EL3, all_exception_EL3);
//EXECPTION_TABLE0(all_exception_EL3, all_exception_EL3, all_exception_EL3, all_exception_EL3);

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
__asm(
".macro PUT_64B high, low\n .word \\low \n .word \\high \n .endm\n"
".macro BLOCK_1GB PA, ATTR_HI, ATTR_LO\n"
"PUT_64B \\ATTR_HI, ((\\PA) & 0xC0000000) | \\ATTR_LO | 0x1\n"
".endm\n"
".macro TABLE_ENTRY PA, ATTR\n"
"PUT_64B \\ATTR, (\\PA) + 0x3\n"
".endm\n"
".macro BLOCK_2MB PA, ATTR_HI, ATTR_LO\n"
"PUT_64B \\ATTR_HI, ((\\PA) & 0xFFE00000) | \\ATTR_LO | 0x1\n"
".endm\n"
".align 12 \n"
"_default_ttb0_base: \n"
"TABLE_ENTRY _sub_table, 0\n"
"BLOCK_1GB 0x40000000, 0, (0x440) \n"
"BLOCK_1GB 0x80000000, 0, (0x444) \n"
"BLOCK_1GB 0xC0000000, 0, (0x444) \n"
".align 12 \n"
"_sub_table:\n"
".set ADDR, 0x000000\n"
".rept 0x100\n"
"BLOCK_2MB ADDR,0,0x444\n"
".set ADDR, ADDR+0x200000\n"
".endr\n"//0x30000000
".rept 0x100\n"
"BLOCK_2MB ADDR,0,0x440\n"
".set ADDR, ADDR+0x200000\n"
".endr\n"
);
extern char _default_ttb0_base;
volatile char _sec_cpu_can_run=0;
NO_SP_ATTRIBUTE  void _all_cpu_entry(void* DTB_addr,void* kernel_pos) {
	//uart_puts("hi\n");
	SET_SREG_symbol(VBAR_EL2, DEFAULT_EXCEPTION_TABLE_BADDR);
	SET_SREG_symbol(VBAR_EL1, DEFAULT_EXCEPTION_TABLE_BADDR);
	SET_SP(STACK_BOTTOM(KERNEL_AT(kernel_pos))-0x20);
	RESET_TPIDR();
	SET_SREG(TCR_EL2,0x3520 );
	SET_SREG(MAIR_EL2,MAIR_TE(0, MAIR_DEV_nGnRnE)|MAIR_TE(1, MAIR_MEM_IN_WB_W | MAIR_MEM_OUT_WB_W) );
	SET_SREG(TTBR0_EL2,&_default_ttb0_base);
	__asm("ISB\n DSB SY");
	SET_SREG(sctlr_el2,SCTLR_nAA|1|SCTLR_ICACHE);
	__asm("ISB\n DSB SY");
	if(_EL3()){
		SET_SREG(TCR_EL3,0x3520 );
		SET_SREG_symbol(VBAR_EL3, DEFAULT_EXCEPTION_TABLE_BADDR);
		SET_SREG(MAIR_EL3,MAIR_TE(0, MAIR_DEV_nGnRnE) |MAIR_TE(1, MAIR_MEM_IN_WB_W | MAIR_MEM_OUT_WB_W) );
		SET_SREG(TTBR0_EL3,&_default_ttb0_base);
		__asm("DSB SY");__asm("ISB");
		SET_SREG(sctlr_el3,SCTLR_nAA|1);
		__asm("DSB SY");__asm("ISB");
	}
	
	
	if (GET_CPUID()==0) {
		//while(1)
		__asm("ldr     x8, =_sbss\n"
		"   ldr     x9, =_ebss\n"
		"	cmp 	x8, x9\n"
		"  bge     4f\n"
		"3:   str     xzr, [x8], #8\n"
		"   cmp     x8, x9\n"
		"   blt  3b\n"
		"4:nop\n":::"x8","x9");
		flush_cache_all();
		SET_SREG(CPTR_EL2,(0x3ull<<20)|(0x3ull<<16));
		//uart_puts("hi\n");
		init_CPU0(DTB_addr,kernel_pos);	
	}
	else {
		while(_sec_cpu_can_run==0)__asm("nop\nWFE");
		SET_SP(STACK_BOTTOM(KERNEL_AT(kernel_pos)) - (0x100 * GET_CPUID()));
		init_CPUn(kernel_pos);
	}


}
void config_mair() {
	register long long v = 0x0LL |
		MAIR_TE(0, MAIR_DEV_nGnRnE) | //devices
		MAIR_TE(1, MAIR_MEM_IN_WB_RW | MAIR_MEM_OUT_WB_RW) | //phys map ram
		MAIR_TE(2, MAIR_MEM_IN_WB_RW | MAIR_MEM_OUT_WB_RW) | //bootmem
		MAIR_TE(3, MAIR_MEM_IN_WB_TRANS_RW | MAIR_MEM_OUT_WB_TRANS_RW) | //ram
		MAIR_TE(4, MAIR_MEM_IN_WT_RW | MAIR_MEM_OUT_WT_RW) |
		MAIR_TE(5, MAIR_MEM_IN_WT_RW | MAIR_MEM_OUT_WT_RW) |
		MAIR_TE(6, MAIR_MEM_IN_WB_TRANS_W | MAIR_MEM_OUT_WB_TRANS_W);
	//SET_SREG(MAIR_EL2, v);
	SET_SREG(MAIR_EL1, v);
}

void config_system_REG(){
	if(_EL3()){
		SET_SREG(scr_el3, (SCR_HCE | SCR_AARCH64|SCR_NSECURE));
		SET_SREG(MDCR_EL3,(0x1f));
		SET_SREG(cptr_el3, 0LL);// Disable copro. traps to EL3
	}

	SET_SREG(VTTBR_EL2, 0);
	SET_SREG(CPTR_EL2,(0x3ull<<20)|(0x3ull<<16));//enabling SVE EL2
	SET_SREG(CPACR_EL1,(0x3ull<<20)|(0x3ull<<16));//enabling SVE EL1
	SET_SREG(CNTHCTL_EL2,0)
	OR_SREG(CNTHCTL_EL2,(1ull<<0));//enabling CNTPCT_EL0 at EL1

	OR_SREG(S3_1_C15_C2_1, (0x1 << 6)); // The SMP bit.

	SET_SREG(HCR_EL2, HCR_AArch64|HCR_SWIO);
	SET_SREG(MDCR_EL2, 0x1f|(1<<7));

	//dbg_printf("meddling MMU\n");//comment to debug
	SET_SREG(SCTLR_EL1, 0LL);

	config_mair();

	OR_SREG(SCTLR_EL2, SCTLR_SA0|SCTLR_UCI|SCTLR_nAA);
	OR_SREG(SCTLR_EL1, SCTLR_SA0|SCTLR_UCI|SCTLR_nAA);
	if(_EL3()){
		SET_SREG(SCTLR_EL2, 0LL);
		OR_SREG(SCTLR_EL2, SCTLR_MMU);
		OR_SREG(SCTLR_EL2, SCTLR_ICACHE|SCTLR_CACHE);
	}

	OR_SREG(SCTLR_EL1, SCTLR_MMU|SCTLR_ICACHE);
	SET_SREG(VMPIDR_EL2,GET_SREG(MPIDR_EL1));//keeping the default value

	OR_SREG(PMCCFILTR_EL0, 1 << 27 | 1 << 26 | 1 << 30 | 1 << 31 | 1 << 29 | 1 << 28);
}

void _start_ns_();
extern char _ebss,_stack,_sdata, _erodata, _stext,_sro_sections,_ero_sections,_srw_sections,_erw_sections,_bootmem_end,_suser_ro,_skernel_ro,_ekernel_ro,_euser_ro;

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
extern char _Reset;
bContext_storage_t _temp_ctx;
NO_SP_ATTRIBUTE void init_CPU0(void* DTB_addr,void* kernel_pos) {
	register uint64_t PC;
	register bKernel_t* ker;
	//uart_puts("a\n");
	ker = bKernel_init((void*)kernel_pos);//
	//dbg_printf("early =%llx\n",DTB_addr);
	//bDTB_dbg_info(DTB_addr);
	__asm("ADR %0,.":"=r"(PC):);
	//TODO protect DTB adress and retrieve information
	//stack se
	bMem_section_t  src_dtb=bDTB_get_section(DTB_addr);
	//dbg_printf("early =%llx\n",DTB_addr);
	bMem_section_t ram_sec=bDTB_get_ram(DTB_addr);
	//dbg_printf("early =%llx\n",DTB_addr);
	//uart_puts("b\n");
	
	if(PC<ram_sec.addr.raw){
		//dbg_printf("kernel at %llx,DTB at %llx, PC at %llx\n",kernel_pos,DTB_addr,PC);
		ker->kernel_mode=0;
	}else{
		//dbg_printf("kernel mode at %llx,DTB at %llx, PC at %llx\n",kernel_pos,DTB_addr,PC);
		ker->kernel_mode=1;
	}
	
	ker->unsafe_operation=1;
	//uart_puts("c\n");
	
	//copying the DTB
	//dbg_printf("allocating dtb\n");
	ker->dtb.addr.ptr=bReserve_alloc(ker,src_dtb.size);
	ker->dtb.size=src_dtb.size;
	//dbg_printf("copying dtb=%llx\n",ker->dtb.size);
	bMem_section_copy(&ker->dtb,&src_dtb);
	//dbg_printf("dtb copied\n");
	ker->dtb.virt_addr.ptr=phys_to_virt(ker->dtb.addr.ptr);
	bKernel_init_pagetable(ker, 1 * 1024 * 1024);
	PHY_(ker,virt_pt_head)->info.TCR_conf&=~TCR_IPS_MASK;
	PHY_(ker,virt_pt_head)->info.TCR_conf|=TCR_IPS_40;
	PHY_(ker,phys_pt_head)->info.TCR_conf&=~TCR_IPS_MASK;
	PHY_(ker,phys_pt_head)->info.TCR_conf|=TCR_IPS_40;
	bKernel_set_TPIDR(ker);
	ker->kernel_space = (sizeof(bKernel_t) + 0xFFFll) & (~0xFFF);//giving the full page to the kernel
	//dbg_printf("dtb extract\n");
	//extracting RAM, UART and 
	//uart_puts("d\n");

	bKernel_dtb_extract(ker);
	if(ker->uart_list->length>0)
		bDbg_register_dbg_uart(ker,bKernel_get_uart(ker,-1));
	else{
		bUART_t rpi_uart=bUART_init(0x00003f215040,0xffff00003f215040,0,"uart8250");
		bDbg_register_dbg_uart(ker,&rpi_uart);
		bDbg_printf("default uart initied\n");
	}
	dbg_printf("kernel mode at %llx,DTB at %llx, PC at %llx\n",kernel_pos,DTB_addr,PC);
	dbg_printf("uart pa=%llx,va=%llx\n",ker->dbg_uart.paddr,ker->dbg_uart.vaddr);
	//unused ram init
	bKernel_init_ram(ker,
	(char*)ker+ker->kernel_space,
	ker->ram_map.mem.size+ker->ram_map.mem.addr.raw-((size_t)ker+ker->kernel_space),
	phys_to_virt((char*)ker+ker->kernel_space));
	dbg_printf("mapping\n");
	
	//
	bMem_section_t user_ro_section=bMem_section_init(&_suser_ro,&_euser_ro);
	bMem_section_t kernel_ro_section=bMem_section_init(&_skernel_ro,&_ekernel_ro);
	bMem_section_t exec_rw_section=bMem_section_init(&_srw_sections,&_erw_sections); 
	
	if(ker->kernel_mode){
		ker->user_ro_section.mem=user_ro_section;
		ker->kernel_ro_section.mem=kernel_ro_section;
		ker->exec_rw_section.mem=exec_rw_section;
	}else{
		//copying the executable and mapping it at the same place
		ker->user_ro_section.mem=bKernel_ram_alloc(ker,user_ro_section.size);
		ker->kernel_ro_section.mem=bKernel_ram_alloc(ker,user_ro_section.size);
		ker->exec_rw_section.mem=bKernel_ram_alloc(ker,exec_rw_section.size);
		//bMem_section_info(&ker->exec_ro_section.mem);
		//bMem_section_info(&ker->exec_rw_section.mem);
		bMem_section_copy(&ker->user_ro_section.mem,user_ro_section.addr.ptr);
		bMem_section_copy(&ker->kernel_ro_section.mem,kernel_ro_section.addr.ptr);
		bMem_section_copy(&ker->exec_rw_section.mem,exec_rw_section.addr.ptr);
	}
	//mapping the executable at the right address to keep the symbol information
	ker->user_ro_section.mem.virt_addr.ptr=user_ro_section.addr.ptr;
	ker->kernel_ro_section.mem.virt_addr.ptr=kernel_ro_section.addr.ptr;
	ker->exec_rw_section.mem.virt_addr.ptr=exec_rw_section.addr.ptr;
	ker->user_ro_section.template.raw=DEFAULT_TABLE_ENTRY.raw|PT_LOW_AF | PT_LOW_SH_INNER | PT_LOW_AP_RW_EL1 | PT_LOW_IDX3;
	ker->kernel_ro_section.template.raw=DEFAULT_TABLE_ENTRY.raw|PT_LOW_AF | PT_LOW_SH_INNER | PT_LOW_AP_R_EL1 | PT_LOW_IDX3;
	ker->exec_rw_section.template.raw=DEFAULT_TABLE_ENTRY.raw|PT_LOW_AF | PT_LOW_SH_INNER | PT_LOW_AP_RW_EL1 | PT_LOW_IDX3;
	dbg_printf("mapping\n");
	bKernel_map_section(ker,&ker->user_ro_section);
	bKernel_map_section(ker,&ker->kernel_ro_section);
	bKernel_map_section(ker,&ker->exec_rw_section);
	


	//bPT_head_dbg_info(ker->phys_pt_head,0);
	//changing kernel adress to be in the physical region
	ker->this_addr=(char*)(0xffff000000000000|(size_t)ker->this_addr);
	bKernel_set_TPIDR(ker);;
	dbg_printf("sysreg\n");
	//SREG CONFIGURATION
	
	arm_v8_timing_init();
	//UART_init((char*)UART0_BASE);
	//GIC_init();
	//config_mair();
	
	//void* start_addr =((char*)_start_ns-exec_ro_section.addr.ptr)+ker->exec_ro_section.mem.virt_addr.ptr;
	//bDTB_dbg_info(ker->dtb.addr.ptr);

	pstate_t kernel_boot_state = ZERO_PSTATE;
	kernel_boot_state.info.CurrentEL = 1;
	kernel_boot_state.info.SPSel = 0;
	kernel_boot_state.info.D = 1;
	kernel_boot_state.info.A = 1;
	kernel_boot_state.info.I = 1;
	kernel_boot_state.info.F = 1;
	kernel_boot_state.info.RW = 0;
	bKernel_printf(ker, "ker @ %llx p=> %llx \n", ker,ker->this_addr);
	
	PHY_(ker,phys_pt_head)->info.EL =  ELt1 | ELt0;
	PHY_(ker,virt_pt_head)->info.EL = ELt1 | ELt0;
	PHY_(ker,phys_pt_head)->info.asid=1;
	PHY_(ker,virt_pt_head)->info.asid=1;
	bPT_mmu(PHY_(ker,virt_pt_head));
	bPT_mmu(PHY_(ker,phys_pt_head));
	bKernel_vbar(ker);
	//bPT_head_dbg_info(PHY_(ker,virt_pt_head),1);
	//bPT_head_dbg_info(PHY_(ker,phys_pt_head),1);
	config_system_REG();
	//bPT_head_dbg_info(ker->phys_pt_head,0);
	//AND_SREG(SCTLR_EL1,~SCTLR_MMU);
	if(_EL3())
		SET_SREG(SP_EL2, (size_t)STACK_BOTTOM(ker));
	SET_SREG(SP_EL1, (size_t)STACK_BOTTOM(((bKernel_t*)(ker))));
	dbg_printf("PMCCNTR_EL0=%llx\n", GET_SREG(PMCCNTR_EL0));
	dbg_printf("uart@%llx pa=%llx,va=%llx\n",&ker->dbg_uart,ker->dbg_uart.paddr,ker->dbg_uart.vaddr);
	dbg_printf("PMCCNTR_EL0=%llx\n", GET_SREG(PMCCNTR_EL0));
	dbg_printf("CNTPCT_EL0=%llx\n", GET_SREG(CNTPCT_EL0));
	dbg_printf("CNTPCT_EL0=%llx\n", GET_SREG(CNTPCT_EL0));
	dbg_printf("CNTHCTL_EL2=%llx\n", GET_SREG(CNTHCTL_EL2));
	dbg_printf("TTBR1_EL1=%llx\n", GET_SREG(TTBR1_EL1));
	dbg_printf("TTBR0_EL1=%llx\n", GET_SREG(TTBR0_EL1));
	dbg_printf("TTBR0_EL2=%llx\n", GET_SREG(TTBR0_EL2));
	dbg_printf("HCR_EL2=%llx\n", GET_SREG(HCR_EL2));
	dbg_printf("SCTLR_EL2=%llx\n", GET_SREG(SCTLR_EL2));
//dcache_flush_s(ker,sizeof(bKernel_t));
	flush_cache_all();
	_temp_ctx=bContext_storage_t_NULL();
	_temp_ctx.pstate=kernel_boot_state;
	_temp_ctx.PC=_start_ns;
	_temp_ctx.SP= (size_t)STACK_BOTTOM(((bKernel_t*)(ker->this_addr)));
	_temp_ctx.X[20]=_temp_ctx.SP;
	dbg_printf("SP=%llx\n",_temp_ctx.SP);
	bContext_restore_after_exception(&_temp_ctx,GET_EL());
}

NO_SP_ATTRIBUTE void init_CPUn(void* kernel_pos) {
	register bKernel_t* ker = KERNEL_AT(kernel_pos);
	//uart_puts("c");
	bKernel_set_TPIDR(ker);

	//dbg_printf("cpu_wake_up");
	if (GET_CPUID() < ker->cpu_count)
		;//for (register int i = 0; i < GET_CPUID(); i++)__asm("nop");
	else{
		
		__asm("WFI\n WFI\n B .\n");
	}
	bKernel_set_TPIDR(ker);
	bPT_mmu(PHY_(ker,virt_pt_head));
	bPT_mmu(PHY_(ker,phys_pt_head));
	register bThread_t* t;
	do{
	 t= bKernel_thread_by_id(ker, GET_CPUID());
	}while(t==BAD_ADDR);

	config_system_REG();
	arm_v8_timing_init();
	//SET_SREG(TTBR0_EL2,ker->phys_pt_head->table);
	if(_EL3()){
		OR_SREG(SCTLR_EL2, SCTLR_MMU);
		__asm volatile("DSB SY\n ISB\n");
	}
	//#if !FAST_BOOT
	//noisy_mutex_lock(&ker->kernel_m);
	//bThread_debug_info(t);
	//#endif
	ENABLE_CACHE_EL(1,TRUE);
	bThread_launch_in_exception(t);
	__asm("SEV\n");
}
extern char _start_ns_2;
void bDTB_dbg_info(void* dft);
void __attribute__((aligned(64))) _start_ns() {
	register size_t x20 __asm("x20");
	register size_t curr_sp __asm("sp");
	
	//dbg_printf("SCTLR_EL1=%llx\n", GET_SREG(SCTLR_EL1));
	//dbg_printf("SP=%llx\n",curr_sp);
	//dbg_printf("EL1!\n");
	register bKernel_t* ker = KERNEL_TPIDR();
	bKernel_vbar(ker);
	//ENABLE_CURRENT_MMU(STACK_BOTTOM(((bKernel_t*)(ker->this_addr))));
	ker = KERNEL_TPIDR();
	pstate_t kernel_boot_state = ZERO_PSTATE;
	kernel_boot_state.info.CurrentEL = 1;
	kernel_boot_state.info.SPSel = 1;
	kernel_boot_state.info.D = 1;
	kernel_boot_state.info.A = 1;
	kernel_boot_state.info.I = 1;
	kernel_boot_state.info.F = 1;
	kernel_boot_state.info.RW = 0;
	//dbg_printf("EL1!\n");
	__asm volatile("ISB\n DSB SY\n DMB SY");
	
	if (GET_CPUID() == 0) {
		ker->unsafe_operation = 1;
		//char* start_addr= ((char*)_start_ns-ker->exec_ro_section.addr)+ker->exec_ro_section.virt_addr;
		bKernel_printf(ker, "ker @ %llx p=> %llx \n", ker,ker->this_addr);
		kernel_printf_before_boot(ker, "cpu_count=%i\n", ker->cpu_count);
		kernel_printf_before_boot(ker, "ker->th_head=%llx\n", ker->th_head);
		kernel_printf_before_boot(ker, "ker->reserve_alloc_head=%llx\n", ker->reserve_alloc_head);
		//bAlloc_addr_op(ker->kernel_alloc_head,phys_to_virt);
		bList_addr_op(ker->uart_list,phys_to_virt_a,NULL);
		ker->uart_list=phys_to_virt(ker->uart_list);
		//bKernel_printf(ker, "ker->unreserved_ram=[%llx:%llx] VA=%llx \n", ker->unreserved_ram.addr, ker->unreserved_ram.addr + ker->unreserved_ram.size,ker->unreserved_ram.virt_addr);
		bKernel_init_paged_alloc(ker, BAD_ADDR_ULL);
		kernel_printf_before_boot(ker, "ker->alloc_head=%llx\n", ker->alloc_head);
		for (int i = 0; i < ker->cpu_count; i++) {

			bThread_t* t = bKernel_create_thread(ker, PHY_ACCESS(ker,ker->virt_pt_head), 0x100000);

			kernel_printf_before_boot(ker, "created_thread %i\n", i);

			bThread_setup(t,_start_ns, kernel_boot_state);
			bThread_debug_info(t);
		}
		
		
		
		bThread_t* t = bKernel_thread_by_id(ker, 0);
		if (t == BAD_ADDR)__asm("WFI\n WFI\n B .\n");
		bThread_setup(t, call_first_function, kernel_boot_state);


		//at this point everything is initied so we can do less important things
		bKernel_extract_args(ker);

		//last point of disable cache
		__asm volatile("ISB\n DSB SY");
		

		//bKernel_dtb_extract(ker);
		bKernel_printf(ker, "MAIN : kernel @%llx, size=%llx\n", ker,ker->kernel_space);
		bKernel_printf(ker, "MAIN : DTB @%llx, size=%llx\n", ker->dtb.addr,ker->dtb.size);
		bKernel_printf(ker, "MAIN : KERNEL_RESERVED @%llx \n", ker->KERNEL_RESERVED);
		bKernel_printf(ker, "MAIN : th_head %llx\n", ker->th_head);
		bKernel_printf(ker, "MAIN : RAM size %i MB\n", ker->ram_map.mem.size>>20);
		bKernel_printf(ker, "MAIN : waiting for %i cpu\n", ker->cpu_count);
		bKernel_printf(ker,"MAIN : kernel ro section VA=%llx PA=%llx S=%llx\n",ker->kernel_ro_section.mem.virt_addr,ker->kernel_ro_section.mem.addr,ker->kernel_ro_section.mem.size);
		bKernel_printf(ker,"MAIN : user ro section VA=%llx PA=%llx S=%llx\n",ker->user_ro_section.mem.virt_addr,ker->user_ro_section.mem.addr,ker->user_ro_section.mem.size);
		bKernel_printf(ker,"MAIN : rw section VA=%llx PA=%llx S=%llx\n",ker->exec_rw_section.mem.virt_addr,ker->exec_rw_section.mem.addr,ker->kernel_ro_section.mem.size);
		bThread_launch_in_exception(t);
	}
	else {
		
		
		//#if FAST_BOOT 
		/*#else
			dbg_printf("CPU [%i] with thread:%llx\n", GET_CPUID(), bKernel_thread_by_id(ker, GET_CPUID()));
			noisy_mutex_unlock(&ker->kernel_m);
		#endif*/
		
		
	}
	
	call_first_function();
}

void call_first_function() {
	
	
	register bKernel_t* ker = KERNEL_TPIDR();
	

	//launching other cpus
	//dbg_printf("launching other cpus\n");
	if (GET_CPUID() == 0) {
		//dcache_flush_s(ker,ker->kernel_space);
		
		ker->unsafe_operation = 0;
		_sec_cpu_can_run=1;
		register size_t* _spin_cpu=(size_t*)0xffff0000000000d8;
		for(register int i=1;i<4;i++){
			_spin_cpu[i]=(size_t)&_Reset;
			//dcache_flush_s(&_spin_cpu[i],8);
		}
		__asm("SEV\n");
		__asm("SEV\n");
		__asm volatile("ISB\n DSB SY");
		//dbg_printf("sctlr=%llx\n",CURR_SCTLR());
		//flush_cache_all();
		//dbg_printf("sctlr=%llx\n",CURR_SCTLR());
		
	}

	
	


	
	arm_v8_timing_init();
	
	
	
	
	//initing current cpus 
	
	ENABLE_CACHE_EL(1,TRUE);
	bKernel_printf(ker, "CPU [%i] with thread:%llx\n", GET_CPUID(), bKernel_thread_by_id(ker, GET_CPUID()));
	bKernel_printf(ker, "CPU [%i] cache:%s\n", GET_CPUID(), IS_CACHE_ON()?"on":"off");
	bKernel_init_cpu(ker);
	if (GET_CPUID() == 0) {
		// path
		
		bKernel_printf(ker,"waiting other cpus\n");
		while (ker->cpu_initied < ker->cpu_count) {
			__asm volatile("ISB\n DSB SY");
			__asm("wfe\n wfe");
			__asm volatile("ISB\n DSB SY");
		}
		bKernel_printf(ker, "Boot finished\n");
		//printf("CPU initied=%i/%i\n", ker->cpu_initied, ker->cpu_count);// to continue execution
		bKernel_printf(ker, "CPU initied=%i/%i\n", ker->cpu_initied, ker->cpu_count);
		set_event((event_t*)&(ker->kernel_initied));
		__asm("SEV\n");
		
		
		
	}
	else {
		//asm volatile("WFI\n WFI\n B .");
		bKernel_wait_intied(ker);
		//asm volatile("WFI\n WFI\n B .");
	}
	//ENABLE_CACHE_EL(1,TRUE);
	__asm volatile("DSB SY\n ISB\n");
	//calling main with arg
	int return_value=main(ker->argc,ker->argv);
	//returning
	printf("CPU[%i]=>return:%i\n",get_cpuid(),return_value);
	bKernel_mutex_lock(ker);
	ker->cpu_initied-=1;
	bKernel_mutex_unlock(ker);
	if(ker->cpu_initied==0)exit(0);
	__asm volatile("wfi\n wfi\n B .");
}