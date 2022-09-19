#include "kernel/exception.h"
#include <stdlib.h>
#include "common_def.h"
#include "aarch64/registers.h"
#include "aarch64/tools.h"

#include <string.h>
#include <stdint.h>






//*******************************************
//CONTEXT and exception
//*******************************************
//TODO to store thread information using TPIDR_EL3,TPIDR_EL2,TPIDR_EL1
//REGISTER_DEFINITION_MACRO


#define CTX_TO_REG_STACK_FRAME(ctx) \
	__asm("STR %0,[%1,#-8]!"::"r"(ctx->X[30]),"r"(ctx->SP));\
	for(register int i=28;i>=0;i-=2){\
		__asm("STP %0,%1,[%2,#-16]!"::"r"(ctx->X[i]),"r"(ctx->X[i+1]),"r"(ctx->SP));\
	}

bContext_storage_t bContext_storage_t_NULL(){
	bContext_storage_t ctx;
	for(register int i=0;i<31;i++)ctx.X[i]=0;
	ctx.SP=0;
	ctx.PC=0;
	ctx.pstate.raw=0;
	ctx.FPCR=0;
	ctx.FPSR=0;
	return ctx;
}

//pointer at the top of the reg frame (sp,x30)->(x1,x0)
//top is the point after you pilled everuthing so -> is +16
//the first thing stacked is sp and x30 (so there are at the botom)
//EL is the exception level to which the exception lead (probably the current one)
void bContext_store_exception(bContext_storage_t * ctx, size_t * reg_frame, int EL) {
	for (int i = 0; i < 31; i++)
		ctx->X[i] = reg_frame[i];
	int dest_el = (ctx->pstate.info.CurrentEL);

	size_t pstate, sp_elx, pc_elx;
	switch (EL)
	{
	default://fallthrough
	case 0://fallthrough
	case 1:
		pstate = GET_SREG(SPSR_EL1);
		pc_elx = GET_SREG(ELR_EL1);
		break;
	case 2:
		pstate = GET_SREG(SPSR_EL2);
		pc_elx = GET_SREG(ELR_EL2);
		break;
	case 3:
		pstate = GET_SREG(SPSR_EL3);


		pc_elx = GET_SREG(ELR_EL3);
		break;
	}

	switch (dest_el)//destination EL
	{
	case 0:
		sp_elx = GET_SREG(SP_EL0);
		break;
	case 1:
		sp_elx = GET_SREG(SP_EL1);
		break;
	case 2:
		sp_elx = GET_SREG(SP_EL2);
		break;
	default:
	case 3:
		sp_elx = reg_frame[31];//sp_elx = GET_SREG(SP_EL3);=> SP_EL3 is SP
		break;

	}

	ctx->PC = (void*)pc_elx;
	ctx->pstate.raw = pstate;
	if ((ctx->pstate.info.SPSel) && dest_el != EL) {//SPSel (if the didn't change during the exception   the SP has been corrupted so we have to take the saved one
		ctx->SP = sp_elx;
	}
	else {
		ctx->SP = reg_frame[31];//the one stored
	}


}

