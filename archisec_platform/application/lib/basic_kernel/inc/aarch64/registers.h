//ASM macro

#define str1(x) #x
#define str(x) str1(x)
#include <stdint.h>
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
    tmp = (uint64_t)v;                                                                   \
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

  #define GET_REG(RX)                                                           \
  ({                                                                           \
    register uint64_t tmp=0;                                                     \
    __asm volatile("MOV %0, " str(RX) : "=r"(tmp));                            \
    tmp;                                                                       \
  })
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
#define GET_REG(RX) 0LL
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