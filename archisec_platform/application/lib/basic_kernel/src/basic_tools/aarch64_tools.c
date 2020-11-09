

#include <string.h>
#include <stdarg.h>
#include <stdlib.h>
#include "aarch64_tools.h"

#include <stdint.h>

#define min(a,b) ((a>b?:b,a))
#define ARMV8_PMCR_E            (1 << 0) /* Enable all counters */
#define ARMV8_PMCR_P            (1 << 1) /* Reset all counters */
#define ARMV8_PMCR_C            (1 << 2) /* Cycle counter reset */

#define ARMV8_PMUSERENR_EN      (1 << 0) /* EL0 access enable */
#define ARMV8_PMUSERENR_CR      (1 << 2) /* Cycle counter read enable */
#define ARMV8_PMUSERENR_ER      (1 << 3) /* Event counter read enable */
#define ARMV8_PMUSERENR_DP		(1<<5)
#define ARMV8_PMUSERENR_LC		(1<<6)

#define ARMV8_PMCNTENSET_EL0_EN (1 << 31) /* Performance Monitors Count Enable Set register */
#ifndef RAM_START_ADRESS
#define RAM_START_ADRESS 0x80000000
#endif // !RAM_START_ADRESS

mutex_t CONST_INIT_MUTEX = { .m = 0, .owned = 0 ,.last_owner = -1 };
//**********************
//**MMU***
//********************
size_t get_physical_address(void* x) {
	size_t reg;
	__asm("AT S1E2R, %1\n"\
	"MRS %0,PAR_EL1\n"\
	:"=r"(reg):"r"(x));
	return reg&0xFFFFFFFFFF000llu;
}
//*****************************
//MUTEX AND EVENT
//******************************
void mutex_lock(mutex_t* mutex) {
	//__asm volatile ("DC IVAC, %0":: "r"(mutex));
	if (mutex->owned) {
		if (mutex->last_owner == GET_CPUID()) return;
	}
	if (mutex->last_owner == GET_CPUID()) {
		__asm volatile("NOP");
		__asm volatile("NOP");
		__asm volatile("NOP");
	}

	__asm volatile("DSB SY\n ISB\n ":: "r"(mutex));
	while (__atomic_test_and_set(&(mutex->m), __ATOMIC_ACQ_REL)){
		__asm volatile ("DSB SY\n ISB\n ":: "r"(mutex));
		__asm volatile ("wfe\n wfe\n");//WFE make mutex 
		__asm volatile ("DSB SY\n ISB\n ":: "r"(mutex));
	}
	mutex->last_owner = GET_CPUID();
	mutex->owned = 1;
	
	__asm volatile ("DSB SY\n ISB\n ":: "r"(mutex));
}
void mutex_unlock(mutex_t* mutex) {
	__asm volatile ("DSB SY\n ISB\n":: "r"(mutex));
	if (mutex->last_owner == GET_CPUID() && mutex->owned) {
		mutex->m = 0;
		mutex->owned = 0;
		__asm volatile ("DSB SY\n ISB\n ":: "r"(mutex));
		__asm volatile ("SEV");//
	}		
}

void noisy_mutex_lock(mutex_t* mutex) {
	//__asm volatile ("DC IVAC, %0":: "r"(mutex));
	if (mutex->owned) {
		if (mutex->last_owner == GET_CPUID()) return;
	}
	if (mutex->last_owner == GET_CPUID()) {
		__asm volatile("NOP");
		__asm volatile("NOP");
	}

	__asm volatile("DSB SY\n ISB\n ":: "r"(mutex));
	while (__atomic_test_and_set(&(mutex->m), __ATOMIC_ACQ_REL)) {
		__asm volatile ("DSB SY\n ISB\n ":: "r"(mutex));
		
		__asm volatile ("DSB SY\n ISB\n ":: "r"(mutex));
	}
	mutex->last_owner = GET_CPUID();
	mutex->owned = 1;
	
	__asm volatile ("DC CVAC, %0":: "r"(mutex));
	__asm volatile ("DSB SY\n ISB\n ":: "r"(mutex));
}
void noisy_mutex_unlock(mutex_t* mutex) {
	__asm volatile ("DSB SY\n ISB\n":: "r"(mutex));
	if (mutex->last_owner == GET_CPUID() && mutex->owned) {
		mutex->m = 0;
		mutex->owned = 0;
		__asm volatile ("DSB SY\n ISB\n ":: "r"(mutex));
	}	
	__asm volatile ("DC CVAC, %0":: "r"(mutex));
}