//This function restore the context ctx using exception
//EL is the EL we are in
//the function call ERET so the end of the function is unreachable
#define PHYS_TO_VIRT(a) (GET_EL()>1?((char*)(0x0000ffffffffffff&(size_t)a)):(char*)a)
void bContext_restore_in_exception(bContext_storage_t* ctx, int EL) {


	SET_SREG(FPCR, ctx->FPCR);
	SET_SREG(FPSR, ctx->FPSR);
	int dest_el = (ctx->pstate.info.CurrentEL);
	
	ctx->SP=(ctx->SP-0xf)&~0xf;
	switch (EL)
	{
	default:
	case 0:
	case 1:
		SET_SREG(SPSR_EL1, (size_t)ctx->pstate.raw);
		SET_SREG(ELR_EL1, (size_t)ctx->PC);
		break;
	case 2:
		SET_SREG(SPSR_EL2,  (size_t)ctx->pstate.raw);
		SET_SREG(ELR_EL2, (size_t) ctx->PC);
		break;
	case 3:
		SET_SREG(SPSR_EL3, (size_t) ctx->pstate.raw);
		SET_SREG(ELR_EL3, (size_t)ctx->PC);
		break;
	}

	if(dest_el != EL){
		switch (dest_el)
			{
			case 0:
				SET_SREG(SP_EL0, ctx->SP);
				break;
			case 1:
				SET_SREG(SP_EL1, ctx->SP);
				break;
			case 2:
				SET_SREG(SP_EL2, ctx->SP);
				break;
			case 3:
			default:
				break;
			}
		
	}
	if ((ctx->pstate.info.SPSel) && dest_el != EL && dest_el < 3) {//SPSel
		
		//everything that isn't GP register is ready

		//restoring the GP register
		*((size_t*)PHYS_TO_VIRT((size_t*)((size_t*)ctx->SP))) = ctx->SP;
		for (int i = 30; i > -1; i--) {
			ctx->SP -= 8;
			*((size_t*)PHYS_TO_VIRT((size_t*)(ctx->SP))) = ctx->X[i];

		}

		__asm("MOV SP,%0\n"\
		"BL  RESTORE_REG_FRAME\n"\
			"LDR x30,[sp],#8\n"\
			"ERET"::"r"(PHYS_TO_VIRT(ctx->SP)));//bye bye
	}
	else {

		//the SP register is the same we are using right now
		//__asm("STR %0, [%1,#-16]\n"::"r"(ctx->X[30]), "r"(ctx->SP));
		//__asm("STR %0, [%1,#-8]"::"r"(ctx->SP), "r"(ctx->SP));
		*((size_t*)PHYS_TO_VIRT((size_t*)((size_t*)ctx->SP))) = ctx->SP;
		for (int i = 30; i > -1; i--) {
			ctx->SP -= 8;
			*((size_t*)PHYS_TO_VIRT((size_t*)(ctx->SP))) = ctx->X[i];
		}
		//CTX_TO_REG_STACK_FRAME(ctx);


		if(GET_EL()>1){
		__asm volatile("MOV SP,%0\n"\
		"BL  RESTORE_REG_FRAME\n"\
			"LDR x30 ,[sp,#8]\n"\
			"MOV sp,x30\n"
			"and x30,x30,281474976710655\n"
			"LDR x30 ,[x30,#-8]\n"/*the addr just 2 slot above the stack (sp-16) has to contains x30 => str */\
			"ERET"::"r"(PHYS_TO_VIRT(ctx->SP)));//bye bye
		}else{
		__asm volatile("MOV SP,%0\n"\
		"BL  RESTORE_REG_FRAME\n"\
			"LDR x30 ,[sp,#8]\n"\
			"MOV sp,x30\n"
			"LDR x30 ,[sp,#-8]\n"/*the addr just 2 slot above the stack (sp-16) has to contains x30 => str */\
			"ERET"::"r"(PHYS_TO_VIRT(ctx->SP)));//bye bye
		}
	}
	__builtin_unreachable();
}


#define bContext_ctx_restore_EL(f,X)\
void f();\
 __asm("bContext_ctx_restore_EL"str(X)":"\
"mov sp,x0\n"\
"BL  RESTORE_REG_FRAME\n"/*still on stack x30 => SP => PC => PSTATE*/\
"LDR x30 ,[sp,#16]\n"/*PC*/\
"MSR elr_el"str(X)", x30\n"\
"LDR x30 ,[sp,#24]\n"/*PSTATE*/\
"MSR SPSR_el"str(X)", x30\n"\
"LDR x30 ,[sp,#8]\n"/*SP*/\
"MOV SP,x30\n"/*SP restored (-> PSTATE)*/\
"LDR x30 ,[sp,#-8]\n"/*x30 (PSTATE (0)<= PC(-8) <= SP(-16) <= X30(-24))*/\
"eret");
void uart_puts(char*);
void uart_put_reg(size_t);

