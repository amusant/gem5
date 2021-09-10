#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include "kernel/wrapper.h"
#include <stdarg.h>
#include "aarch64/registers.h"
#include <reent.h>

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
void _kill(){

}
void _getpid(){

}
/*
_ssize_t _write_r(struct _reent * r,int file, const void * ptr, size_t len)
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
*/


int _read( int file, char * ptr, int len)
{
	//r = r;
	file = file;
	ptr = ptr;
	len = len;

	errno = EINVAL;
	return -1;
}
/*
_ssize_t _read_r(struct _reent * r,int file, void * ptr, size_t len)
{
	return _read(file,ptr,len);
}
*/
int _lseek( int file, int ptr, int dir)
{
	//r = r;
	file = file;
	ptr = ptr;
	dir = dir;

	return 0;
}
/*
_off_t _lseek_r(struct _reent * r,int file, _off_t ptr, int dir)
{
	return _lseek(file,ptr,dir);
}
*/
// The following two functions implement the basis for printf and the UART
// component in gem5.




int _close( int file)
{
	return 0;
}
/*
int _close_r(struct _reent * r, int file)
{
	return 0;
}
*/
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
/*
void* _malloc_r(struct _reent *r,size_t size)_NOTHROW{
	uart_puts("malloc\n");
	return NULL;
}
*/


extern char* __malloc_sbrk_base, __malloc_av_,__malloc_top_pad;
caddr_t _sbrk(ptrdiff_t incr) {
	bKernel_t* ker = KERNEL_TPIDR();
	//uart_puts("sbrk\n");
	register bThread_t* t = bKernel_thread_by_id(ker, GET_CPUID());
	//bKernel_printf(ker,"sbrk_base=%llx\n",__malloc_sbrk_base);
	//bKernel_printf(ker,"__malloc_av_=%llx@%llx\n",__malloc_av_,&__malloc_av_);
	//bKernel_printf(ker,"__malloc_top_pad=%llx@%llx\n",__malloc_top_pad,&__malloc_top_pad);
	
	//bKernel_printf(ker,"incr=%llx,sbrk=%llx, end=%llx\n",(size_t)incr,t->libc_sbrk,t->libc_sbrk_end);
	if (t != BAD_ADDR) {
		if (PHY_(ker,libc_sbrk) == BAD_ADDR) {
			ker->libc_sbrk.v = malloc(incr);
			if(PHY_(ker,libc_sbrk)==0){
				ker->libc_sbrk.v=BAD_ADDR;
				return (caddr_t )-1;
			}
			ker->libc_sbrk_end.v = PHY_(ker,libc_sbrk) + incr;
		}
		else {
			size_t s = (PHY_(ker,libc_sbrk_end) - PHY_(ker,libc_sbrk)) + incr;
			ker->libc_sbrk.v=realloc(PHY_(ker,libc_sbrk), s);

		}
		return PHY_(ker,libc_sbrk);
	}
	else exit(0);
}
/*
void*  _sbrk_r(struct _reent* r, ptrdiff_t incr) {
	dbg_printf("reent\n");
	//dbg_printf("r->_sbrk=%llx\n",(r->_sbrk))
	dbg_printf("r->_stdout->p=%llx\n",(r->_stdout->_p));
	dbg_printf("r->_stdout->_blksize=%llx\n",(r->_stdout->_blksize));
	dbg_printf("_bf.base=%llx\n",(r->_stdout->_bf._base));
	dbg_printf("_bf.size=%llx\n",(r->_stdout->_bf._size));
	return _sbrk(incr);
}
*/
int _fstat( int file, struct stat * st)
{
	//r = r;
	file = file;
	memset(st, 0, sizeof(*st));
	st->st_mode = S_IFCHR;
	return 0;
}
/*
int _fstat_r(struct _reent * reent ,int file, struct stat * st)
{
	//r = r;
	file = file;
	memset(st, 0, sizeof(*st));
	st->st_mode = S_IFCHR;
	return 0;
}
*/
__attribute__((noreturn)) void _exit(int a) {
	//gem5_print("halting execution\r\n",20);
	bKernel_t* ker = KERNEL_TPIDR();
	bKernel_uart_putchar(ker,0,'\x04');
	//gem5_print((volatile unsigned char*)UART0_BASE,"\x04",1);
	__asm volatile("end_of_execution_the_program_wont_resume_from_here: nop \n");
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
/*
int _isatty_r(struct _reent * reent , int fd)
{
	//r = r;
	fd = fd;
	return 1;
}
*/