

#define CURR_SCTLR() ((GET_EL()==3)?GET_SREG(SCTLR_EL3):((GET_EL()==2)? GET_SREG(SCTLR_EL2):GET_SREG(SCTLR_EL1)))\


#define TR_PHYS_ADDR(addr) ((CURR_SCTLR() & 1)? addr : (unsigned char*)(0x0000ffffffffffffUL&(size_t)addr))