void register_state(){
	uart_puts("test\n");
	uart_put_reg(GET_SREG(SPSR_EL1));
	dbg_printf("SP=%llx,SPSR_el1=%llx, ELR_EL1=%llx\n",GET_REG(SP),GET_SREG(SPSR_EL1),GET_SREG(ELR_EL1));
}
void test_raspi(){
	uart_puts("test\n");
}
bContext_ctx_restore_EL(bContext_ctx_restore_EL1,1);
bContext_ctx_restore_EL(bContext_ctx_restore_EL2,2);
bContext_ctx_restore_EL(bContext_ctx_restore_EL3,3);

//ERET then restore context
#define PHYS_TO_VIRT(a) (GET_EL()>1?((char*)(0x0000ffffffffffff&(size_t)a)):(char*)a)
void bContext_restore_after_exception(bContext_storage_t* ctx_a, int EL_a) {
	register bContext_storage_t* ctx =ctx_a;
	register int EL =EL_a;
	__asm("sub sp,sp,0x000\n");
	SET_SREG(FPCR, ctx->FPCR);
	SET_SREG(FPSR, ctx->FPSR);
	int dest_el = (ctx->pstate.info.CurrentEL);
	size_t dest_pc=0;
	switch (dest_el)
	{
	default:
	case 0:
		dest_pc=(size_t)bContext_ctx_restore_EL1;
		break;
	case 1:
		dest_pc=(size_t)bContext_ctx_restore_EL1;
		break;
	case 2:
		dest_pc=(size_t)bContext_ctx_restore_EL2;
		break;
	case 3:
		dest_pc=(size_t)bContext_ctx_restore_EL3;
		break;
	}

	switch (EL)
	{
	default:
	case 0:
	case 1:
		SET_SREG(SPSR_EL1, (size_t)ctx->pstate.raw);
		SET_SREG(ELR_EL1, (size_t)dest_pc);
		break;
	case 2:
		SET_SREG(SPSR_EL2,  (size_t)ctx->pstate.raw);
		SET_SREG(ELR_EL2, (size_t) dest_pc);
		break;
	case 3:
		SET_SREG(SPSR_EL3, (size_t) ctx->pstate.raw);
		SET_SREG(ELR_EL3, (size_t)dest_pc);
		break;
	}
	//dbg_printf("SP=%llx\n",GET_REG(SP));
	if(dest_el != EL){
		switch (dest_el)
			{
			case 0:
				SET_SREG(SP_EL0, ctx->SP);
				break;
			case 1:
				SET_SREG(SP_EL1, ctx->SP);
				break;
			case 2:
				SET_SREG(SP_EL2, ctx->SP);
				break;
			case 3:
			default:
				break;
			}
		
	}
	if ((ctx->pstate.info.SPSel) && dest_el != EL && dest_el < 3) {//SPSel
		
		//everything that isn't GP register is ready
		size_t temp_sp=ctx->SP;
		//restoring the GP register
		*((size_t*)PHYS_TO_VIRT((size_t*)(temp_sp))) = ctx->X[30];
		temp_sp -= 8;
		*((size_t*)PHYS_TO_VIRT((size_t*)((size_t*)temp_sp))) = ctx->pstate.raw;
		temp_sp -= 8;
		*((size_t*)PHYS_TO_VIRT((size_t*)((size_t*)temp_sp))) = (size_t)ctx->PC;
		temp_sp -= 8;
		*((size_t*)PHYS_TO_VIRT((size_t*)((size_t*)temp_sp))) = ctx->SP;
		for (register int i = 30; i > -1; i--) {
			temp_sp -= 8;
			*((size_t*)PHYS_TO_VIRT((size_t*)(temp_sp))) = ctx->X[i];

		}
		
		__asm("dsb sy\n isb\n nop\n nop\n mov x0,%0\n eret"::"r"((temp_sp)));//bye bye
	}
	else {
		size_t temp_sp=ctx->SP;
		
		*((size_t*)PHYS_TO_VIRT((size_t*)(temp_sp))) = ctx->X[30];
		temp_sp -= 8;
		*((size_t*)PHYS_TO_VIRT((size_t*)((size_t*)temp_sp))) = ctx->pstate.raw;
		temp_sp -= 8;
		*((size_t*)PHYS_TO_VIRT((size_t*)((size_t*)temp_sp))) = (size_t)ctx->PC;
		temp_sp -= 8;
		*((size_t*)PHYS_TO_VIRT((size_t*)((size_t*)temp_sp))) = ctx->SP;
		for (int i = 30; i > -1; i--) {
			temp_sp -= 8;
			//dbg_printf("x[%i]=%llx\n",i,ctx->X[i]);
			*((size_t*)PHYS_TO_VIRT((size_t*)(temp_sp))) = ctx->X[i];
		}
		//CTX_TO_REG_STACK_FRAME(ctx);

		__asm("dsb sy\n isb\n nop\n nop\n mov x0,%0\n eret"::"r"((temp_sp)));//bye bye
	}
	__builtin_unreachable();
}





