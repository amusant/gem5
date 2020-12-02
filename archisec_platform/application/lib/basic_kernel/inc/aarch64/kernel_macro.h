

#define CURR_SCTLR() ((GET_EL()==3)?GET_SREG(SCTLR_EL3):((GET_EL()==2)? GET_SREG(SCTLR_EL2):GET_SREG(SCTLR_EL1)))\

#define IS_MMU_ON() (CURR_SCTLR()&0x1)

#define TR_PHYS_ADDR(addr) (IS_MMU_ON()? addr : (unsigned char*)(0x0000ffffffffffffUL&(size_t)addr))
