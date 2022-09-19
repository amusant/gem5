#include <stdio.h>
#include "kernel/wrapper.h"

//FILE *fopen( const char *restrict filename, const char *restrict mode );
FILE *fopen( const char *filename, const char *mode ){
    bKernel_t* ker = KERNEL_TPIDR();
    char* ressource_name=strstr(filename, "://");
    bStream_t* uart_st=NULL;
    if(ressource_name!=NULL){//have an header
        size_t protocol_sz=ressource_name-filename;
        ressource_name+=3;
        char* protocol=bKernel_alloc(ker,protocol_sz+1);
        strncpy(protocol,filename,protocol_sz);
        protocol[protocol_sz]=0;
        //protocol switch
        if(strcmp (protocol,"uart")==0){
            //analyzing 
            //2 possible format 
            //uart://n => n-th uart in the list (first number is 1 (don't start at 0))
            int n=strtol(ressource_name,NULL,0);
            int len=bList_len(ker->uart_list)+1;
            if(n<len && n>0){
                uart_st=bKernel_uart_stream(ker,n-1);
            }else{
                dbg_printf("uart index outside of valid range=%i, len=%i\n",n,len);
            }
            //uart://str@addr => uart located at %addr (added to the list) (%str is used to configured the uart)
        }else{
            dbg_printf("Protcol=%s, not recognize; filname=%s\n",protocol,filename);
        }
        bKernel_free(ker,protocol);
    }else{
        dbg_printf("normal filename not supported yet fn=%s\n",filename);
        //implementing a rudimentary semihosting would allow to open file from the host OS
    }
    return (FILE *)uart_st;
}