//if next addr is BAD_ADDR the function return normaly after EL switch
//if SP!=NULL and EL different we'll set SPSEL (SP can't be 0)
//going up EL is complicated => 
#ifndef __INTELLISENSE__ 
			void* curr_sp __asm("sp");
#else
			void* curr_sp;
#endif

void change_EL(uint32_t EL, void* sp, void* frame_base, size_t pstate, void* next_addr) {
		
	if (EL < 3) {//CurrentEL=
		pstate |= EL << 1;
	}
	if (sp) {
		memcpy((char*)curr_sp, sp, (size_t)((char*)frame_base - (char*)curr_sp));
		if (EL != GET_EL()) {

			pstate |= 0x1;//seting SPSel
			switch (EL) {
			case 0:
				SET_SP_REG(0, sp);
				break;
			case 1:
				SET_SP_REG(1, sp);
				break;
			case 2:
				SET_SP_REG(2, sp);
				break;
			case 3:
				//SET_SP_REG(3, sp);
				break;
			}

		}
		else {

			SET_SP(sp);
		}
	}


	__asm("msr	spsr_el3, %0\n"::"r"(pstate));

	__asm("LDR x1,=_change_EL_dest \n mov x0 ,%0  \n msr elr_el3, x1\n ERET"::"r"(next_addr));
	//now, we are in the function
	__builtin_unreachable();
}
//visibly the same function from above 
//void* sp, int EL, void* next_addr=x0
void change_EL_dest(uint32_t EL, void* sp, void* frame_base, size_t pstate, void* next_addr) {
	__asm(".global _change_EL_dest\n _change_EL_dest:");//just avoiding the start of the function
	__asm("mov %0,x0": "=r"(next_addr));

	/*if (next_addr != BAD_ADDR) {
		__asm("RET %0": "r"(next_addr));
	}
	else*/
	//the stack is ready we can just return (the 2 function will be treated the same way by the ABI)
	return;
}




void store_context_sub(void* reg_frame, size_t pstate, void* bu_sp, bContext_storage_t* ctx);
#ifndef __INTELLISENSE__ 


