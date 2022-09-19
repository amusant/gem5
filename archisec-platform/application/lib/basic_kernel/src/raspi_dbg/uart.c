#include <stddef.h>
#include "aarch64/kernel_macro.h"
#define MMIO_BASE       ((IS_MMU_ON()&&GET_EL()<2?0xffff000000000000:0)+0x3F000000)
#define AUX_MU_IO       ((volatile unsigned int*)(MMIO_BASE+0x00215040))
#define AUX_MU_LSR      ((volatile unsigned int*)(MMIO_BASE+0x00215054))
void uart_send(unsigned int c) {
    /* wait until we can send */
    do{__asm volatile("nop");}while(!(*AUX_MU_LSR&0x20));
    /* write the character to the buffer */
    *AUX_MU_IO=c;
}

/**
 * Display a string
 */
void uart_puts(char *s){
    while(*s) {
        /* convert newline to carrige return + newline */
        if(*s=='\n')
            uart_send('\r');
        uart_send(*s++);
    }
}
void uart_put_reg(size_t reg){
	uart_puts("0x");
    size_t tmp;
    size_t i=sizeof(size_t)*2;
	__asm volatile("RBIT %0,%1":"=r"(tmp):"r"(reg));
    while(i>0) {
        switch(tmp&0xf){
			case 0xf: uart_send('f'); break;
			case 0xe: uart_send('7'); break;
			case 0xd: uart_send('b'); break;
			case 0xc: uart_send('3'); break;
			case 0xb: uart_send('d'); break;
			case 0xa: uart_send('5'); break;
			case 0x9: uart_send('9'); break;
			case 0x8: uart_send('1'); break;
			case 0x7: uart_send('e'); break;
			case 0x6: uart_send('6'); break;
			case 0x5: uart_send('a'); break;
			case 0x4: uart_send('2'); break;
			case 0x3: uart_send('c'); break;
			case 0x2: uart_send('4'); break;
			case 0x1: uart_send('8'); break;
			case 0x0: uart_send('0'); break;
		}
		tmp>>=4;
        i--;
    }
    uart_puts(" ");
}

