#include <stdio.h>
#include <stdlib.h>
#include "basic_kernel.h"
//#include "../inc/aarch64_tools.h"
int main(int argc,char *argv[]) {
    for(int i=0;i<argc;i++){
		printf("arg[i]=%s\n",argv[i]);
	}
    printf("hello world from cpu %i\n",get_cpuid());
    char* space=malloc(1024);
    printf("CPU[%i]duration=%lli\n",get_cpuid(),time_access(space));
    printf("CPU[%i]duration=%lli\n",get_cpuid(),time_access(space));
    printf("CPU[%i]duration=%lli\n",get_cpuid(),time_access(space));
    printf("CPU[%i]flush\n",get_cpuid());
    fast_dcache_flush(space);
    printf("CPU[%i]duration=%lli\n",get_cpuid(),time_access(space));
    printf("CPU[%i]duration=%lli\n",get_cpuid(),time_access(space));
}

