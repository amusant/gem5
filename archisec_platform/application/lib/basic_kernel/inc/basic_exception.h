#include "aarch64_kernel_def.h"
#include "aarch64_tools.h"
#include "basic_kernel_def.h"


//***********************
//exception and context
//***********************



//context to be saved
typedef struct bContext_storage_S {
	size_t X[31];
	size_t SP;
	pstate_t pstate;//SPSR
	void* PC;//ELR_ELX;


	//floating point register
	size_t FPCR;
	size_t FPSR;
} bContext_storage_t;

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

#define EXECPTION_TABLE0(Sync,IRQ,FIQ,SErr) \
__asm (".align 4\n" \
               "B "str(Sync)"\n" \
               ".space 0x7C\n"\
               "B "str(IRQ)"\n"\
               ".space 0x7C\n"\
               "B "str(FIQ)"\n"\
               ".space 0x7C\n"\
               "B "str(SErr)"\n"\
               ".space 0x7C\n"\
               );

#define EXECPTION_TABLE1(et_struct) \
__asm (".align 4\n"\
			   "NOP \n"\
			   "LDR X0,="str(et_struct)"\n"\
               "LDR X0,[X0,#0]\n"\
               "B X0\n"\
               ".space 0x70\n"\
               "NOP \n"\
			   "LDR X0,="str(et_struct)"\n"\
               "LDR X0,[X0,#8]\n"\
               "B X0\n"\
               "NOP \n"\
			   "LDR X0,="str(et_struct)"\n"\
               "LDR X0,[X0,#16]\n"\
               "B X0\n" \
               ".space 0x70\n"\
               "NOP \n"\
			   "LDR X0,="str(et_struct)"\n"\
               "LDR X0,[X0,#24]\n"\
               "B X0\n"\
               ".space 0x70\n");
#define EXECPTION_TABLE2_id0(exception_table2,i,j) \
__asm (".align 4\n" \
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

//context function
void bContext_restore_in_exception(bContext_storage_t* ctx, int EL);
void bContext_store_exception(bContext_storage_t* ctx, size_t* reg_frame, int EL);
