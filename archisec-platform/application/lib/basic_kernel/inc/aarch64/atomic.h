#include <stdint.h>
#include <stdio.h>
#include "aarch64/asm.h"
#include "aarch64/cache.h"
#pragma once
typedef volatile struct mutex_s  {
    volatile char m;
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
#define INIT_MUTEX   { .m = 0,.last_owner = -1 }


#define INIT_EVENT                                                             \
  { .m = INIT_MUTEX, .flag = 0 ,.owned=0}
#define INIT_EVENT_f(v,OWNED) { v.m = CONST_INIT_MUTEX; v.flag = 0 ;v.owned=OWNED;v.owner=GET_CPUID();}

#define INIT_SEMAPHORE(v)                                                            \
  { .m = INIT_MUTEX, .sema = v }
//synchronization primitives should not be used if the MMU and the cache are not enabled
#define LDXRB(reg,addr) {\
if(IS_CACHE_ON()){\
  asm volatile("ldxrb %w[r],[%[ad]]\n":[r]"r="(reg):[ad]"r"(addr):);\
}else{\
  DC_CIVAC(addr);\
  asm volatile("ldrb %w[r],[%[ad]]\n":[r]"r="(reg):[ad]"r"(addr):);\
}\
}
 
#define LDAXRB(reg,addr) {\
if(IS_CACHE_ON()){\
  asm volatile("ldaxrb %w[r],[%[ad]]\n":[r]"=r"(reg):[ad]"r"(addr):);\
}else{\
  DC_CIVAC(addr);\
  asm volatile("ldrb %w[r],[%[ad]]\n":[r]"=r"(reg):[ad]"r"(addr):);\
}\
}

#define LDARB(reg,addr) {\
if(IS_CACHE_ON()){\
  asm volatile("ldxrb %w[r],[%[ad]]\n":[r]"=r"(reg):[ad]"r"(addr):);\
}else{\
  DC_CIVAC(addr);\
  asm volatile("ldrb %w[r],[%[ad]]\n":[r]"=r"(reg):[ad]"r"(addr):);\
}\
}

#define STXRB(reg,addr,failled) {\
if(IS_CACHE_ON()){\
  asm volatile("stxrb w1,%w[r],[%[ad]]\n MOV %w[f],w1":[f]"=r"(failled):[ad]"r"(addr),[r]"r"(reg):"w1");\
}else{\
  asm volatile("strb %w[r],[%[ad]]\n"::[r]"r"(reg),[ad]"r"(addr):);\
  failled=0;\
 DC_CIVAC(addr);\
}\
} 

#define STLXRB(reg,addr,failled) {\
if(IS_CACHE_ON()){\
  asm volatile("stlxrb %w[f],%w[r],[%[ad]]\n":[f]"=&r"(failled):[ad]"r"(addr),[r]"r"(reg):);\
}else{\
  asm volatile("strb %w[r],[%[ad]]\n"::[r]"r"(reg),[ad]"r"(addr):);\
  failled=0;\
 DC_CIVAC(addr);\
}\
}

#define STLRB(reg,addr) {\
if(IS_CACHE_ON()){\
  asm volatile("stlrb %w[r],[%[ad]]\n"::[ad]"r"(addr),[r]"r"(reg):);\
}else{\
  asm volatile("strb %w[r],[%[ad]]\n"::[r]"r"(reg),[ad]"r"(addr):);\
 DC_CIVAC(addr);\
}\
}


void set_event(event_t *e) __attribute__((noinline));
void reset_event(event_t *e) __attribute__((noinline));
void wait_for_event(event_t *e, int auto_reset)__attribute__((noinline));
//semaphore
void set_value(semaphore_t* s,size_t v);
void add_value(semaphore_t* s,size_t v);
void test_value(semaphore_t* s,size_t v);
void get_value(semaphore_t* s,size_t v);

void atomic_set(mutex_t *mutex, void *pointer, void *value, size_t value_size);
void mutex_lock (mutex_t *mutex) __attribute__((noinline));
void mutex_unlock(mutex_t *mutex) __attribute__((noinline));
void noisy_mutex_lock(mutex_t *mutex) __attribute__((noinline));
void noisy_mutex_unlock(mutex_t *mutex) __attribute__((noinline));