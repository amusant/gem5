#pragma once
#include "tools/device.h"
//UART
enum bUART_compat_E{
    UART_8250_C,UART_pl011_C
};
typedef struct bUART_S{
    void* paddr;
    void* vaddr;
    size_t range;
    mutex_t m;//mutex for private access
    enum bUART_compat_E compat_e;
} bUART_t;

#define BUART_BAD_UART_f() {bUART_t u;u.paddr=BAD_ADDR;u.vaddr=BAD_ADDR;u;}
#define BUART_BAD_UART BUART_BAD_UART_f()
//
char* bUART_addr(bUART_t * uart);

//return true if the UART is not valid
char bUART_bad_uart(bUART_t * uart);
//return TRUE if the uart can be used. (uart can be BAD_ADDR)
char bUART_usable_uart(bUART_t * uart);

void bUART_putchar(bUART_t* uart,int c);

//write a string s of size len to the UART (the lowlevel version don't lock the mutex) 
void bUART_write(bUART_t* uart,char* s,size_t len);
void bUART_lowlevel_write(bUART_t* uart,char* s,size_t len);


bUART_t bUART_init_dtb(bDevice_t* dev,void* dtb);
bUART_t bUART_init(char* paddr,char* vaddr,size_t range,const char* compatible);

void bUART_lock(bUART_t * uart);
void bUART_unlock(bUART_t * uart);

//suported UART interface
struct uart8250_S{
    volatile unsigned int AUX_MU_IO       ;
    volatile unsigned int AUX_MU_IER      ;
    volatile unsigned int AUX_MU_IIR      ;
    volatile unsigned int AUX_MU_LCR      ;
    volatile unsigned int AUX_MU_MCR      ;
    volatile unsigned int AUX_MU_LSR      ;
    volatile unsigned int AUX_MU_MSR      ;
    volatile unsigned int AUX_MU_SCRATCH  ;
    volatile unsigned int AUX_MU_CNTL     ;
    volatile unsigned int AUX_MU_STAT     ;
    volatile unsigned int AUX_MU_BAUD     ;    
};