//ABI DONT USE x20-x28 REGISTERS => clobber free
//TODO store on stack
//probl�me d'organisation du stack
//store on stack the
#define STORE_CONTEXT_IN_STACK(var)\
context_storage_t var;\
({\
    __asm("STP x0	,x30 ,	[sp, #-16]! \n");/*empty push to protect the store frame*/\
	__asm("STP x0	,x30 ,	[sp, #-16]! \n");/*empty push to protect the store frame*/\
	__asm("STP x0	,x30 ,	[sp, #-16]! \n");/*the real push (x0 is really backuk here)*/\
    __asm("mov x0,sp");\
    /*from here we didn't corrupt any register */ \
	__asm("BL STORE_CONTEXT_REG");\
	x24 = (size_t)curr_sp;/*top of the store frame*/\
	x29 = x0; \
    /* No Arithmetic operation until here*/\
	x21 = GET_PSTATE(x22, x23);\
    x26=x29 + 48;/*backuping sp (at the point before the macro*/\
    __asm("mov sp,x26");/*sp will be use after that so we restore it*/\
	register context_storage_t* ctx = &var; \
	store_context_sub((void*)x24,x21,x26,ctx);\
})

#else

#define STORE_CONTEXT_IN_STACK(var) context_storage_t var;

#endif 



//EXECPTIONS

#define DEFAULT_EXECPT( name,EL,ex)\
void name () { \
   exception_warper("CPU[%lli] exception @ EL %llx: "str(EL)","str(ex)"\n");\
}

char Exception_stack[100];

__asm(".global STORE_REG_FRAME \n"\
"STORE_REG_FRAME: \n"\
"STP x28	,x29 ,	[sp, #-16]! \n"\
"STP x26 	,x27 ,	[sp, #-16]! \n"\
"STP x24	,x25 ,	[sp, #-16]! \n"\
"STP x22 	,x23 ,	[sp, #-16]! \n"\
"STP x20	,x21 ,	[sp, #-16]! \n"\
"STP x18	,x19,	[sp, #-16]! \n"\
"STP x16	,x17,	[sp, #-16]! \n"\
"STP x14	,x15 ,	[sp, #-16]! \n"\
"STP x12	,x13 ,	[sp, #-16]! \n"\
"STP x10	,x11 ,	[sp, #-16]! \n"\
"STP x8		,x9 ,	[sp, #-16]! \n"\
"STP x6		,x7 ,	[sp, #-16]! \n"\
"STP x4		,x5 ,	[sp, #-16]! \n"\
"STP x2		,x3 ,	[sp, #-16]! \n"\
"STP x0		,x1 ,	[sp, #-16]! \n"\
"RET");

__asm(".global RESTORE_REG_FRAME \n"\
"RESTORE_REG_FRAME: \n"\
"LDP x0	,x1 ,	[sp], #16  \n"\
"LDP x2	,x3 ,	[sp], #16  \n"\
"LDP x4	,x5 ,	[sp], #16  \n"\
"LDP x6	,x7 ,	[sp], #16  \n"\
"LDP x8	,x9 ,	[sp], #16  \n"\
"LDP x10	,x11,	[sp], #16  \n"\
"LDP x12	,x13,	[sp], #16  \n"\
"LDP x14	,x15 ,	[sp], #16  \n"\
"LDP x16	,x17 ,	[sp], #16  \n"\
"LDP x18	,x19 ,	[sp], #16  \n"\
"LDP x20	,x21 ,	[sp], #16  \n"\
"LDP x22	,x23 ,	[sp], #16  \n"\
"LDP x24	,x25 ,	[sp], #16  \n"\
"LDP x26	,x27 ,	[sp], #16  \n"\
"LDP x28	,x29 ,	[sp], #16  \n"\
"RET");


