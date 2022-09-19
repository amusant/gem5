#include "kernel/kernel.h"
#include <libfdt.h>
#include "tools/device.h"
#include "aarch64/kernel_macro.h"

//************************************************************************************************
//UART compatbility
//************************************************************************************************
#define MMIO_BASE       0x3F000000
#define GPFSEL0         ((volatile unsigned int*)(MMIO_BASE+0x00200000))
#define GPFSEL1         ((volatile unsigned int*)(MMIO_BASE+0x00200004))
#define GPPUD           ((volatile unsigned int*)(MMIO_BASE+0x00200094))
#define GPPUDCLK0       ((volatile unsigned int*)(MMIO_BASE+0x00200098))
#define AUX_ENABLE      ((volatile unsigned int*)(MMIO_BASE+0x00215004))
void bUART_init_uart8250(bUART_t* uart){
    volatile struct uart8250_S* u8250s=(struct uart8250_S* ) bUART_addr(uart);
    //register unsigned int r;
    /*AUX_ENABLE |=1;       // enable UART1, AUX mini uart
    u8250s->AUX_MU_CNTL = 0;
    u8250s->AUX_MU_LCR = 3;       // 8 bits
    u8250s->AUX_MU_MCR = 0;
    u8250s->AUX_MU_IER = 0;
    u8250s->AUX_MU_IIR = 0xc6;    // disable interrupts
    u8250s->AUX_MU_BAUD = 270;    // 115200 baud
    
     map UART1 to GPIO pins */
    /*r=*GPFSEL1;
    r&=~((7<<12)|(7<<15)); // gpio14, gpio15
    r|=(2<<12)|(2<<15);    // alt5
    *GPFSEL1 = r;
    *GPPUD = 0;            // enable pins 14 and 15
    r=150; while(r--) { __asm volatile("nop"); }
    *GPPUDCLK0 = (1<<14)|(1<<15);
    r=150; while(r--) { __asm volatile("nop"); }
    *GPPUDCLK0 = 0;        // flush GPIO setup
    u8250s->AUX_MU_CNTL = 3;      // enable Tx, Rx
    */
    bUART_lowlevel_write(uart,"uart8520 inited\n",20);
    dbg_printf("%llx,%llx,%llx\n",&u8250s->AUX_MU_CNTL,&u8250s->AUX_MU_LCR,&u8250s->AUX_MU_BAUD);
    }
void bUART_putchar_uart8250(bUART_t * uart,int c){
    struct uart8250_S* u8250s=(struct uart8250_S*)bUART_addr(uart);
    do{__asm volatile("nop");}while(!(u8250s->AUX_MU_LSR&0x20));
    /* write the character to the buffer */
    if(c=='\n'){
        u8250s->AUX_MU_IO=(int)'\r';
        do{__asm volatile("nop");}while(!(u8250s->AUX_MU_LSR&0x20));
    }
    u8250s->AUX_MU_IO=c;
}
void bUART_putchar_pl011(bUART_t * uart,int c){
    *bUART_addr(uart)=c;
}


//**********************************************************
//UART
//**********************************************************
bUART_t bUART_init_dtb(bDevice_t* dev,void* dtb){
    
    if(dtb!=BAD_ADDR){
        int len;
        const struct fdt_property* prop=fdt_get_property(dtb, dev->dft_node_offset,"compatible", &len);
        return  bUART_init(dev->paddr,dev->vaddr,dev->range,prop->data);
    }else{
        bUART_t uart_error={.paddr=BAD_ADDR,.vaddr=BAD_ADDR,.range=BAD_ADDR_ULL,.m=INIT_MUTEX};
        return uart_error;
    }
}
bUART_t bUART_init(char* paddr,char* vaddr,size_t range,const char* compatible){
    
    if(strstr(compatible,"uart8250")!=NULL ||strstr(compatible,"brcm")!=NULL){
            bUART_t uart={.paddr=paddr,.vaddr=vaddr,.range=range,.m=INIT_MUTEX};
            //bUART_init_uart8250(&uart);
            uart.compat_e=UART_8250_C;
            return uart;
    }else if(strstr(compatible,"pl011")!=NULL){
        bUART_t uart={.paddr=paddr,.vaddr=vaddr,.range=range,.m=INIT_MUTEX};
        uart.compat_e=UART_pl011_C;
        return uart;
    }else{
        bUART_t uart={.paddr=paddr,.vaddr=vaddr,.range=range,.m=INIT_MUTEX};
        uart.compat_e=UART_pl011_C;
        return uart;
    }
    bUART_t uart_error={.paddr=BAD_ADDR,.vaddr=BAD_ADDR,.range=BAD_ADDR_ULL,.m=INIT_MUTEX};
    return uart_error;
    
}

char bUART_bad_uart(bUART_t * uart){
    return uart!=BAD_ADDR && uart->paddr==BAD_ADDR &&  uart->vaddr == BAD_ADDR && uart->range==0;
}
char bUART_usable_uart(bUART_t * uart){
    
    return uart!=BAD_ADDR && ((~TABLE_SELECTION_MASK&(size_t)bUART_addr(uart))!=(~TABLE_SELECTION_MASK&BAD_ADDR_ULL)) && (~TABLE_SELECTION_MASK&(size_t)bUART_addr(uart))!= 0ull;
}

char* bUART_addr(bUART_t * uart){
    if( GET_EL()<2 && IS_MMU_ON()!=0){
        return uart->vaddr;
    }else{
        return uart->paddr;
    }
}
void bUART_lowlevel_putchar(bUART_t* uart,int c){
    //char* addr=bUART_addr(uart);
    switch(uart->compat_e){
        case UART_8250_C:
            bUART_putchar_uart8250(uart,c);
        break;
        case UART_pl011_C:
        default:
            bUART_putchar_pl011(uart,c);
    }
    
}


void bUART_lowlevel_write(bUART_t* uart,char* s,size_t len){
    for(int i=0;i<len;i++){
        if(s[i]=='\0')break;
        bUART_lowlevel_putchar(uart,s[i]);
    }
    
}


void bUART_putchar(bUART_t* uart,int c){
    bUART_lock(uart);
    bUART_lowlevel_putchar(uart,c);
    bUART_unlock(uart);
}
void bUART_write(bUART_t* uart,char* s,size_t len){
    bUART_lock(uart);
    bUART_lowlevel_write(uart,s,len);
    bUART_unlock(uart);
}




void bUART_lock(bUART_t * uart){
    mutex_lock(&uart->m);
}
void bUART_unlock(bUART_t * uart){
    mutex_unlock(&uart->m);
}