void atomic_set(mutex_t* mutex, void* pointer, void* value, size_t value_size) {
	mutex_lock(mutex);
	memcpy(pointer, value, value_size);
	mutex_unlock(mutex);
}

int get_cpuid() {
	uint64_t id;
	__asm volatile("mrs	%0, mpidr_el1": "=r"(id));
	return (id & 0xffffff) | ((id & 0xff00000000) >> 8);
}
void set_event(event_t* e) {
	
	mutex_lock(&e->m);
	e->flag = 1;
	if (e->owned)e->owner=GET_CPUID();
	//__asm volatile ("DC CVAC, %0":: "r"(&e->flag));
	mutex_unlock(&e->m);
};


void reset_event(event_t* e) {
	mutex_lock(&e->m);
	e->flag = 0;
	mutex_unlock(&e->m);
};
void wait_for_event(event_t* e,int auto_reset) {
	mutex_lock(&e->m);
	while (!e->flag) {
		mutex_unlock(&e->m);
		if(e->owned)
			while(e->m.last_owner!=e->owner) __asm volatile("wfe\n wfe\n");
		else
			__asm volatile("wfe\n wfe\n");
       //no need to wake up if no processor touch a mutex

		//__asm volatile ("DC IVAC, %0":: "r"(&e->flag));
		mutex_lock(&e->m);
	}
	if (auto_reset)e->flag = 0;
	//__asm volatile ("DC CIVAC, %0":: "r"(&e->flag ));
	mutex_unlock(&e->m);
};

//***********************
//CACHE FUNCTION
//***********************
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
		printf("clearin %llx\n", temp);
		__asm volatile("dc civac , %0\n":: "r" (temp): "memory");
		__asm volatile ("DSB ISH");
		__asm volatile ("ISB");
		temp += cs;
	}
}

