#pragma once
#include "kernel/kernel.h"
#include "tools/uart.h"

#define DEBUG_UART_BASE (void*)UART0_BASE


void bDbg_printf( const char* format, ...);
void dbg_printf( const char* format, ...);
void bDbg_register_dbg_uart(bKernel_t * ker,bUART_t * uart);
void bDbg_prints_kernel(bKernel_t* ker,char* s,size_t len);