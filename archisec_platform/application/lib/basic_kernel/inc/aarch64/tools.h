

//#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include "aarch64/registers.h"


#ifndef ARM_TOOLS_H
#define ARM_TOOLS_H



//#ifdef ONLY_THREAD_SAFE_PRINTF
//#define printf printf_thread_safe
//#define buffer_printf buffer_printf_thread_safe
//#endif // ONLY_THREAD_SAFE_PRINTF
#ifndef UART0_BASE
#define UART0_BASE 0x1c090000
#endif // !UART1_BASE





#define ONE_CACHE_LINE_OF_NOP                                                  \
  __asm volatile(".align 6" ::: "memory");                                     \
  __asm volatile("nop" ::: "memory");                                          \
  __asm volatile("nop" ::: "memory");                                          \
  __asm volatile("nop" ::: "memory");                                          \
  __asm volatile("nop" ::: "memory");                                          \
  __asm volatile("nop" ::: "memory");                                          \
  __asm volatile("nop" ::: "memory");                                          \
  __asm volatile("nop" ::: "memory");                                          \
  __asm volatile("nop" ::: "memory");                                          \
  __asm volatile(".align 6" ::: "memory");
#define ONE_CACHE_LINE_OF_NOP_sym(sym)                                         \
  __asm volatile(".align 6" ::: "memory");                                     \
  __asm volatile("nop" ::: "memory");                                          \
  __asm volatile(str(sym) ":nop" ::: "memory");                                \
  __asm volatile("nop" ::: "memory");                                          \
  __asm volatile(".align 6" ::: "memory");

/*#define EXECEPTION_TABLE_AARCH64(EL0, ELX, LOWER_EL64, LOWER_EL32) \
EXECPTION_TABLE1(EL0)\//0x000
EXECPTION_TABLE1(ELX) \ //0x200
EXECPTION_TABLE1(LOWER_EL64) \ //0x400
EXECPTION_TABLE1(LOWER_EL32)*/

typedef struct pstate_info_S {
    unsigned char SPSel : 1,
     : 1,
     CurrentEL : 2,
     RW : 1,//32bit mode (0=> 32, 1=>64)
      : 1,
     F : 1,
     I : 1,
     A : 1,
     D : 1,
     BTYPE : 2,
     SSBS : 1,
      : 7,
     IL:  1,
     SS : 1,
     PAN : 1,
     UAO : 1,
     DIT : 1,
     TCO : 1,
      : 2,
     V : 1,
     C : 1,
     Z : 1,
     N : 1;

} pstate_info_t;

union pstate_u {
    pstate_info_t info;
    size_t raw;
};
typedef union pstate_u pstate_t;

/* Exception Syndrome Register,*/
typedef struct esr_info_S{
  uint32_t iss : 25;//Syndrome information
  uint8_t il : 1;//Instruction Length
  uint16_t ec :6;//Exception Class
} esr_info_t;
union esr_u {
    esr_info_t info;
    size_t raw;
};
typedef union esr_u esr_t;

typedef enum EL_E {
    ELt0=0x1,//EL0: inclusive EL type (when you want to specify more than one EL)
    ELt1=0x2,//EL1: inclusive EL type (when you want to specify more than one EL)
    ELt2=0x4,//EL2: inclusive EL type (when you want to specify more than one EL)
    ELt3=0x8//EL3: inclusive EL type (when you want to specify more than one EL)
} EL_t;//inclusive EL type (when you want to specify more than one EL)


#define ZERO_PSTATE {.raw=0llU}


//MMU
size_t get_physical_address(void* x);
//event
void gem5_print(volatile unsigned char* UART,const char *s, int n);
void naked_gem5_print(volatile unsigned char* UART, const char* s, int n);

/*
void buffer_printf(char *buffer, size_t n, const char *format, ...);
void buffer_printf_unsafe(char* buffer, size_t n, const char* format, ...);

void buffer_uart(volatile unsigned char* UART, char* buffer, size_t n, const char* format, ...);
void buffer_uart_unsafe(volatile unsigned char* UART, char* buffer, size_t n, const char* format, ...);
*/
int printf_thread_safe(const char* s,...);
int get_cpuid();
void method_to_delimit_data_output();

// CACHE
size_t log_cache_line_size(void);
size_t cache_size(void);
void dcache_flush_verbose(volatile void *addr, size_t size);
void dcache_flush(volatile void *addr);
void fast_dcache_flush(volatile void *addr);
void dcache_flush_s(volatile void * addr, size_t size);
void fast_icache_flush(volatile void *addr);

void prefetch(void *addr, size_t size);

 // TIME
extern uint64_t arm_v8_get_timing(void);
extern void arm_v8_timing_init(void);
extern void arm_v8_timing_terminate(void);
extern void arm_v8_reset_timing(void);
uint64_t get_system_counter(void);

void sleep_syscounter(size_t t);

void print_time_counter(void);
uint64_t get_time_counter(void);
void print_duration(void (*fun)(void *), void *param);
uint64_t get_duration(void (*fun)(void *), void *param);
uint64_t time_access(volatile void *address);
uint64_t fast_time_access(volatile void *addr);
// extern inline uint64_t cache_timing(volatile void *addr);
extern uint64_t cache_timing_pre_flush(volatile void *address);

// inlined

//uint64_t cache_timing(volatile void* address);

inline uint64_t cache_timing(volatile void *address) {
  uint64_t t1, t2;
  register uint64_t reg_1;
  __asm volatile("MSR CSSELR_EL1,%0"::"r"(0x2));
  __asm volatile("DSB SY\n ISB");
  __asm volatile("MRS %0, PMCCNTR_EL0" : "=r"(t1));
  __asm volatile("DSB SY \n ISB");
  __asm volatile(" LDR %[reg],[%[addr]] "
                 : [reg] "=r"(reg_1)
                 : [addr] "r"(address));
  __asm volatile("DSB SY \n ISB");
  __asm volatile("MRS %0, PMCCNTR_EL0" : "=r"(t2));
  __asm volatile("DC CIVAC, %0" :: "r"(address));
  __asm volatile("IC IVAU, %0" :: "r"(address));
  __asm volatile("DSB SY\n ISB");
  return t2 - t1;
}

#endif // !ARM_TOOLS_H