#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include "kernel/wrapper.h"
#include <stdarg.h>

int _write( int file, char * ptr, int len)
{
	//r = r;
	file = file;
	ptr = ptr;
	bKernel_t* ker = KERNEL_TPIDR();
	//dbg_printf("write at %i\n",file);
	bKernel_uart_write(ker,file,ptr,len);
	//gem5_print((volatile unsigned char*)UART0_BASE,ptr, len);
	
	return len;
}

int printf(const char * format, ...){
	bKernel_t* ker = KERNEL_TPIDR();
	va_list args;
	//bKernel_printf(ker,"cpu%i:printf:%s\n",get_cpuid(),format);
	va_start(args, format);
	bKernel_lock_terminal(ker);
	int len =vprintf(format, args);
	fflush(0);
	bKernel_unlock_terminal(ker);
	return len;
}


int _read( int file, char * ptr, int len)
{
	//r = r;
	file = file;
	ptr = ptr;
	len = len;

	errno = EINVAL;
	return -1;
}

int _lseek( int file, int ptr, int dir)
{
	//r = r;
	file = file;
	ptr = ptr;
	dir = dir;

	return 0;
}

// The following two functions implement the basis for printf and the UART
// component in gem5.




int _close( int file)
{
	return 0;
}


register char * stack_ptr __asm ("sp");

static char*  heap_ptr= (char*)0x00000000;

void define_heap_ptr(size_t ptr) {
	heap_ptr = (char*)ptr;
}
//todo heap_ptr by CPU
/*
caddr_t _sbrk_r(struct _reent *r, int incr)
{
	//extern char   end __asm ("end");
	char* end_ptr = (char*) 0x80000000;
	static char * heap_end;
	char *        prev_heap_end;
    //if (heap_ptr == NULL) exit(12);
	if (heap_end == NULL)
		heap_end = heap_ptr;

	prev_heap_end = heap_end;

	if (heap_end + incr > stack_ptr)
	{
		errno = ENOMEM;
		return (caddr_t)-1;
	}

	heap_end += incr;
	return (caddr_t)prev_heap_end;
}*/




void * malloc(size_t size) {
	if (size == 0)return NULL;
	bKernel_t* ker = KERNEL_TPIDR();
	register bThread_t* t = bKernel_thread_by_id(ker, GET_CPUID());
	if (t != BAD_ADDR) {
		if (t->heap_ptr != BAD_ADDR){
			if (t->alloc_head == BAD_ADDR) {
				void* ret= bThread_build_alloc_table(t,t->stack_ptr- t->heap_ptr-0x100);
				if (ret == BAD_ADDR)return NULL;//malloc error
			}
			void* ret = bAlloc_alloc(t->alloc_head, size);
			return (ret == BAD_ADDR) ? NULL : ret;
		}
		
	}
	return NULL;
}

void * realloc(void *ptr, size_t size) {
	if (size == 0)return NULL;
	bKernel_t* ker = KERNEL_TPIDR();;
	register bThread_t* t = bKernel_thread_by_id(ker, GET_CPUID());
	if (t != BAD_ADDR) {
		if (t->heap_ptr != BAD_ADDR) {
			if (t->alloc_head != BAD_ADDR) {
				void* ret = bAlloc_realloc(t->alloc_head,ptr, size);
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
		if (t->heap_ptr != BAD_ADDR) {
			if (t->alloc_head != BAD_ADDR) {
				void* ret = bAlloc_alloc(t->alloc_head, nmemb*size);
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
		if (t->heap_ptr != BAD_ADDR) {
			if (t->alloc_head != BAD_ADDR) {
				bAlloc_free(t->alloc_head, ptr);
			}
		}
	}
}
caddr_t _sbrk(struct _reent* r, int incr) {
	bKernel_t* ker = KERNEL_TPIDR();
	register bThread_t* t = bKernel_thread_by_id(ker, GET_CPUID());
	if (t != BAD_ADDR) {
		if (t->libc_sbrk == BAD_ADDR) {
			t->libc_sbrk = malloc(incr);
			t->libc_sbrk_end = t->libc_sbrk + incr;
		}
		else {
			size_t s = (t->libc_sbrk_end - t->libc_sbrk) + incr;
			t->libc_sbrk=realloc(t->libc_sbrk, s);

		}
		return t->libc_sbrk;
	}
	else exit(0);
}



int _fstat( int file, struct stat * st)
{
	//r = r;
	file = file;
	memset(st, 0, sizeof(*st));
	st->st_mode = S_IFCHR;
	return 0;
}

__attribute__((noreturn)) void _exit(int a) {
	//gem5_print("halting execution\r\n",20);
	bKernel_t* ker = KERNEL_TPIDR();
	bKernel_uart_putchar(ker,0,'\x04');
	//gem5_print((volatile unsigned char*)UART0_BASE,"\x04",1);
	__asm volatile("WFI \n": : : );
	printf("Suposely no reachable\r\n");
	__builtin_unreachable();
}

int _isatty( int fd)
{
	//r = r;
	fd = fd;
	return 1;
}