/*x1 contains the exception stack*/
/*x0 contains the exception handler struct pointer*/
/*x30 sp -> x0,x1 are stacked on the current stack*/
/*stacked on the exception stack => struct*/
/*return in x1 the context*/
/*return in x0 the exception handler struct pointer*/
__asm(".global EXCEPTION_CONTEXT_INIT \n"\
"EXCEPTION_CONTEXT_INIT: \n"\
"SUB x1,x1,#("str(SIZEOF_CONTEXT_STORAGE_T)")\n"\
"STP x2	,x3,[x1, #(1*16)]\n"/*stacking register*/\
"STP x4	,x5,[x1, #(2*16)]\n"\
"STP x6	,x7,[x1, #(3*16)]\n"\
"STP x8	,x9,[x1, #(4*16)]\n"\
"STP x10,x11,[x1, #(5*16)]\n"\
"STP x12,x13,[x1, #(6*16)]\n"\
"STP x14,x15,[x1, #(7*16)]\n"\
"STP x16,x17,[x1, #(8*16)]\n"\
"STP x18,x19,[x1, #(9*16)]\n"\
"STP x20,x21,[x1, #(10*16)]\n"\
"STP x22,x23,[x1, #(11*16)]\n"\
"STP x24,x25,[x1, #(12*16)]\n"\
"STP x26,x27,[x1, #(13*16)]\n"\
"STP x28,x29,[x1, #(14*16)]\n"\
"LDP x2,x3,[sp], #(+16)\n"/*un stacking the stacked register x30,sp*/\
"STP x2,x3,[x1, #(15*16)]\n"/*putting the register inside the context struct */\
"LDP x2,x3,[sp], #(+16)\n"/*un stacking the stacked register x0,x1*/\
"STP x2,x3,[x1, #(0*16)]\n"/*putting the register inside the context struct*/\
/*original SP is now at its original state when it entered exception*/\
"SUB sp,x1,#16\n"/*changing for a new SP*/\
"STP x29,x30,[sp, #(-16)]!\n"/*stacking x30,x29,x0,x1, to keep it for quiting the function*/\
"STP x0,x1,[sp, #(-16)]!\n"/*x0,x1*/\
"BL bException_CONTEXT_INIT_sub\n"
"LDP x0,x1,[sp], #16\n"/*restoring the stacked register*/\
"LDP x29,x30,[sp], #16\n"/**/\
"RET");

/* this function limits the the amount of ASM to avoid problems*/
/*do everything needed to store the exception context inside the stack*/
void bException_CONTEXT_INIT_sub(bException_handler_t* handler,bContext_storage_t * ctx){
	switch(GET_EL()){
		case 0:
		case 1:
			ctx->pstate.raw = GET_SREG(SPSR_EL1);
			ctx->PC = (void*)GET_SREG(ELR_EL1);
		break;
		case 2:
			ctx->pstate.raw = GET_SREG(SPSR_EL2);
			ctx->PC = (void*)GET_SREG(ELR_EL2);
		break;
		case 3:
			ctx->pstate.raw = GET_SREG(SPSR_EL3);
			ctx->PC =(void*) GET_SREG(ELR_EL3);
		break;
	}
}

/*x0 contains the pointer to the context to restore*/\
/*stack is restored and x30,sp(ignored) x1, and x0 are pushed on it*/ \
__asm(".global EXCEPTION_RESTORE_CONTEXT \n"\
"EXCEPTION_RESTORE_CONTEXT: \n"\
"STP x0,x30,[sp, #(-16)]!\n"/*x0,x30*/\
"BL bException_RESTORE_CONTEXT_sub\n"/* x0 => ctx*/\
"LDP x0,x30,[sp], #16\n"/*restoring the stacked registers*/\
"LDR x2,[x0,#(15*16+8)]\n"/*x2 destintation stack*/\
"LDP x4	,x5,[x0, #(0*16)]\n"/* x0,x1*/\
"STP x4	,x5,[x2, #(-16)]!\n"/* x0,x1*/\
"LDP x4	,x5,[x0, #(30*8)]\n"/* x30,sp*/\
"STP x4	,x5,[x2, #(-16)]!\n"/* 30,sp*/\
"MOV x1,x2\n"/*destination stack(x1) => <x30,sp>|<x0,x1>|*/\
"LDP x2	,x3,[x0, #(1*16)]\n"/*restoring all registers*/\
"LDP x4	,x5,[x0, #(2*16)]\n"\
"LDP x6	,x7,[x0, #(3*16)]\n"\
"LDP x8	,x9,[x0, #(4*16)]\n"\
"LDP x10,x11,[x0, #(5*16)]\n"\
"LDP x12,x13,[x0, #(6*16)]\n"\
"LDP x14,x15,[x0, #(7*16)]\n"\
"LDP x16,x17,[x0, #(8*16)]\n"\
"LDP x18,x19,[x0, #(9*16)]\n"\
"LDP x20,x21,[x0, #(10*16)]\n"\
"LDP x22,x23,[x0, #(11*16)]\n"\
"LDP x24,x25,[x0, #(12*16)]\n"\
"LDP x26,x27,[x0, #(13*16)]\n"\
"LDP x28,x29,[x0, #(14*16)]\n"\
"MOV SP,x1\n"/*destination stack become the current stack*/\
"RET");/*x0 still contains the contains the context*/

