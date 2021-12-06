//this file hardfix printf using a buffer in the kernel
#include <stdio.h>
#include <stdlib.h>
 
#include "kernel/wrapper.h"
#include <stdarg.h>


//corruption  resilent version
int fprintf(FILE* stream,const char * format, ...){
    va_list args;
	bStream_t* st=(bStream_t*)stream;
	//bKernel_printf(ker,"cpu%i:printf:%s\n",get_cpuid(),format);
	va_start(args, format);
    if(st!=NULL){

	    bKernel_t* ker = KERNEL_TPIDR();
	    bStream_lock(st);
        if(PHY_(st,buff)==BAD_ADDR){
            st->buff.v=bKernel_alloc(ker,512);
            st->buff_size=512;
        }
    //dbg_printf("=%llx\n",ker->terminal_dyn_alloc);
	
    size_t len=vsnprintf(PHY_(st,buff),st->buff_size, format, args);
    bStream_puts(st,PHY_(st,buff));
	
	bStream_unlock(st);
	    return len;
    }else{
        return -1;
    }
}