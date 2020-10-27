
#define NO_SP_ATTRIBUTE __attribute__((optimize("omit-frame-pointer"))) 
#define NO_RETURN_ATTRIBUTE __attribute__((noreturn))
#define DTB_ADDR 0x90000000UL
#ifndef CPU_COUNT
#define CPU_COUNT 2
#endif
#define RAM_BASE 0x80000000ULL
#define RAM_SIZE 0x200000000ULL
#define DEV_BASE 0x200000ULL
#include <stddef.h>
/*
_Reset:
	ldr     x4, =DEV_BASE
	ldr     x3, =RAM_SIZE
	ldr     x2, =RAM_BASE
	ldr     x1, =CPU_COUNT
	ldr     x0, =DTB_ADDR
	b      _all_cpu_entry
*/
extern void _all_cpu_entry(void* DTB_addr, void* cpu_count, void* ram_base, size_t ram_size, void* dev_base);

void __reset(){
	__asm(".global _Reset\n _Reset:");
	_all_cpu_entry(DTB_ADDR,CPU_COUNT,RAM_BASE,RAM_SIZE,DEV_BASE);
}