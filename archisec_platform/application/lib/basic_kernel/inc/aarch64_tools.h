

//#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#ifndef ARM_TOOLS_H
#define ARM_TOOLS_H

#define str1(x) #x
#define str(x) str1(x)

//#ifdef ONLY_THREAD_SAFE_PRINTF
//#define printf printf_thread_safe
//#define buffer_printf buffer_printf_thread_safe
//#endif // ONLY_THREAD_SAFE_PRINTF
#ifndef UART0_BASE
#define UART0_BASE 0x1c090000
#endif // !UART1_BASE

#ifndef UART1_BASE
#define UART1_BASE 0x1c0a0000
#endif // !UART1_BASE

#ifndef UART3_BASE
#define UART2_BASE 0x1c090000
#endif // !UART1_BASE

#ifndef UART3_BASE
#define UART3_BASE 0x1c0a0000
#endif // !UART1_BASE


// register macro

#ifndef __INTELLISENSE__ 

#define LD_SYM(sym)                                                            \
  ({                                                                           \
    register void *tmp;                                                        \
    __asm volatile("LDR %0, =" str(sym) : "=r"(tmp));                          \
    tmp;                                                                       \
  })

#define OR_SREG(RX, M)                                                         \
  {                                                                            \
    register uint64_t tmp=0;                                                     \
    __asm volatile("MRS %0, " str(RX) : "=r"(tmp));                            \
    tmp |= M;                                                                  \
    __asm volatile("MSR " str(RX) ", %0" : : "r"(tmp));                        \
  }
#define AND_SREG(RX, M)                                                        \
  {                                                                            \
    register uint64_t tmp=0;                                                     \
    __asm volatile("MRS %0, " str(RX) : "=r"(tmp));                            \
    tmp &= M;                                                                  \
    __asm volatile("MSR " str(RX) ", %0" : : "r"(tmp));                        \
  }
#define SET_SREG(RX, v)                                                        \
  {                                                                            \
    register uint64_t tmp=0;                                                     \
    tmp = v;                                                                   \
    __asm("MSR " str(RX) ", %0" : : "r"(tmp));                                 \
  }
#define SET_SREG_symbol(RX, sym)                                               \
  {                                                                            \
    register uint64_t tmp=0;                                                     \
    __asm volatile("LDR %0,=" str(sym) "\nMSR " str(RX) ", %0" : : "r"(tmp));  \
  }
#define SET_REG(RX, v)                                                         \
  {                                                                            \
    register uint64_t tmp=0;                                                     \
    tmp = v;                                                                   \
    __asm volatile("MOV " str(RX) ", %0" : : "r"(tmp));                        \
  }
#define PRINT_SREG(RX)                                                         \
  {                                                                            \
    register uint64_t tmp=0;                                                     \
    __asm volatile("MRS %0, " str(RX) : "=r"(tmp));                            \
    printf(str(RX) "=%llx\n", tmp);                                            \
  }
#define PRINT_REG(RX)                                                          \
  {                                                                            \
    register uint64_t tmp=0;                                                     \
    __asm volatile("MOV %0, " str(RX) : "=r"(tmp));                            \
    printf(str(RX) "=%llx\n", tmp);                                            \
  }
#define PRINT_XREG(add, name)                                                  \
  {                                                                            \
    register uint32_t tmp;                                                     \
    tmp = *((uint32_t *)add);                                                  \
    printf(str(name) "=%llx\n", tmp);                                          \
  }
#define GET_SREG(RX)                                                           \
  ({                                                                           \
    register uint64_t tmp=0;                                                     \
    __asm volatile("MRS %0, " str(RX) : "=r"(tmp));                            \
    tmp;                                                                       \
  })

#define BPRINT_SREG(buffer, b_size, RX)                                        \
  {                                                                            \
    register uint64_t tmp=0;                                                      \
    __asm volatile("MRS %0, " str(RX) : "=r"(tmp));                            \
    buffer_printf(buffer, b_size, str(RX) "=%llx\n", tmp);                     \
  }
#define BPRINT_REG(buffer, b_size, RX)                                         \
  {                                                                            \
    register uint64_t tmp=0;                                                     \
    __asm volatile("MOV %0, " str(RX) : "=r"(tmp));                            \
    buffer_printf(buffer, b_size, str(RX) "=%llx\n", tmp);                     \
  }
#define BPRINT_XREG(buffer, add, name)                                         \
  {                                                                            \
    register uint32_t tmp=0;                                                     \
    tmp = *((uint32_t *)add);                                                  \
    printf(str(name) "=%llx\n", tmp);                                          \
  }

#define SET_SP_REG(EL,v){ __asm("MSR SP_EL" str(EL) ", %0" : : "r"(v));}
#define SET_SP(sp) { __asm volatile("MOV SP, %0" : : "r"(sp));}                                                       \
  

