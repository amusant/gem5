//this file hardfix printf using a buffer in the kernel
#include <stdio.h>
#include <stdlib.h>
 
#include "kernel/wrapper.h"
#include <stdarg.h>


//corruption  resilent version
int printf(const char * format, ...){
    va_list args;
	
	//bKernel_printf(ker,"cpu%i:printf:%s\n",get_cpuid(),format);
	va_start(args, format);
	bKernel_t* ker = KERNEL_TPIDR();

	bKernel_lock_terminal(ker);

    if(PHY_(ker,terminal_dyn_alloc)==BAD_ADDR){
        ker->terminal_dyn_alloc.v=bKernel_alloc(ker,512);
        if(PHY_(ker,terminal_dyn_alloc)!=BAD_ADDR){
            ker->terminal_dyn_alloc_s=512;
        }
    }
    //dbg_printf("=%llx\n",ker->terminal_dyn_alloc);
	
    size_t len=vsnprintf(PHY_(ker,terminal_dyn_alloc), ker->terminal_dyn_alloc_s, format, args);
    bKernel_uart_write(ker,0,PHY_(ker,terminal_dyn_alloc),len);
	
	bKernel_unlock_terminal(ker);
	return len;
}
int fprintf(FILE * stream,const char * format, ...){
    va_list args;
	
	//bKernel_printf(ker,"cpu%i:printf:%s\n",get_cpuid(),format);
	va_start(args, format);
	bKernel_t* ker = KERNEL_TPIDR();

	bKernel_lock_terminal(ker);

    if(PHY_(ker,terminal_dyn_alloc)==BAD_ADDR){
        ker->terminal_dyn_alloc.v=bKernel_alloc(ker,512);
        if(PHY_(ker,terminal_dyn_alloc)!=BAD_ADDR){
            ker->terminal_dyn_alloc_s=512;
        }
    }
    //dbg_printf("=%llx\n",ker->terminal_dyn_alloc);
	int fno= stream==NULL?0:fileno(stream);
	size_t len=vsnprintf(PHY_(ker,terminal_dyn_alloc), ker->terminal_dyn_alloc_s, format, args);
    bKernel_uart_write(ker,fno,PHY_(ker,terminal_dyn_alloc),len);
	
	bKernel_unlock_terminal(ker);
	return len;
}
int puts(const char * format){

	
	//bKernel_printf(ker,"cpu%i:printf:%s\n",get_cpuid(),format);
	bKernel_t* ker = KERNEL_TPIDR();

	bKernel_lock_terminal(ker);

    if(PHY_(ker,terminal_dyn_alloc)==BAD_ADDR){
        ker->terminal_dyn_alloc.v=bKernel_alloc(ker,512);
        if(PHY_(ker,terminal_dyn_alloc)!=BAD_ADDR){
            ker->terminal_dyn_alloc_s=512;
        }
    }
    //dbg_printf("=%llx\n",ker->terminal_dyn_alloc);
	size_t len=strlen(format);
    bKernel_uart_write(ker,0,format,len);
	
	bKernel_unlock_terminal(ker);
	return len;
}
/*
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
*/