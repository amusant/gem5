#include <stdio.h>
#include <stdlib.h>
#include "basic_kernel.h"
#include <reent.h>
#include <string.h>
//#include "../inc/aarch64_tools.h"
volatile char* space=0;
extern char _sbss,_ebss;
int main(int argc,char *argv[]) {
    printf("hello world from cpu %i\n",get_cpuid());
    if(GET_CPUID()==0){
        for(int i=0;i<argc;i++){
		    printf("arg[i]=%s\n",argv[i]);
        space=malloc(1024);
        dcache_flush_s(&space,sizeof(space));
        }
    }
    while(space==0)dcache_flush_s(&space,sizeof(space));;
    
    printf("CPU[%i]duration=%lli\n",get_cpuid(),time_access(space));
    printf("CPU[%i]duration=%lli\n",get_cpuid(),time_access(space));
    printf("CPU[%i]duration=%lli\n",get_cpuid(),time_access(space));
    printf("CPU[%i]flush\n",get_cpuid());
    fast_dcache_flush(space);
    printf("CPU[%i]duration=%lli\n",get_cpuid(),time_access(space));
    printf("CPU[%i]duration=%lli\n",get_cpuid(),time_access(space));
    //__asm volatile("SVC #0"::);
}

