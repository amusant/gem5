#include "basic_exception.h"
#include <stdlib.h>
#include "basic_kernel_def.h"
#include "aarch64_tools.h"
#include <string.h>
#include <stdint.h>

//*******************************************
//CONTEXT and exception
//*******************************************
//TODO to store thread information using TPIDR_EL3,TPIDR_EL2,TPIDR_EL1
//REGISTER_DEFINITION_MACRO


#define RESTORE_REG(ctx) \
        x30=ctx->X[30];\
        x29=ctx->X[29];\
        x28=ctx->X[28];\
        x27=ctx->X[27];\
        x26=ctx->X[26];\
        x25=ctx->X[25];\
        x24=ctx->X[24];\
        x23=ctx->X[23];\
        x22=ctx->X[22];\
        x21=ctx->X[21];\
        x20=ctx->X[20];\
        x19=ctx->X[19];\
        x18=ctx->X[18];\
        x17=ctx->X[17];\
        x16=ctx->X[16];\
        x15=ctx->X[15];\
        x14=ctx->X[14];\
        x13=ctx->X[13];\
        x12=ctx->X[12];\
        x11=ctx->X[11];\
        x10=ctx->X[10];\
        x9=ctx->X[9];\
        x8=ctx->X[8];\
        x7=ctx->X[7];\
        x6=ctx->X[6];\
        x5=ctx->X[5];\
        x4=ctx->X[4];\
        x3=ctx->X[3];\
        x2=ctx->X[2];\
        x1=ctx->X[1];\
        x0=ctx->X[0];

#define CTX_TO_REG_STACK_FRAME(ctx) \
	__asm("STR %0,[%1,#-8]!"::"r"(ctx->X[30]),"r"(ctx->SP));\
	for(register int i=28;i>=0;i-=2){\
		__asm("STP %0,%1,[%2,#-16]!"::"r"(ctx->X[i]),"r"(ctx->X[i+1]),"r"(ctx->SP));\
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

	if ((ctx->pstate.info.SPSel) && dest_el != EL && dest_el < 3) {//SPSel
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



		__asm("MOV SP,%0\n"\
		"BL  RESTORE_REG_FRAME\n"\
			"LDR x30 ,[sp,#8]\n"\
			"MOV sp,x30\n"\
			"LDR x30 ,[sp,#-16]\n"/*the addr just 2 slot above the stack (sp-16) has to contains x30 => str */\
			"ERET"::"r"(PHYS_TO_VIRT(ctx->SP)));//bye bye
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







//first stage of the function i'm protecting every thing that is corrupted just by moving data
/*
__asm(".global STORE_CONTEXT_REG\n .align 4\n"\
"STORE_CONTEXT_REG:"\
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
"RET"\
);

__asm(".global RESTORE_CONTEXT_REG\n .align 4\n"\
"RESTORE_CONTEXT_REG:"\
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
"RET"\
);

__asm(".global STORE_REG_FRAME \n"\
		"STORE_REG_FRAME: \n"\
		"STP x0		,x1 ,	[sp, #-16]! \n"\
		"STP x2		,x3 ,	[sp, #-16]! \n"\
		"STP x4		,x5 ,	[sp, #-16]! \n"\
		"STP x6		,x7 ,	[sp, #-16]! \n"\
		"STP x8		,x9 ,	[sp, #-16]! \n"\
		"STP x10	,x11,	[sp, #-16]! \n"\
		"STP x12	,x13,	[sp, #-16]! \n"\
		"STP x14	,x15 ,	[sp, #-16]! \n"\
		"STP x16	,x17 ,	[sp, #-16]! \n"\
		"STP x18	,x19 ,	[sp, #-16]! \n"\
		"STP x20	,x21 ,	[sp, #-16]! \n"\
		"STP x22	,x23 ,	[sp, #-16]! \n"\
		"STP x24	,x25 ,	[sp, #-16]! \n"\
		"STP x26	,x27 ,	[sp, #-16]! \n"\
		"STP x28	,x29 ,	[sp, #-16]! \n"\
		"RET");
__asm(".global RESTORE_REG_FRAME \n"\
		"RESTORE_REG_FRAME: \n"\
		"LDP x28	,x29 ,	[sp], #16 \n"\
		"LDP x26	,x27 ,	[sp], #16 \n"\
		"LDP x24	,x25 ,	[sp], #16 \n"\
		"LDP x22	,x23 ,	[sp], #16 \n"\
		"LDP x20	,x21 ,	[sp], #16 \n"\
		"LDP x18	,x19 ,	[sp], #16 \n"\
		"LDP x16	,x17 ,	[sp], #16 \n"\
		"LDP x14	,x15 ,	[sp], #16 \n"\
		"LDP x12	,x13,	[sp], #16 \n"\
		"LDP x10	,x11,	[sp], #16 \n"\
		"LDP x8		,x9 ,	[sp], #16 \n"\
		"LDP x6		,x7 ,	[sp], #16 \n"\
		"LDP x4		,x5 ,	[sp], #16 \n"\
		"LDP x2		,x3 ,	[sp], #16 \n"\
		"LDP x0		,x1 ,	[sp], #16 \n"\
		"RET" );

*/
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

/*
void store_context_sub(void* reg_frame, size_t pstate, void* bu_sp, bContext_storage_t* ctx) {
	//this function link with the contest storage struct (i don't make the assumption on the way it's store
	ctx->pstate.raw = pstate;//corruptible register can be used here
	ctx->FPSR = GET_SREG(FPSR);
	ctx->FPCR = GET_SREG(FPCR);
	x23 = (size_t)reg_frame;//in x23
	for (int i=0; i < 16; i++) {
		__asm("LDP x21	,x22 ,	[x23], #16 \n");//x2*i x2*i+1
		ctx->X[(2 * i) % 31] = x21;
		ctx->X[(2 * i + 1) % 31] = x22;
	}
	//everything si now stored in the context_storage_t
	ctx->PC = BAD_ADDR;
	ctx->SP = (size_t)bu_sp;

}
*/



/*
void bContext_restore(bContext_storage_t* ctx) {
	SET_SREG(FPCR, ctx->FPCR);
	SET_SREG(FPSR, ctx->FPSR);

	if (ctx->PC != BAD_ADDR) {
		RESTORE_REG(ctx)

	}
	else {
		RESTORE_REG(ctx)
	}

}
*/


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
			dbg_printf("SPSR_EL1=%llx\n", GET_SREG(SPSR_EL1));
			if (ec != 0b010001)exit(0);
	}
	
	
	//exit(0);
}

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

bException_table2_t DEFAULT_EXCEPTION_TABLE = { &default_EL0_et,&default_ELX_et,&default_64_et,&default_32_et };

__asm(".global DEFAULT_EXCEPTION_TABLE_BADDR\n .align 4 \n DEFAULT_EXCEPTION_TABLE_BADDR: .align 4\n");
EXECPTION_TABLE2(DEFAULT_EXCEPTION_TABLE);
#endif

