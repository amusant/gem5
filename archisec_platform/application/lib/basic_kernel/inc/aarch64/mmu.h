#include "aarch64/registers.h"

#define CLEAN_TLB(){\
    __asm volatile("isb\n DSB SY\n");\
    __asm volatile("tlbi vmalle1is\n isb\n DSB SY\n");}


#define DISABLE_MMU_EL(EL) {\
    register int temp_EL=EL;__asm volatile("isb\n DSB SY\n");\
    switch(temp_EL){\
        case 0:\
        case 1:\
        AND_SREG(SCTLR_EL1,~SCTLR_MMU);\
        break;\
        case 2:\
        AND_SREG(SCTLR_EL2,~SCTLR_MMU);\
        break;\
        case 3:\
        AND_SREG(SCTLR_EL3,~SCTLR_MMU);\
        break;\
    }\
__asm volatile("tlbi vmalle1is\n isb\n DSB SY\n");}

#define ENABLE_MMU_EL(EL) {\
    register int temp_EL=EL;__asm volatile("isb\n DSB SY\n");\
    switch(temp_EL){\
        case 0:\
        case 1:\
        OR_SREG(SCTLR_EL1,SCTLR_MMU);\
        break;\
        case 2:\
        OR_SREG(SCTLR_EL2,SCTLR_MMU);\
        break;\
        case 3:\
        OR_SREG(SCTLR_EL3,SCTLR_MMU);\
        break;\
    }\
__asm volatile("tlbi vmalle1is\n isb\n DSB SY\n");}
#define IS_MMU_ENABLED_EL(EL) ( ((int)EL==3)?\
    (GET_SREG(SCTLR_EL3)&SCTLR_MMU)\
    :\
    (((int)EL)==2)?\
    (GET_SREG(SCTLR_EL2)&SCTLR_MMU)\
    :\
    (((int)EL)==1 || ((int)EL)==0)?\
    (GET_SREG(SCTLR_EL1)&SCTLR_MMU)\
    :\
    FALSE\
    )

#define ENABLE_CACHE_EL(EL,ICACHE) {\
    register int temp_EL=EL;__asm volatile("isb\n DSB SY\n");\
    switch(temp_EL){\
        case 0:\
        case 1:\
        OR_SREG(SCTLR_EL1,SCTLR_CACHE | ((ICACHE)?SCTLR_ICACHE:0));\
        break;\
        case 2:\
        OR_SREG(SCTLR_EL2,SCTLR_CACHE| ((ICACHE)?SCTLR_ICACHE:0));\
        break;\
        case 3:\
        OR_SREG(SCTLR_EL3,SCTLR_CACHE| ((ICACHE)?SCTLR_ICACHE:0));\
        break;\
    }\
__asm volatile("tlbi vmalle1is\n isb\n DSB SY\n");}

#define DISABLE_CACHE_EL(EL) {\
    register int temp_EL=EL;__asm volatile("isb\n DSB SY\n");\
    switch(temp_EL){\
        case 0:\
        case 1:\
        AND_SREG(SCTLR_EL1,~(SCTLR_CACHE| SCTLR_ICACHE)));\
        break;\
        case 2:\
        AND_SREG(SCTLR_EL2,~(SCTLR_CACHE| SCTLR_ICACHE));\
        break;\
        case 3:\
        AND_SREG(SCTLR_EL3,~(SCTLR_CACHE| SCTLR_ICACHE));\
        break;\
    }\
__asm volatile("tlbi vmalle1is\n isb\n DSB SY\n");}


#define ENABLE_CURRENT_MMU(SP_UPDATE) {\
    register size_t r0=SP_UPDATE;\
    ENABLE_MMU_EL(GET_EL());\
    asm volatile("MOV SP,%0"::"r"(r0));\
    }
