#pragma once
#include "aarch64/kernel_def.h"
#include "aarch64/tools.h"
#include "common_def.h"


//***********************
//exception and context
//***********************



//context to be saved
typedef struct bContext_storage_S {
    /*this part is important and should not change*/
	size_t X[31];
	size_t SP;
    /* from them i don't use this outside of a C function (offset can change)*/
	pstate_t pstate;//SPSR
	char* PC;//ELR_ELX;
	//floating point register
	size_t FPCR;
	size_t FPSR;
} bContext_storage_t;
#define SIZEOF_CONTEXT_STORAGE_T ((31+5)*8)

void bContext_storage_info(bContext_storage_t* ctx);
esr_t bException_syndrome();

/*first exception implementation*/

typedef struct bException_s {
	void* Synchronous;//00
	void* IRQ;//0x80
	void* FIQ;//0x100
	void* SError;//0x180
} bException_table_t;

typedef struct bException2_s {
	bException_table_t* EL0_t;
	bException_table_t* ELX_t;
	bException_table_t* LOWER_EL64_t;
	bException_table_t* LOWER_EL32_t;
} bException_table2_t;

#define EXECPTION_TABLE2_id0(exception_table2,i,j) \
__asm ("\n" \
		"STR x30,  [sp, #-16]!\n"\
		"ADD x30,sp,16  \n"\
		"STR x30,   [sp, #8] \n"\
		"BL  STORE_REG_FRAME\n"\
		"LDR x0,="str(exception_table2)"\n"\
		"LDR x0,[x0, #("str(i*8)")]\n"\
        "LDR x0,[x0, #("str(j*8)")]\n"\
        "BLR x0\n"\
		"BL  RESTORE_REG_FRAME\n"\
		"LDR x30 ,[sp,#8]\n"\
		"MOV sp,x30\n"\
		"LDR x30 ,[sp,#-16]\n"/*the addr just 2 slot above the stack (sp-16) has to contains x30 => str */\
		"ERET\n"\
        ".space 0x4C\n");//0x80 => 0x80-13d*0x4=> 80-34 => 4C
#define EXECPTION_TABLE2_id1(exception_table2,i) \
	EXECPTION_TABLE2_id0(exception_table2,i,0)\
	EXECPTION_TABLE2_id0(exception_table2,i,1)\
	EXECPTION_TABLE2_id0(exception_table2,i,2)\
	EXECPTION_TABLE2_id0(exception_table2,i,3)

#define EXECPTION_TABLE2(exception_table2) \
	EXECPTION_TABLE2_id1(exception_table2,0) \
	EXECPTION_TABLE2_id1(exception_table2,1) \
	EXECPTION_TABLE2_id1(exception_table2,2)\
	EXECPTION_TABLE2_id1(exception_table2,3) 
//table for copy in memory : contains explicitly the symbol it refers to
/*#define EXECPTION_TABLE3(exception_table2,sym)
	asm(".word ")
	EXECPTION_TABLE2_id1(sym,0) \
	EXECPTION_TABLE2_id1(sym,1) \
	EXECPTION_TABLE2_id1(sym,2)\
	EXECPTION_TABLE2_id1(sym,3) */

extern bException_table2_t DEFAULT_EXCEPTION_TABLE;


//************************************************************************************************
//More complex exception
//***************************************************************************************************
#define STACK_REG(reg0,reg1,plus_or_minus) __asm("STP "str(reg0)","str(reg1)", [sp, #("str(plus_or_minus)"16)]!")
#define UNSTACK_REG(reg0,reg1,plus_or_minus) __asm("LDP "str(reg0)","str(reg1)",[sp], #("str(plus_or_minus)"16)")
#define REV_STACK_REG(reg0,reg1,plus_or_minus) __asm("LDP "str(reg0)","str(reg1)",[sp, #("str(plus_or_minus)"16)]!")
#define REV_UNSTACK_REG(reg0,reg1,plus_or_minus) __asm("STP "str(reg0)","str(reg1)",[sp], #("str(plus_or_minus)"16)")
typedef struct bException_text_S bException_text_t;
typedef struct bException_handler_S bException_handler_t;
typedef bContext_storage_t* (*bException_routine_t)(bContext_storage_t* ctx,bException_handler_t* handler ,size_t routine_offset);

typedef struct bException_routine_table_S {//align 10
	bException_routine_t Synchronous;//00
	bException_routine_t IRQ;//0x80
	bException_routine_t FIQ;//0x100
	bException_routine_t SError;//0x180
} bException_routine_table_t;

typedef struct bException_routine_table2_S {//.align 10
	bException_routine_table_t EL0_t;//0x0
	bException_routine_table_t ELX_t;//0x200
	bException_routine_table_t LOWER_EL64_t;//0x400
	bException_routine_table_t LOWER_EL32_t;//0x600
} bException_routine_table2_t;//total size =>0x800

struct bException_handler_S {
    size_t* except_stack;//exception stack (necessary the first entry)
	bException_routine_table2_t* exception_table2;//(necessary the second entry entry)
    bContext_storage_t pending_context;
    bException_text_t* vbar;
}; 

struct bException_text_S {//.align 12(one page) => 4096 == 0x200*8
    size_t text[0x197];//0x197*4
    bException_handler_t* handler[3];//0xA00 <= (addr&~0x7ff)+0x800;
};





