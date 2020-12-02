
#define NO_SP_ATTRIBUTE __attribute__((optimize("omit-frame-pointer"))) 
#define NO_RETURN_ATTRIBUTE __attribute__((noreturn))
#ifndef DTB_ADDR
#define DTB_ADDR 0x90000000ULL
#endif
#ifndef KERNEL_POSITION
#define KERNEL_POSITION 0X80000000ULL
#endif

#include <stddef.h>

extern void _all_cpu_entry(void* DTB_addr, void* kernel_pos);

void __reset(){
	__asm(".global _Reset\n _Reset:");//ahaha
	_all_cpu_entry((void*)DTB_ADDR,(void*)KERNEL_POSITION);
}