void bException_RESTORE_CONTEXT_sub(bContext_storage_t * ctx){
	switch(GET_EL()){
		case 0:
		case 1:
			SET_SREG(SPSR_EL1,ctx->pstate.raw);
			SET_SREG(ELR_EL1,ctx->PC);
		break;
		case 2:
			SET_SREG(SPSR_EL2,ctx->pstate.raw);
			SET_SREG(ELR_EL2,ctx->PC);
		break;
		case 3:
			SET_SREG(SPSR_EL3,ctx->pstate.raw);
			SET_SREG(ELR_EL3,ctx->PC);
		break;
	}
}


void exception_warper(const char* format) {
	//buffer_printf(lbuff,100, "test=%llx\n",3LL);
	//buffer_printf(lbuff,100, "CurrentEL=%llx\n",EL,EL);
	dbg_printf(format, GET_CPUID(), GET_EL());
	uint64_t esr;
	int ec,il,iss;
	switch(GET_EL())
	{
		case 3:
			esr= GET_SREG(ESR_EL3);
			ec = (esr >> 26) & 0x3f;
			il = (esr >> 25) & 0x1;
			iss = (esr & 0x1ffffff);
			dbg_printf("ESR_EL3=%llx\n", esr);
			dbg_printf("ESR_EL3 ec:0x%x,il:0x%x,iss:0x%x\n", ec, il, iss);
			dbg_printf("FAR_EL3=%llx\n", GET_SREG(FAR_EL3));
			dbg_printf("ELR_EL3=%llx\n", GET_SREG(ELR_EL3));
			dbg_printf("SPSR_EL3=%llx\n", GET_SREG(SPSR_EL3));
			if (ec != 0b010001)exit(0);
		case 2:
			esr= GET_SREG(ESR_EL2);
			ec = (esr >> 26) & 0x3f;
			il = (esr >> 25) & 0x1;
			iss = (esr & 0x1ffffff);
			dbg_printf("ESR_EL2=%llx\n", esr);
			dbg_printf("ESR_EL2 ec:0x%x,il:0x%x,iss:0x%x\n", ec, il, iss);
			dbg_printf("FAR_EL2=%llx\n", GET_SREG(FAR_EL2));
			dbg_printf("ELR_EL2=%llx\n", GET_SREG(ELR_EL2));
			dbg_printf("SPSR_EL2=%llx\n", GET_SREG(SPSR_EL2));
			if (ec != 0b010001)exit(0);
		case 1:
			esr= GET_SREG(ESR_EL1);
			ec = (esr >> 26) & 0x3f;
			il = (esr >> 25) & 0x1;
			iss = (esr & 0x1ffffff);
			dbg_printf("ESR_EL1=%llx\n", esr);
			dbg_printf("ESR_EL1 ec:0x%x,il:0x%x,iss:0x%x\n", ec, il, iss);
			dbg_printf("FAR_EL1=%llx\n", GET_SREG(FAR_EL1));
			dbg_printf("ELR_EL1=%llx\n", GET_SREG(ELR_EL1));
			dbg_printf("SPSR_EL1=%llx\n", GET_SREG(SPSR_EL1));
			SET_SREG(ELR_EL1,4+GET_SREG(ELR_EL1));//trying fixing the thing XDDD
			//if (ec != 0b010001)exit(0);
	}
	
	
	//exit(0);
}
void bContext_storage_info(bContext_storage_t* ctx){
	dbg_printf("ctx@%llx\n",ctx);
	for(int i=0; i< 31; i++)
		dbg_printf("\t-X[%i]=%llx\n",i,ctx->X[i]);
	dbg_printf("\t-SP=%llx\n",ctx->SP);
	dbg_printf("\t-pstate=%llx\n",ctx->pstate);
	dbg_printf("\t-PC=%llx\n",ctx->PC);
}
esr_t bException_syndrome(){
	switch(GET_EL()){
		
		case 2:
			return (esr_t)GET_SREG(ELR_EL2);
		break;
		case 3:
			return (esr_t)GET_SREG(ELR_EL3);
		break;
		default:
		case 1:
			return (esr_t)GET_SREG(ELR_EL1);
		break;
	}
}