bException_handler_t* bException_handler_init(bException_handler_t* uninitialized_handler,void* original_text,void* text_page,void* except_stack,bException_routine_table_t* routine_table);
void bException_handler_set_vbar(bException_handler_t* handler);

#define EXECPTION_HANDLER_1(handler_loc,routine_offset)\
__asm (".align 7");/*0x80 byte for the basic routine*/\
STACK_REG(x0,x1,-);\
__asm("ADD x0,sp,#16");/*not accouting for the pushed register*/\
STACK_REG(x30,x0,-);/*x30,sp[account for the pushed register]*/\
__asm("ADR x0,"str(handler_loc)"");\
__asm("MRS x1, CurrentEL");/*EL */\
__asm("SUB x1,x1,#4");/*EL1=4=>0 ,EL2=8=>4,EL3=12=>8*/\
__asm("LSL x1,x1,#1");/*EL1=>0 ,EL2=4=>8,EL3=8=>16*/\
__asm("LDR x0,[x0,x1]");/*bException_handler_t[(EL-4)*2]*/\
__asm("ADR x1, .");\
__asm("AND x1,x1,#(0xffff000000000000)");/*propagate access*/\
__asm("ORR x0,x1,x0");/*propagate access*/\
__asm("LDR x1,[x0]");/*exception stack*/\
/*x1 contains the exception stack*/\
__asm("ADR x30,1f");\
__asm("LDR x30,[x30]");/*loading function pointer EXCEPTION_CONTEXT_INIT*/\
__asm ("BLR x30");/*bException_handler_t in x0 => the context return in x1 */\
/*bException_handler_t still in x0*/\
__asm("LDR x2,[x0,#8]");/* bException_routine_table2_t */\
__asm("LDR x30,[x2,#("str(routine_offset)")]");/*bException_routine_table2_t+routine_offset*/\
__asm("MOV x3,x1");/* context(x1) -> x3*/\
__asm("MOV x1,x0");/* handler(x0) -> x1*/\
__asm("MOV x0,x3");/* context(x3) -> x0*/\
__asm("MOV x2,#("str(routine_offset)")");\
__asm("BLR x30");/*calling the right routine : x0=context , x1=handler*/\
__asm("ADR x30,2f");\
__asm("LDR x30,[x30]");/*loading function pointer EXCEPTION_RESTORE_CONTEXT*/\
__asm ("BLR x30");/*x0 contains the pointer to the context to restore*/\
/*stack is restored and x30,sp(ignored) x1, and x0 are pushed on it*/ \
/*30 SP x1 x0 are pushed on the current stack*/\
UNSTACK_REG(x30,x0,+);\
UNSTACK_REG(x0,x1,+);\
__asm("eret");\
__asm("1:.8byte EXCEPTION_CONTEXT_INIT");/*store  function symbol allowing code relocation*/\
__asm("2:.8byte EXCEPTION_RESTORE_CONTEXT");

#define EXCEPTION_HANDLER_TEXT(name,handler_var)\
__asm (".global "str(name)"\n .align 10\n "str(name)":");\
EXECPTION_HANDLER_1(handler_var,0);/*EL0_t->Synchronous*/\
EXECPTION_HANDLER_1(handler_var,0x8);/*EL0_t->IRQ*/\
EXECPTION_HANDLER_1(handler_var,0x10);/*EL0_t->FIQ*/\
EXECPTION_HANDLER_1(handler_var,0x18);/*EL0_t->SError*/\
EXECPTION_HANDLER_1(handler_var,0x20);/*ELX_t->Synchronous*/\
EXECPTION_HANDLER_1(handler_var,0x28);/*ELX_t->IRQ*/\
EXECPTION_HANDLER_1(handler_var,0x30);/*ELX_t->FIQ*/\
EXECPTION_HANDLER_1(handler_var,0x38);/*ELX_t->SError*/\
EXECPTION_HANDLER_1(handler_var,0x40);/*LOWER_EL64_t->Synchronous*/\
EXECPTION_HANDLER_1(handler_var,0x48);/*LOWER_EL64_t->IRQ*/\
EXECPTION_HANDLER_1(handler_var,0x50);/*LOWER_EL64_t->FIQ*/\
EXECPTION_HANDLER_1(handler_var,0x58);/*LOWER_EL64_t->SError*/\
EXECPTION_HANDLER_1(handler_var,0x60);/*LOWER_EL32_t->Synchronous*/\
EXECPTION_HANDLER_1(handler_var,0x68);/*LOWER_EL32_t->IRQ*/\
EXECPTION_HANDLER_1(handler_var,0x70);/*LOWER_EL32_t->FIQ*/\
EXECPTION_HANDLER_1(handler_var,0x78);/*LOWER_EL32_t->SError*/\
__asm(".global " str(handler_var)"\n .align 3\n" str(handler_var)":.word 0\n .word 0");/*EL_1*/\
__asm(".word 0\n .word 0");/*EL_2*/\
__asm(".word 0\n .word 0");/*EL_3*/

//context function
bContext_storage_t bContext_storage_t_NULL();
void bContext_restore_in_exception(bContext_storage_t* ctx, int EL);
void bContext_store_exception(bContext_storage_t* ctx, size_t* reg_frame, int EL);
void bContext_restore_after_exception(bContext_storage_t* ctx, int EL);