#define GET_PSTATE(reg_out,reg_tmp) ({ \
	register uint64_t tmp __asm(str(reg_tmp));\
	register uint64_t out __asm(str(reg_out));\
	__asm volatile("mrs %0, NZCV" : "=r"(tmp));/*i just want to be able to use orr*/ \
	out|=tmp;\
	__asm volatile("mrs %0, DAIF" : "=r"(tmp));\
	out|=tmp;\
	__asm volatile("mrs %0, CurrentEL" : "=r"(tmp));\
	out|=tmp;\
	__asm volatile("mrs %0, SPSel" : "=r"(tmp)); \
	out|=tmp;\
	/*__asm volatile("mrs %0, PAN" : "=r"(tmp)); \
	out|=tmp;\
	__asm volatile("mrs %0, UAO" : "=r"(tmp));\
	out|=tmp;\
	__asm volatile("mrs %0, DIT" : "=r"(tmp)); \
	out|=tmp;\
	__asm volatile("mrs %0, TCO" : "=r"(tmp)); \
	out|=tmp;\
	__asm volatile("mrs %0, SSBS" : "=r"(tmp)); \
	out|=tmp;*/\
tmp;})

#define REGISTER_DEFINITION_MACRO  \
register size_t curr_sp __asm("sp");  \
register size_t x0	__asm("x0");      \
register size_t x1	__asm("x1");      \
register size_t x2	__asm("x2");      \
register size_t x3	__asm("x3");      \
register size_t x4	__asm("x4");      \
register size_t x5	__asm("x5");      \
register size_t x6	__asm("x6");      \
register size_t x7	__asm("x7");      \
register size_t x8	__asm("x8");      \
register size_t x9	__asm("x9");      \
register size_t x10	__asm("x10");     \
register size_t x11 __asm("x11");     \
register size_t x12 __asm("x12");     \
register size_t x13 __asm("x13");     \
register size_t x14 __asm("x14");     \
register size_t x15 __asm("x15");     \
register size_t x16 __asm("x16");     \
register size_t x17 __asm("x17");     \
register size_t x18 __asm("x18");     \
register size_t x19 __asm("x19");     \
register size_t x20 __asm("x20");     \
register size_t x21 __asm("x21");     \
register size_t x22 __asm("x22");     \
register size_t x23 __asm("x23");     \
register size_t x24 __asm("x24");     \
register size_t x25 __asm("x25");     \
register size_t x26 __asm("x26");     \
register size_t x27 __asm("x27");     \
register size_t x28 __asm("x28");     \
register size_t x29 __asm("x29");     \
register size_t x30 __asm("x30");     


// pseudo OS function
#define ATOMIC_CALL(mutex, f, ...)                                             \
  {                                                                            \
    mutex_lock(&mutex);                                                        \
    f(__VA_ARGS__);                                                            \
    ;                                                                          \
    mutex_unlock(&mutex);                                                      \
  }
#define GET_CPUID()                                                     \
  ({                                                                           \
    register uint64_t id;                                                      \
    __asm volatile("mrs %0, mpidr_el1" : "=r"(id));                            \
    id & 0xff00ffffff;                                                         \
  })
//#define GET_CPUID() GET_CPUID_intern() 

#define GET_EL()                                                               \
  ({                                                                           \
    register uint64_t tmp;                                                     \
    __asm volatile("MRS %0, CurrentEL" : "=r"(tmp));                           \
    tmp = (tmp >> 2) & 0x3;                                                    \
    tmp;                                                                       \
  })
#else
#define LD_SYM(sym)   ;;
#define OR_SREG(RX, M) ;;
#define  AND_SREG(RX, M)  ;;
#define SET_SREG(RX, v)  ;;
#define SET_SREG_symbol(RX, sym)  ;;
#define SET_REG(RX, v)  ;;
#define PRINT_SREG(RX)  ;;
#define PRINT_REG(RX) ;;
#define PRINT_XREG(add, name) ;;
#define GET_SREG(RX)  0LL
#define BPRINT_XREG(buffer, add, name) ;;
#define BPRINT_SREG(buffer, b_size, RX) ;;
#define BPRINT_REG(buffer, b_size, RX);;
#define GET_PSTATE(reg_out,reg_tmp) 0LL
#define ATOMIC_CALL(mutex, f, ...) ;;
#define GET_CPUID()   0LL
#define SET_SP(sp) ;;
#define SET_SP_REG(EL,v) ;;
#define GET_EL() 0LL
#define REGISTER_DEFINITION_MACRO \
 size_t curr_sp ;  \
 size_t x0	;     \
 size_t x1	;     \
 size_t x2	;     \
 size_t x3	;     \
 size_t x4	;     \
 size_t x5	;     \
 size_t x6	;     \
 size_t x7	;     \
 size_t x8	;     \
 size_t x9	;     \
 size_t x10	;     \
 size_t x11 ;     \
 size_t x12 ;     \
 size_t x13 ;     \
 size_t x14 ;     \
 size_t x15 ;     \
 size_t x16 ;     \
 size_t x17 ;     \
 size_t x18 ;     \
 size_t x19 ;     \
 size_t x20 ;     \
 size_t x21 ;     \
 size_t x22 ;     \
 size_t x23 ;     \
 size_t x24 ;     \
 size_t x25 ;     \
 size_t x26 ;     \
 size_t x27 ;     \
 size_t x28 ;     \
 size_t x29 ;     \
 size_t x30 ;
