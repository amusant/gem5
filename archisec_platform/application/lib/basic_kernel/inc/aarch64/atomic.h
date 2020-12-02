#include <stdint.h>
#include <stdio.h>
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