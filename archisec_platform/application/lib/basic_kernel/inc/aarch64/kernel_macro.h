
#include "aarch64/registers.h"

#define TABLE_SELECTION_MASK 0xffff000000000000 //this the default mask for table selection

#define CURR_SCTLR() ((GET_EL()==3)?GET_SREG(SCTLR_EL3):((GET_EL()==2)? GET_SREG(SCTLR_EL2):GET_SREG(SCTLR_EL1)))\

#define IS_MMU_ON() (CURR_SCTLR()&0x1)

#define TR_PHYS_ADDR(addr) (IS_MMU_ON()? addr : (unsigned char*)(0x0000ffffffffffffUL&(size_t)addr))

//remove the TTBR SELECTION BIT
#define TTBR_MASKED_ADDR(addr)  (( __typeof__(addr))(0x0000ffffffffffffUL&(size_t)addr))

#define PHYSIFY_ADDR(addr) (( __typeof__(addr))(0xffff000000000000UL|(size_t)TTBR_MASKED_ADDR(addr)))
//automatically chose between PA and VA (TTBR masks PA)
#define CHOSE_PA_VA(va,pa) (((CURR_SCTLR()&0x1) && GET_EL()<2 )? va:TTBR_MASKED_ADDR(pa))

#define TR_PHYS(addr) CHOSE_PA_VA(PHYSIFY_ADDR(addr),TTBR_MASKED_ADDR(addr))


#define _EL3() ((GET_EL()==3))


