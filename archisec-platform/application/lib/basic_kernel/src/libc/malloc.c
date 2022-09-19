#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include "kernel/wrapper.h"
#include <stdarg.h>
#include "aarch64/registers.h"


void * malloc(size_t size) {
	if (size == 0)return NULL;
	//uart_puts("malloc\n");
	bKernel_t* ker = KERNEL_TPIDR();
	register bThread_t* t = bKernel_thread_by_id(ker, GET_CPUID());
	if (t != BAD_ADDR) {
		if (PHY_(t,heap_ptr) != BAD_ADDR){
			if (PHY_(t,alloc_head) == BAD_ADDR) {
				void* ret= bThread_build_alloc_table(t,PHY_(t,stack_ptr)- PHY_(t,heap_ptr)-0x100);
				if (ret == BAD_ADDR)return NULL;//malloc error
			}
			void* ret = bAlloc_alloc(PHY_(t,alloc_head), size);
			return (ret == BAD_ADDR) ? NULL : ret;
		}
		
	}
	return NULL;
}
/*
void* _malloc_r(struct _reent *r , size_t s){
	return malloc(s);
}
*/

void * realloc(void *ptr, size_t size) {
	if (size == 0)return NULL;
	bKernel_t* ker = KERNEL_TPIDR();;
	register bThread_t* t = bKernel_thread_by_id(ker, GET_CPUID());
	if (t != BAD_ADDR) {
		if (PHY_(t,heap_ptr) != BAD_ADDR) {
			if (PHY_(t,alloc_head) != BAD_ADDR) {
				void* ret = bAlloc_realloc(PHY_(t,alloc_head) ,ptr, size);
				return ret;
			}
		}
	}
	return BAD_ADDR;
}

void * calloc(size_t nmemb, size_t size) {
	bKernel_t* ker = KERNEL_TPIDR();
	register bThread_t* t = bKernel_thread_by_id(ker, GET_CPUID());
	if (t != BAD_ADDR) {
		if (PHY_(t,heap_ptr) != BAD_ADDR) {
			if (PHY_(t,alloc_head)  != BAD_ADDR) {
				void* ret = bAlloc_alloc(PHY_(t,alloc_head) , nmemb*size);
				if (ret == BAD_ADDR)return NULL;
				memset(ret, 0, size);
				return ret;
			}
		}
	}
	return BAD_ADDR;
}

void  free(void* ptr) {
	bKernel_t* ker = KERNEL_TPIDR();
	register bThread_t* t = bKernel_thread_by_id(ker, GET_CPUID());
	if (t != BAD_ADDR) {
		if (PHY_(t,heap_ptr) != BAD_ADDR) {
			if (PHY_(t,alloc_head)  != BAD_ADDR) {
				bAlloc_free(PHY_(t,alloc_head) , ptr);
			}
		}
	}
}