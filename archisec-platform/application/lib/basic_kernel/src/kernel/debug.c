#include "kernel/debug.h"
#include "kernel/wrapper.h"
#include <stdarg.h>
#include "aarch64/kernel_macro.h"

void bDbg_register_dbg_uart(bKernel_t * ker,bUART_t * uart){
    if(!bUART_bad_uart(uart)){
		ker->dbg_uart = *uart;
        bKernel_printf(ker,"registered UART:va=%llx, pa=%llx\n",uart->vaddr,uart->paddr);
    }else{
		bDbg_printf( "no uart registered\n");
	}
}
char uart_initied=0;
void bDbg_prints_kernel(bKernel_t* ker,char* s,size_t len){
    if(bKernel_is_valid(ker) && bUART_usable_uart(&ker->dbg_uart)){	
		
    	bUART_lowlevel_write(&ker->dbg_uart,s,len);
	}else{
		if(DEBUG_UART_BASE!=BAD_ADDR){
			
			bUART_t temp_uart={.paddr=(void*)((size_t)DEBUG_UART_BASE&0x0000ffffffffffff)
			,.vaddr=DEBUG_UART_BASE,.range=0,.compat_e=UART_pl011_C};
			if(!uart_initied){
				uart_initied=1;
				//bUART_init_uart8250(&temp_uart);//UART_8250_C
			}
			bUART_lowlevel_write(&temp_uart,s,len);
			//naked_gem5_print(, s, len);
		}
	}
}




void bDbg_prints(char* s,size_t len){
	bKernel_t* ker =KERNEL_TPIDR();
    bDbg_prints_kernel(ker,s,len);
}


void bKernel_printf(bKernel_t* ker, const char* format, ...)
{
	bKernel_mutex_lock(ker);
	//uart_puts("lock succedded\n");
	va_list args;
	va_start(args, format);
	size_t len = vsnprintf(ker->dbg_buffer, KERNEL_DBG_BUFFER_SIZE, format, args);
	bDbg_prints_kernel(ker,ker->dbg_buffer,len);
	va_end(args);
	bKernel_mutex_unlock(ker);
}


void bDbg_printf( const char* format, ...){
    char bdg_ker_buff[KERNEL_DBG_BUFFER_SIZE];
	va_list args;
	va_start(args, format);
	int len = vsnprintf(bdg_ker_buff, (size_t)KERNEL_DBG_BUFFER_SIZE, format, args);
	bDbg_prints(bdg_ker_buff,len);
	va_end(args);
}


void dbg_printf( const char* format, ...) {
	size_t bdg_ker_buff[KERNEL_DBG_BUFFER_SIZE/8];
	va_list args;
	va_start(args, format);
	//uart_puts("before vsn");
	int len = vsnprintf((char*)bdg_ker_buff, (size_t)KERNEL_DBG_BUFFER_SIZE, format, args);
	//uart_puts("->after");
	bDbg_prints((char*)bdg_ker_buff,len);
	va_end(args);
	
}