#endif  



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
     RW : 1,//32bit mode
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

typedef enum EL_E {
    ELt0=0x1,//EL0: inclusive EL type (when you want to specify more than one EL)
    ELt1=0x2,//EL1: inclusive EL type (when you want to specify more than one EL)
    ELt2=0x4,//EL2: inclusive EL type (when you want to specify more than one EL)
    ELt3=0x8//EL3: inclusive EL type (when you want to specify more than one EL)
} EL_t;//inclusive EL type (when you want to specify more than one EL)

typedef union pstate_u pstate_t;
#define ZERO_PSTATE {.raw=0llU}

typedef volatile struct mutex_s  {
    volatile char m;
    volatile char owned;
    volatile uint64_t last_owner;
} mutex_t;


typedef struct {
  mutex_t m;
  char flag;
  char owned;
  volatile uint64_t owner;
} event_t;

typedef struct {
  mutex_t m;
  size_t sema;
} semaphore_t;

extern mutex_t CONST_INIT_MUTEX;
#define INIT_MUTEX   { .m = 0, .owned = 0 ,.last_owner = -1 }


#define INIT_EVENT                                                             \
  { .m = INIT_MUTEX, .flag = 0 ,.owned=0}
#define INIT_EVENT_f(v,OWNED) { v.m = CONST_INIT_MUTEX; v.flag = 0 ;v.owned=OWNED;v.owner=GET_CPUID();}

#define INIT_SEMAPHORE(v)                                                            \
  { .m = INIT_MUTEX, .sema = v }
//MMU
size_t get_physical_address(void* x);
//event
void set_event(event_t *e);
void reset_event(event_t *e);
void wait_for_event(event_t *e, int auto_reset);
//semaphore
void set_value(semaphore_t* s,size_t v);
void add_value(semaphore_t* s,size_t v);
void test_value(semaphore_t* s,size_t v);
void get_value(semaphore_t* s,size_t v);

void atomic_set(mutex_t *mutex, void *pointer, void *value, size_t value_size);
void mutex_lock(mutex_t *mutex);
void mutex_unlock(mutex_t *mutex);
void noisy_mutex_lock(mutex_t *mutex);
void noisy_mutex_unlock(mutex_t *mutex);


void buffer_printf(char *buffer, size_t n, const char *format, ...);
void buffer_printf_unsafe(char* buffer, size_t n, const char* format, ...);
void gem5_print(volatile unsigned char* UART,const char *s, int n);
void naked_gem5_print(volatile unsigned char* UART, const char* s, int n);
void buffer_uart(volatile unsigned char* UART, char* buffer, size_t n, const char* format, ...);
void buffer_uart_unsafe(volatile unsigned char* UART, char* buffer, size_t n, const char* format, ...);
int printf_thread_safe(const char* s,...);
int get_cpuid();
void method_to_delimit_data_output();

// CACHE
size_t log_cache_line_size(void);
size_t cache_size(void);
void dcache_flush_verbose(volatile void *addr, size_t size);
void dcache_flush(volatile void *addr);
void fast_dcache_flush(volatile void *addr);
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
uint64_t time_access(void *address);
uint64_t fast_time_access(volatile void *addr);
// extern inline uint64_t cache_timing(volatile void *addr);
extern uint64_t cache_timing_pre_flush(volatile void *address);

// inlined

//uint64_t cache_timing(volatile void* address);

inline uint64_t cache_timing(volatile void *address) {
  uint64_t t1, t2;
  register uint64_t reg_1;
  __asm volatile("DSB SY");
  __asm volatile("MRS %0, PMCCNTR_EL0" : "=r"(t1));
  __asm volatile("DSB SY");
  __asm volatile(" LDR %[reg],[%[addr]] "
                 : [reg] "=r"(reg_1)
                 : [addr] "r"(address));
  __asm volatile("DSB SY");
  __asm volatile("MRS %0, PMCCNTR_EL0" : "=r"(t2));
  __asm volatile("DC IVAC, %0" ::"r"(address));
  return t2 - t1;
}

#endif // !ARM_TOOLS_H