
#define NO_SP_ATTRIBUTE __attribute__((optimize("omit-frame-pointer"))) 
#define NO_RETURN_ATTRIBUTE __attribute__((noreturn))
#ifndef DTB_ADDR
#define DTB_ADDR 0x2eff8b00
#endif
#ifndef KERNEL_POSITION
#define KERNEL_POSITION 0X80000000ULL
#endif

#include <stddef.h>
#include <kernel/kernel.h>


 __asm (".section .text\n"
 ".global _Reset\n"
 "_Reset:"
 "MSR SCTLR_EL2,xzr\n"
 "ADR x3,.\n"
 " ldr x6 ,=(_stack+2000)\n"
 "mov sp,x6\n"
 "cmp x3,0x1000\n"
 "b _kernel_entry\n" 
 "b.LO _entry\n"\
 "b _kernel_entry\n" 
 "\n") ;
//bKernel_t KERNEL_BOOT_BSS __attribute__((section (".bss")));

extern char _Reset;


extern void _all_cpu_entry(void* DTB_addr, void* kernel_pos);
extern char _bootmem_end,_bootmem_start;
__attribute__((section (".stack"))) size_t _stack[2000];


void __attribute__((section (".kernel_start"))) __kernel_reset(){
	__asm(".global _kernel_entry\n _kernel_entry:");//ahaha
		register void* DTB_addr __asm("x0");
		register size_t kernel_pos;
		__asm("ADR %0,_bootmem_end":"=r"(kernel_pos):);
		__asm(" ldr x6 ,=(_stack+2000)\n");
 		__asm("mov sp,x6\n");
		//uart_puts("test");
		kernel_pos=((size_t)kernel_pos+0xFFF)&~0xFFF;//aligning on the next 4k page
		_all_cpu_entry(DTB_addr,(void*)kernel_pos);
}
void __reset(){
		__asm(".global _entry\n _entry:");//ahaha
		_all_cpu_entry((void*)DTB_ADDR,(void*)KERNEL_POSITION);

}
long long __attribute__((section (".sec_cpu_start"))) sec_cpu_start = &_Reset;

__asm(".section .text.boot0\n"
"B _kernel_entry\n"
".section .text");

//void* __attribute__((section (".kernel_start"))) reset_vector = &__reset;