EXCEPTION_HANDLER_TEXT(EXCEPTION_SOURCE_TEXT,EXCEPTION_SOURCE_TEXT_handler);

#ifndef __INTELLISENSE__ 

DEFAULT_EXECPT(default_EL0_Sync, EL0, Sync)
DEFAULT_EXECPT(default_EL0_IRQ, EL0, IRQ)
DEFAULT_EXECPT(default_EL0_FIQ, EL0, FIQ)
DEFAULT_EXECPT(default_EL0_SError, EL0, SError)
DEFAULT_EXECPT(default_ELX_Sync, ELX, Sync)
DEFAULT_EXECPT(default_ELX_IRQ, ELX, IRQ)
DEFAULT_EXECPT(default_ELX_FIQ, ELX, FIQ)
DEFAULT_EXECPT(default_ELX_SError, ELX, SError)
DEFAULT_EXECPT(default_64_Sync, LOWER_EL64, Sync)
DEFAULT_EXECPT(default_64_IRQ, LOWER_EL64, IRQ)
DEFAULT_EXECPT(default_64_FIQ, LOWER_EL64, FIQ)
DEFAULT_EXECPT(default_64_SError, LOWER_EL64, SError)
DEFAULT_EXECPT(default_32_Sync, LOWER_EL32, Sync)
DEFAULT_EXECPT(default_32_IRQ, LOWER_EL32, IRQ)
DEFAULT_EXECPT(default_32_FIQ, LOWER_EL32, FIQ)
DEFAULT_EXECPT(default_32_SError, LOWER_EL32, SError);

bException_table_t default_EL0_et = { default_EL0_Sync,default_EL0_IRQ,default_EL0_FIQ,default_EL0_SError };
bException_table_t default_ELX_et = { default_ELX_Sync,default_ELX_IRQ,default_ELX_FIQ,default_ELX_SError };
bException_table_t default_64_et = { default_64_Sync,default_64_IRQ,default_64_FIQ,default_64_SError };
bException_table_t default_32_et = { default_32_Sync,default_32_IRQ,default_32_FIQ,default_32_SError };

bException_table2_t DEFAULT_EXCEPTION_TABLE = {&default_EL0_et,&default_ELX_et,&default_64_et,&default_32_et};

__asm(".global DEFAULT_EXCEPTION_TABLE_BADDR\n .align 10 \n DEFAULT_EXCEPTION_TABLE_BADDR: \n");
EXECPTION_TABLE2(DEFAULT_EXCEPTION_TABLE);





#endif

