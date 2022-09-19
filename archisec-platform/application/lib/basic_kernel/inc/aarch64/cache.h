#pragma once
#include "aarch64/asm.h"
#include "aarch64/registers.h"
#include "aarch64/kernel_macro.h"

/*
 *	__flush_dcache_all()
 *
 *	Flush the whole D-cache.
 *
 *	Corrupted registers: x0-x7, x9-x11
 */
void __flush_dcache_all();
/*
 *	flush_cache_all()
 *
 *	Flush the entire cache system.  The data cache flush is now achieved
 *	using atomic clean / invalidates working outwards from L1 cache. This
 *	is done using Set/Way based cache maintainance instructions.  The
 *	instruction cache can still be invalidated back to the point of
 *	unification in a single instruction.
 */
void flush_cache_all();

#define IS_CACHE_ON() ((CURR_SCTLR()& 0x5) == 0x5)

#define DC_CIVAC(ptr)  __asm volatile("DSB SY\n ISB");\
    __asm volatile("DC CIVAC, %0":: "r"(ptr));\
    __asm volatile("DSB SY\n ISB");
