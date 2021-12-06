#include "kernel/wrapper.h"


int bWrapper_uart_stream_close(bStream_t * st){
    bKernel_t* ker=bKernel_from_TPIDR();
    bKernel_free(ker,st);
}
int bWrapper_uart_stream_getc(bUART_t* uart ){
    // TODO
}
int bWrapper_uart_stream_putc(int c,bUART_t* uart ){
    bUART_putchar(uart,c);
    return c;
}
bStream_t* bKernel_uart_stream(bKernel_t* ker,int uart_nb){
    bUART_t* uart =bKernel_get_uart(ker,uart_nb);
    if(uart!=BAD_ADDR){
        bStream_t * st=bKernel_alloc(ker,sizeof(bStream_t));
        bStream_init(st,bWrapper_uart_stream_close,uart);
        st->getc=bWrapper_uart_stream_putc;
        return st;
    }else{
        return BAD_ADDR;
    }
    
}