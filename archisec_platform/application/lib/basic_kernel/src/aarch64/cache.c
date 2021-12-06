#include "aarch64/asm.h"
#include "aarch64/kernel_macro.h"
#include "stddef.h"
#include <stdio.h>
/*
 * dcache_line_size - get the minimum D-cache line size from the CTR register.
 */

asm (" .macro	dcache_line_size, reg, tmp\n"
	"mrs	\tmp, ctr_el0		\n"	// read CTR
	"lsr	\tmp, \tmp, #16     \n"
	"and	\tmp, \tmp, #0xf	\n"	// cache line size encoding
	"mov	\reg, #4			\n"// bytes per word
	"lsl	\reg, \reg, \tmp	\n"	// actual cache line size
	".endm");
/*
 * icache_line_size - get the minimum I-cache line size from the CTR register.
 */
asm (" .macro	icache_line_size, reg, tmp\n"
	"mrs	\tmp, ctr_el0			\n"// read CTR
	"and	\tmp, \tmp, #0xf		\n"// cache line size encoding
	"mov	\reg, #4			    \n"// bytes per word
	"lsl	\reg, \reg, \tmp		\n"// actual cache line size
	".endm");

asm("__flush_dcache_all: \n"
"	dsb	sy				    \n"// ensure ordering with previous memory accesses
"	mrs	x0, clidr_el1		\n"	// read clidr
"	and	x3, x0, #0x7000000\n"	// extract loc from clidr
"	lsr	x3, x3, #23			\n"// left align loc bit field
"	cbz	x3, finished		\n"	// if loc is 0, then no need to clean*/
"	mov	x10, #0				\n"// start clean at cache level 0
"loop1:                     "
"	add	x2, x10, x10, lsr #1 \n"		// work out 3x current cache level
"	lsr	x1, x0, x2			\n" // extract cache type bits from clidr
"	and	x1, x1, #7			\n" // mask of the bits for current cache only
"	cmp	x1, #2				\n" // see what cache we have at this level
//"	b.lt	skip			\n"	// skip if no cache, or just i-cache
"	save_and_disable_irqs x9 \n"		// make CSSELR and CCSIDR access atomic
"	msr	csselr_el1, x10		\n"	// select current cache level in csselr
"	isb					    \n"// isb to sych the new cssr&csidr
"	mrs	x1, ccsidr_el1		\n"	// read the new ccsidr
"	restore_irqs x9         \n"
"	and	x2, x1, #7			\n"// extract the length of the cache lines
"	add	x2, x2, #4			\n"// add 4 (line length offset)
"	mov	x4, #0x3ff          \n"
"	and	x4, x4, x1, lsr #3  \n"	// find maximum number on the way size
"	clz	w5, w4				\n"// find bit position of way size increment
"	mov	x7, #0x7fff         \n"
"	and	x7, x7, x1, lsr #13\n"	// extract max number of the index size
"loop2:"
"	mov	x9, x4				\n" // create working copy of max way size
"loop3:"
"	lsl	x6, x9, x5          \n"
"	orr	x11, x10, x6		\n"	// factor way and cache number into x11
"	lsl	x6, x7, x2          \n"
"	orr	x11, x11, x6		\n"	// factor index number into x11
"	dc	cisw, x11			\n" // clean & invalidate by set/way
"	subs	x9, x9, #1		\n"	// decrement the way
"	b.ge	loop3           \n"
"	subs	x7, x7, #1		\n"	// decrement the index
"	b.ge	loop2           \n"
"skip:"
"	add	x10, x10, #2		\n"	// increment cache number
"	cmp	x3, x10             \n"
"	b.gt	loop1           \n"
"finished:"
"	mov	x10, #0				\n" // swith back to cache level 0
"	msr	csselr_el1, x10		\n"	// select current cache level in csselr
"	dsb	sy                  \n"
"	isb                     \n"
"	ret                     \n"
"");

asm("_flush_cache_all:"
	"mov	x12, lr\n"
	"bl	__flush_dcache_all\n"
	"mov	x0, #0\n"
	"ic	ialluis	\n"			// I+BTB cache invalidate
	"ret	x12\n");

void flush_cache_all(){
    //x0-x7, x9-x12
    asm("BL  _flush_cache_all":::"x0","x1","x2","x3","x4","x5","x6","x7","x9","x10","x11","x12","x30");
    
}
inline size_t log_cache_line_size() {
	size_t tmp;
	__asm volatile("mrs	%[tmp], ctr_el0\n"
	"ubfm		%[tmp], %[tmp], #16, #19\n"	// cache line size encoding
		:[tmp]"=r" (tmp) //output
		:
		: "cc"
		);
	return  tmp + 2;
}


void dcache_flush_s(volatile void * addr, size_t size) {
	size_t ls = 2<<log_cache_line_size();
	/* __asm volatile ("1: mcr p15, 0, r15, c7, c10, 3\n"
			 " bne 1b\n" ::: "cc");*/
	size_t temp = (size_t)addr;
	while (temp < ((size_t)addr + size)) {
		__asm volatile("dc civac , %0\n":: "r" (temp): "memory");
		__asm volatile ("DSB ISH");
		__asm volatile ("ISB");
		temp += ls;
	}
}

void dcache_flush(volatile void * addr) {

	__asm volatile("""dc civac , %0\n":: "r" (addr): "memory");
	__asm volatile ("DSB SY");
	__asm volatile ("ISB");

}


inline size_t cache_size() {
	size_t returned, tmp;
	__asm volatile("mrs	%[tmp], ctr_el0\n"
	    "ubfm		%[tmp], %[tmp], #16, #19\n"	// cache line size encoding
		"mov		%[reg], #4	\n"	// bytes per word
		"lsl		%[reg], %[reg], %[tmp] \n"	// actual cache line size"
		:[tmp]"=r" (tmp), [reg]"=r"(returned) //output
		:
		: "cc"
		);
	return  returned;
}

void dcache_flush_verbose(volatile void * addr, size_t size) {
	size_t cs = cache_size();
	/* __asm volatile ("1: mcr p15, 0, r15, c7, c10, 3\n"
			 " bne 1b\n" ::: "cc");*/
	size_t temp = (size_t)addr;
	while (temp < ((size_t)addr + size)) {
		printf("clearin %lx\n", temp);
		__asm volatile("dc civac , %0\n":: "r" (temp): "memory");
		__asm volatile ("DSB ISH");
		__asm volatile ("ISB");
		temp += cs;
	}
}
void dbg_printf( const char* format, ...);
  void prefetch(void *addr, size_t size) { 
	  dbg_printf("SCTLR=%llx\n",CURR_SCTLR());
	  const char* prfm_end = ((char*)addr) + size;
	  for (char* i = addr; i <prfm_end ; i+=64) {
		__asm volatile("prfm PLDL1KEEP, [%0]\n" ::"r"(i));
	  }
  }