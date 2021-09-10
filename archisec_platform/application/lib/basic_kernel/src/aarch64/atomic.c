#include "common_def.h"
#include "aarch64/registers.h"
#include "aarch64/atomic.h"
#include "aarch64/tools.h"

#include <string.h>

BOOL _test_and_set(volatile char* ptr){
	uchar tmp,failled;
	uchar one=0xffu;
	__asm volatile("DSB SY\n ISB\n");
	LDARB(tmp,ptr);
	__asm volatile("DSB SY\n ISB\n");
	STXRB(one,ptr,failled);
	
	__asm volatile("DSB SY\n ISB\n");
	return tmp!=0;
	//return __atomic_test_and_set(ptr __ATOMIC_ACQ_REL);
} 
//return TRUE if succeeded
BOOL char_atomic_set(volatile char* ptr,unsigned char value){
	uchar tmp,failled=0;
	__asm volatile("DSB SY\n ISB\n");
	do{
		STLRB(value,ptr);
	}while(failled);
	DC_CIVAC(ptr);
	//*ptr=value;
	__asm volatile("DSB SY\n ISB\n");
	return failled!=0;
	//return __atomic_test_and_set(ptr __ATOMIC_ACQ_REL);
} 
//*****************************
//MUTEX AND EVENT
//******************************




mutex_t CONST_INIT_MUTEX = { .m = 0 ,.last_owner = -1 };
void quiet_mutex_lock(mutex_t* mutex) {
	//DC_CIVAC(&mutex->m);
	__asm volatile("DSB SY\n ISB\n ":: "r"(mutex));
	if (mutex->m) {
		if (mutex->last_owner == GET_CPUID()) return;
	}
	while (_test_and_set(&mutex->m)){
		__asm volatile ("wfe\n wfe\n");//WFE make mutex 
		if(mutex->last_owner == GET_CPUID())break;
	}
	mutex->last_owner = GET_CPUID();
	__asm volatile ("DSB SY\n ISB\n ":: "r"(&mutex->m));
}
void quiet_mutex_unlock(mutex_t* mutex) {
	__asm volatile ("DSB SY\n ISB\n":: "r"(mutex));
	if (mutex->last_owner == GET_CPUID() && mutex->m) {
		char_atomic_set(&mutex->m,0);
		__asm volatile ("SEV");//
	}
	
	//__asm volatile ("DC CIVAC, %0":: "r"());
	__asm volatile ("DSB SY\n ISB\n":: "r"(mutex));
}

void noisy_mutex_lock(mutex_t* mutex) {
	__asm volatile ("DSB SY\n ISB\n ":: "r"(mutex));
	//DC_CIVAC(&mutex->m);
	if (mutex->m) {
		if (mutex->last_owner == GET_CPUID()) return;
	}
	while (_test_and_set(&mutex->m)){
		if(mutex->last_owner == GET_CPUID())break;
	}
	
	mutex->last_owner = GET_CPUID();
	__asm volatile ("DSB SY\n ISB\n ":: "r"(mutex));
}
void noisy_mutex_unlock(mutex_t* mutex) {
	__asm volatile ("DSB SY\n ISB\n":: "r"(mutex->m));
	if (mutex->last_owner == GET_CPUID() && mutex->m) {
		char_atomic_set(&mutex->m,0);
	}
	
	__asm volatile ("DSB SY\n ISB\n":: "r"(mutex));
}

void mutex_lock(mutex_t* mutex) {
	return quiet_mutex_lock(mutex);
}

void mutex_unlock(mutex_t* mutex) {
	return quiet_mutex_unlock(mutex);
}


void atomic_set(mutex_t* mutex, void* pointer, void* value, size_t value_size) {
	mutex_lock(mutex);
	memcpy(pointer, value, value_size);
	mutex_unlock(mutex);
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