void dcache_flush(volatile void * addr) {

	__asm volatile("""dc civac , %0\n":: "r" (addr): "memory");
	__asm volatile ("DSB SY");
	__asm volatile ("ISB");


}

//*******************
//UART AND PRINTF
//*******************

// The following two functions implement the basis for printf and the UART
// component in gem5.
volatile unsigned char * const UART0DR = (unsigned char *)UART0_BASE;
volatile unsigned char* const UART1DR = (unsigned char*)UART1_BASE;
//mutex_t terminal_m = INIT_MUTEX;
//void bKernel_kernel_lock_terminal(void* ker);
//void bKernel_kernel_unlock_terminal(void* ker);

void gem5_print(volatile unsigned char* UART,const char *s, int n) {
	//bkernel_kernel_lock_terminal();
	naked_gem5_print( UART, s, n);
	//bkernel_kernel_unlock_terminal(RAM_START_ADRESS);
}


void naked_gem5_print(volatile unsigned char* UART, const char* s, int n) {
	int i = 0;
	while (*s != '\0')
	{
		*UART = (unsigned char)(*s);
		s++; i++;

		if (n && i >= n)break;
	}
}

void buffer_printf(char* buffer, size_t n, const char* format, ...) 
{
	va_list args;
	va_start(args, format);
	size_t len =vsnprintf(buffer, n,format , args);
	gem5_print(UART0_BASE,buffer, len);
    va_end(args);
}

void buffer_uart(volatile unsigned char* UART,char* buffer, size_t n, const char* format, ...)
{
	va_list args;
	va_start(args, format);
	size_t len = vsnprintf(buffer, n, format, args);
	gem5_print(UART,buffer, len);
	va_end(args);
}

void buffer_printf_unsafe(char* buffer, size_t n, const char* format, ...)
{
	va_list args;
	va_start(args, format);
	size_t len = vsnprintf(buffer, n, format, args);
	naked_gem5_print(UART0_BASE,buffer, len);
	va_end(args);
}

void buffer_uart_unsafe(volatile unsigned char* UART, char* buffer, size_t n, const char* format, ...)
{
	va_list args;
	va_start(args, format);
	size_t len = vsnprintf(buffer, n, format, args);
	naked_gem5_print(UART, buffer, len);
	va_end(args);
}

mutex_t m_printf_thsafe;
int printf_thread_safe(const char* s,...){
	va_list args;
	va_start(args, s);
	mutex_lock(&m_printf_thsafe);
	int len =vprintf(s, args);
	mutex_unlock(&m_printf_thsafe);
    va_end(args);

	return len;
}
int buffer_printf_thread_safe(char* buffer, size_t n, const char* format, ...) {
	va_list args;
	va_start(args, format);
	mutex_lock(&m_printf_thsafe);
	size_t len =vsnprintf(buffer, n,format , args);
	gem5_print(UART0_BASE,buffer, len);
	mutex_unlock(&m_printf_thsafe);
    va_end(args);

	return len;
}

//timer function
uint64_t arm_v8_get_timing(void)
{
	__asm volatile("ISB\n DSB SY");
	uint64_t result = 0;
	#ifdef USE_SYSTEM_COUNTER
        __asm volatile("MRS %0, CNTPCT_EL0" : "=r"(result));
	#else 
		__asm volatile("MRS %0, PMCCNTR_EL0" : "=r"(result));
	#endif // 

	__asm volatile("ISB\n DSB SY");
	return result;
}
uint64_t get_system_counter(void)
{
	__asm volatile("ISB\n DSB SY");
	uint64_t result = 0;
    __asm volatile("MRS %0, CNTPCT_EL0" : "=r"(result));
	__asm volatile("ISB\n DSB SY");
	return result;
}



void arm_v8_timing_init(void)
{
	uint32_t value = 0;
		/* Enable cycle counter register */
	__asm volatile("MRS %0, PMCNTENSET_EL0" : "=r" (value));
	value |= ARMV8_PMCNTENSET_EL0_EN;
	__asm volatile("MSR PMCNTENSET_EL0, %0" : : "r" (value));

	__asm volatile("MRS %0, PMCNTENCLR_EL0" : "=r" (value));
	value = 0;
	__asm volatile("MSR PMCNTENCLR_EL0, %0" : : "r" (value));



	/* Enable Performance Counter */
	__asm volatile("MRS %0, PMCR_EL0" : "=r" (value));
	value |= ARMV8_PMCR_E; /* Enable */
	value |= ARMV8_PMCR_C; /* Cycle counter reset */
	value |= ARMV8_PMCR_P; /* Reset all counters */
	value |= ARMV8_PMUSERENR_LC;
	__asm volatile("MSR PMCR_EL0, %0" : : "r" (value));
    
	OR_SREG(PMUSERENR_EL0, 0x7);


    return;
}





void arm_v8_reset_timing(void)
{
	uint32_t value = 0;
	__asm volatile("MRS %0, PMCR_EL0" : "=r" (value));
	value |= ARMV8_PMCR_C; /* Cycle counter reset */
	__asm volatile("MSR PMCR_EL0, %0" : : "r" (value));
}

void arm_v8_timing_terminate()
{

	uint32_t value = 0;
	uint32_t mask = 0;

	/* Disable Performance Counter */
	__asm volatile("MRS %0, PMCR_EL0" : "=r" (value));
	mask = 0;
	mask |= ARMV8_PMCR_E; /* Enable */
	mask |= ARMV8_PMCR_C; /* Cycle counter reset */
	mask |= ARMV8_PMCR_P; /* Reset all counters */
	mask &=~(1<<5);
	__asm volatile("MSR PMCR_EL0, %0" : : "r" (value & ~mask));

	/* Disable cycle counter register */
	__asm volatile("MRS %0, PMCNTENSET_EL0" : "=r" (value));
	mask = 0;
	mask |= ARMV8_PMCNTENSET_EL0_EN;
	__asm volatile("MSR PMCNTENSET_EL0, %0" : : "r" (value & ~mask));
}
void print_time_counter() {
	uint64_t t1;
	t1 = arm_v8_get_timing();
	printf("time=%lu\n", t1);
}
uint64_t get_time_counter() {
	uint64_t t1;
	t1 = arm_v8_get_timing();
	return t1;
}
void mysleep(uint64_t dt) {
	const uint64_t end = arm_v8_get_timing() + dt;
	while (arm_v8_get_timing() < end);
}

void print_duration(void(*fun)(void*), void* param) {
	uint64_t t1, t2;
	t1 = arm_v8_get_timing();
	fun(param);
	t2 = arm_v8_get_timing();
	printf("duration=%lli\n", t2 - t1);
}


uint64_t get_duration(void(*fun)(void*), void* param) {
	uint64_t t1, t2;
	t1 = arm_v8_get_timing();
	fun(param);
	t2 = arm_v8_get_timing();
	return t2 - t1;
}

uint64_t time_access(void* address) {
	uint64_t t1, t2;
	t1 = arm_v8_get_timing();
	__asm volatile(" LDR x0,[%[addr]] "::[addr]"r"(address):"x0");
	t2 = arm_v8_get_timing();
	return t2 - t1;
}

void sleep_syscounter(size_t t) {
	size_t start, end;
	__asm volatile("MRS %0, CNTPCT_EL0" : "=r"(start));
	end = start + t;
	__asm volatile("MRS %0, CNTPCT_EL0" : "=r"(t));
	while (t < end)__asm volatile("MRS %0, CNTPCT_EL0" : "=r"(t));
	return;
}

uint64_t fast_time_access(volatile void* address) {
	uint64_t t1, t2;
	
	__asm volatile("MRS %0, PMCCNTR_EL0" : "=r"(t1));
	__asm volatile("DSB SY");
	__asm volatile("ISB");
	__asm volatile(" LDR x0,[%[addr]] "::[addr]"r"(address):"x0");
	__asm volatile("ISB");
	__asm volatile("DSB SY");
	__asm volatile("MRS %0, PMCCNTR_EL0" : "=r"(t2));
	return t2 - t1;
}



 void fast_dcache_flush(volatile void * addr) {
	__asm volatile(""
	"dc civac , %0\n"
		:
	: "r" (addr)//input
		: "memory"//clobbers
		);
}
  void fast_icache_flush(volatile void * addr) {
	__asm volatile(""
	"ic ivau , %0\n"
		:
	: "r" (addr)//input
		: "memory"//clobbers
		);
}
  void prefetch(void *addr, size_t size) { 
	  const char* prfm_end = ((char*)addr) + size;
	  for (char* i = addr; i <prfm_end ; i+=64) {
		__asm volatile("prfm PLDL1KEEP, [%0]\n" ::"r"(i));
	  }
	
  }

 uint64_t cache_timing_pre_flush(volatile void* address) {
	uint64_t t1, t2;
	
	__asm volatile("dc civac , %0\n" ::"r"(address));
	__asm volatile("MRS %0, PMCCNTR_EL0" : "=r"(t1));
	__asm volatile("DSB SY");
	__asm volatile(" LDR x0,[%[addr]] "::[addr]"r"(address):"x0");
	__asm volatile("DSB SY");
	__asm volatile("MRS %0, PMCCNTR_EL0" : "=r"(t2));
	return t2 - t1;
}

void method_to_delimit_data_output() { 
	__asm volatile("nop");
	return; 
}
/*
uint64_t cache_timing(volatile void* address) {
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
*/