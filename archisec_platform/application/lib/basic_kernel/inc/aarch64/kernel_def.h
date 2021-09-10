#pragma once
#include <stddef.h>
//*******************************
//SCTLR, System Translation Control Register
//*******************************
#define SCTLR_MMU 1 //(M) MMU Enable
#define SCTLR_ALIGN 0x2 //(A) Enable alignment fault checking
#define SCTLR_CACHE 0x4 // (C) Enable Cache
#define SCTLR_SP_ALIGN 0x8 //(SA) Enable SP alignement check
#define SCTLR_nAA (1<<6) //ARMv8.4-LSE
#define SCTLR_EOS (1<<11) //Exception Exit is Context Synchronizing
#define SCTLR_ICACHE (1<<12)//(I)Instruction Cachability
#define SCTLR_EnDB (1<<13) //Armv8.3
#define SCTLR_WXN (1<<19) // Write enable imply Execute never ( anti vers?)
#define SCTLR_IESB (1<<21)//ARMv8.2-IESB
#define SCTLR_EIS (1<<22)//Armv8.5: Exception entry is a context synchronization event (to this EL)
#define SCTLR_EE (1<<25)//Endianess of Tablewalk, 1 is big indian (how are interpreted adresses  (PA) on the table)
#define SCTLR_EnDA (1<<27)//Armv8.3
#define SCTLR_EnIB (1<<30)//EnIB
#define SCTLR_EnIA (1LL<<31)//EnIA
#define SCTLR_BT (1ll<<36)//ARMv8.5-BTI
#define SCTLR_ITFSB (1LL<<37)//ARMv8.5-MemTag 
#define SCTLR_TCF_Except (1LL<<40)//ARMv8.5-MemTag 
#define SCTLR_TCF_Accu (2LL<<40)//ARMv8.5-MemTag 
#define SCTLR_ATA (1LL << 43) //ARMv8.5-MemTag 
#define SCTLR_DSSBS (1LL<<44)

//EL1
#define SCTLR_SA0 0x10 //SP Alignment check enable for EL0.
#define SCTLR_CP15BEN (1<<5)//Enable DMB, DSB, and ISB at EL0
#define SCTLR_ITD (1<<7)//AARCH32(EL0)=>disbale some instruction
#define SCTLR_SED (1<<8)//AARCH32(EL0)
#define SCTLR_UMA (1<<9)//AARCH64(EL0) User Mask Access(DAIF: interuption mask) 
#define SCTLR_EnRCTX (1<<10) //AArch32(El0)=>enable some instruction
#define SCTLR_DZE (1<<14) //AArch64(EL0)=> don't trap DC ZVA
#define SCTLR_UCT (1<<15)//AArch64(EL0)=>don't trap acces to CTR_EL0
#define SCTLR_nTWI (1<<16) //Don't Traps EL0 execution of WFI instructions to EL2,
#define SCTLR_nTWE (1<<18) //Don't Traps EL0 execution of WFE instructions to EL2,
#define SCTLR_TSCXT (1<<20) //AArch64(EL0)=> trap acces to  SCXTNUM_EL0 (=>SW context register :use to label branch predictor state)
#define SCTLR_SPAN (1<<23) //PAN(Privileged Access Neve) bit is not set when taking an exception to EL1
#define SCTLR_E0E (1<<24)//Endianess of Tablewalk at EL0 ,1 is big indian (how are interpreted adresses  (PA) on the table)
#define SCTLR_UCI (1<<26)//Don't Trap Cache maintenance instruction at EL0
#define SCTLR_nTLSMD (1<<28)//ARMv8.2-LSMAOC (protect device memory from mulitple load and store)
#define SCTLR_LSMAOE (1LL<<29)//ARMv8.2-LSMAOC
#define SCTLR_BT0 (1LL<<35)//ARMv8.5-BTI like BT but only at EL0
#define SCTLR_TCF0_Except (1LL<<38)//ARMv8.5-MemTag like TCF but only at El0
#define SCTLR_TCF0_Accu (2LL<<38)//ARMv8.5-MemTag like TCF but only at EL0
#define SCTLR_ATA0 (1LL << 42) //ARMv8.5-MemTag like ATA but only at EL0

//*******************************
//SCR_EL3, Secure Configuration Register
//*******************************
#define SCR_NSECURE 0x1//(NS)EL0 and EL1 are not secure (EL2 secure=EEL2&!NS)
#define SCR_IRQ 0x2//IRQ are trap from all the level below at EL3
#define SCR_FIQ 0x4//IRQ are trap from all the level below at EL3
#define SCR_EA 0x8//SERROR et External Abort are from all the level below at EL3
#define SCR_SMD (1<<7) //Disable SMC instruction at all level but EL0
#define SCR_HCE (1<<8) //Enable HVC instructions 
#define SCR_SIF (1<<9) //No Execution from Unsafe memory (instruction fetch are disable in memory not label as secure => Table entry)
#define SCR_AARCH64 (1<<10) //(RW) 	The next lower level is AArch64.
#define SCR_ST (1<<11) //protect the Counter-timer Physical Secure time from EL1 access
#define SCR_TWI (1<<12) //Trap WFI instruction from all state below
#define SCR_TWE (1<<13) //Trap WFE instruction from all state below
#define SCR_SecureEL2 (1<<18)//(EEL2)enable secure EL2
//MemTag
//*******************************
//HCR_EL2, Secure Configuration Register
//*******************************
#define HCR_Stage2Trans 0x1//(VM) Enables stage 2 address translation for the EL1&0 
#define HCR_SWIO 0x2 //enable "Invalidating is cleaning" at EL1
#define HCR_PTW 0x4 //Protected Table Walk. no TLB for stage 1 page walk
#define HCR_FMO 0x8 //FIQ trap at EL2 (unless trap at EL3)
#define HCR_IMO (1<<4) //IRQ trap at EL2 (unless trap at EL3)
#define HCR_AMO (1<<5) //SError trap at EL2 (unless trap at EL3)

#define HCR_VF (1<<6) //Trapped a FIQ with HCR_FMO
#define HCR_VI (1<<7) //Trapped a IRQ with HCR_IMO
#define HCR_VSE (1<<8) //Trapped a SError with HCR_AMO
//HCR_BSU
#define HCR_BSU_InSh (1<<10) //Inner Shareable. Sharibility of barrier instruction (EL0 EL1)
#define HCR_BSU_OutSh (1<<11) //Outer Shareable. Sharibility of barrier instruction (EL0 EL1)
#define HCR_BSU_FS (0x3<<10) //FulSystem Sharibility of barrier instruction (EL0 EL1)

#define HCR_DC (1<<12) //Default Cachabiility (MMU is forced disbale in EL1)
#define HCR_TWI (1<<13) //Trap WFE to EL1
#define HCR_TWE (1<<14) //Trap WFE to EL2
#define HCR_TID0 (1<<15) //Trap ID group 0 to EL2
#define HCR_TID1 (1<<16)//Trap ID group 1 to EL2
#define HCR_TID2 (1<<17)//Trap ID group 2 to EL2
#define HCR_TID3 (1<<18)//Trap ID group 3 to EL2
#define HCR_TSC (1<<19)//Trap SMC instruction to EL2
#define HCR_TIDCP (1<<20)//Trap IMPLEMENTATION DEFINED functionality. ???????
#define HCR_TACR (1<<21)//Auxiliary register trap
#define HCR_TSW (1<<22)//Trap cahe maintenance that operate by Set/Way to EL2
#define HCR_TPCP (1<<23)//Trap cache maintenance to point of Coherency to EL2
#define HCR_TPU (1<<24)//Trap cache maintenance to Point of Unification to EL2
#define HCR_TTLB (1<<25)//v8.4 TLBI (trap TLB maintenance)
#define HCR_TVM (1<<26)//Traps EL1 writes to the virtual memory control registers to EL2
#define HCR_TGE (1<<27)//Trap General Exceptions, from EL0.
#define HCR_TDZ (1<<28)//Trap DC ZVA
#define HCR_HCD (1<<29)//Disable HVC
#define HCR_TRVM (1LL<<30)//Trap reads of the virtual memory control registers to EL2 (when EL2 is secure)
#define HCR_AArch64 (1LL<<31)//(RW) Lower level are Arch64(EL2 need to be secure for this bit to have an effect)
#define HCR_CD (1LL<<32)//(if VM(HCR_Stage2Trans) is enable) make any stage 2 translation (for data) to be non-cachable.
#define HCR_ID (1LL<<33)//(if VM(HCR_Stage2Trans) is enable) make any stage 2 translation (for Instruction) to be non-cachable.
#define HCR_E2H (1LL<<34)//v8.1 enable some function to Host an Os at EL2
#define HCR_TLOR (1LL<<35)//v8.1
#define HCR_TERR (1LL<<36)//RAS
#define HCR_TEA (1LL<<37)//route External abort exceptions to EL2 (if not routed to EL3)
#define HCR_MIOCNCE (1LL<<38)//auhorized different sharibility between inner and outer domain
#define HCR_APK (1LL<<40)//v8.3 Pauth
#define HCR_API (1LL<<41)//v8.3 Pauth
#define HCR_NV (1LL<<42)//v8.4 NV
#define HCR_NV1 (1LL<<43)//v8.3-4 NV
#define HCR_AT (1LL<<44)//v8.3 NV
#define HCR_NV2 (1LL<<45)//v8.4 NV
#define HCR_FWB (1LL<<46)//v8.4 
#define HCR_FIEN (1LL<<47)//v8.4 (Fault Injection)
#define HCR_TID4 (1LL<<49)//v8.2 EVT
#define HCR_TICAB (1LL<<50)//v8.2 EVT
#define HCR_TOCU (1LL<<52)//v8.2 EVT
#define HCR_ENSCXT (1LL<<53)//CSV3
#define HCR_TTLBIS (1LL<<54)//v8.2 EVT
#define HCR_TTLBOS (1LL<<55)//v8.2 EVT
#define HCR_ATA (1LL<<56)//MemTag
#define HCR_DCT (1LL<<57)//MemTag

//**********************************************************
//MAIR configuration
//***********************************************************

#define MAIR_IDX7_MASK 0xff00000000000000
#define MAIR_IDX6_MASK 0x00ff000000000000
#define MAIR_IDX5_MASK 0x0000ff0000000000
#define MAIR_IDX4_MASK 0x000000ff00000000
#define MAIR_IDX3_MASK 0x00000000ff000000
#define MAIR_IDX2_MASK 0x0000000000ff0000
#define MAIR_IDX1_MASK 0x000000000000ff00
#define MAIR_IDX0_MASK 0x00000000000000ff

#define MAIR_TE(IDX,V) (((V)&0xFFLL)<<(IDX*8))
//Device MEM
//G: Gathering (merging request)
//R: Reordering
//E: Early-acknowledge
//n-> Non
#define MAIR_DEV_nGnRnE 0x00 //
#define MAIR_DEV_nGnRE 0x04
#define MAIR_DEV_nGRE 0x08
#define MAIR_DEV_GRE 0x0C

//Normal memory
#define MAIR_MEM_OUT_WT_TRANS_R 0x20//Outer Write-Through Transient Read-allocate
#define MAIR_MEM_OUT_WT_TRANS_W 0x10//Outer Write-Through Transient Write-allocate
#define MAIR_MEM_OUT_WT_TRANS_RW 0x30//Outer Write-Through Transient Write-allocate
#define MAIR_MEM_OUT_NC 0x40 //Normal memory, Outer Non-cacheable
#define MAIR_MEM_OUT_WB_TRANS_RW 0x70 //Normal memory, Outer Write-Back Transient
#define MAIR_MEM_OUT_WB_TRANS_W 0x50 //Normal memory, Outer Write-Back Transient Write-allocate
#define MAIR_MEM_OUT_WB_TRANS_R 0x60 //Normal memory, Outer Write-Back Transient Read-allocate
#define MAIR_MEM_OUT_WT_RW 0xB0 //Normal memory, Outer Write-Through Non-transient
#define MAIR_MEM_OUT_WT_R 0xA0 //Normal memory, Outer Write-Through Non-transient Read-allocate
#define MAIR_MEM_OUT_WT_W 0x90 //Normal memory, Outer Write-Through Non-transient Write-allocate
#define MAIR_MEM_OUT_WB_RW 0xF0 //Normal memory, Outer Write-Back Non-transient
#define MAIR_MEM_OUT_WB_R 0xE0 //Normal memory, Outer Write-Back Non-transient Read-allocate
#define MAIR_MEM_OUT_WB_W 0xD0 //Normal memory, Outer Write-Back Non-transient Write-allocate

#define MAIR_MEM_IN_WT_TRANS_R 0x02//Inner Write-Through Transient Read-allocate
#define MAIR_MEM_IN_WT_TRANS_W 0x01//Inner Write-Through Transient Write-allocate
#define MAIR_MEM_IN_WT_TRANS_RW 0x03//Inner Write-Through 
#define MAIR_MEM_IN_NC 0x04 // Inner Non-cacheable
#define MAIR_MEM_IN_WB_TRANS_RW 0x07 //Inner Write-Back Transient
#define MAIR_MEM_IN_WB_TRANS_W 0x05 //Inner Write-Back Transient Write-allocate
#define MAIR_MEM_IN_WB_TRANS_R 0x06 //Inner Write-Back Transient Read-allocate
#define MAIR_MEM_IN_WT_RW 0x0B //Inner Write-Through Non-transient
#define MAIR_MEM_IN_WT_R 0x0A //Inner Write-Through Non-transient Read-allocate
#define MAIR_MEM_IN_WT_W 0x09 //Inner Write-Through Non-transient Write-allocate
#define MAIR_MEM_IN_WB_RW 0x0F //Inner Write-Back Non-transient
#define MAIR_MEM_IN_WB_R 0x0E //Inner Write-Back Non-transient Read-allocate
#define MAIR_MEM_IN_WB_W 0x0D //Inner Write-Back Non-transient Write-allocate

//**************************
//TCR configuration (EL1, EL2)
//**************************

//memory size 2^(64-TOSZ) => TOSZ=number of bit that must be zero for TTBR0 to be use
#define TCR_T0SZ_MASK 0x3FULL

#define TCR_EPD0 0x80ULL //TTBR0 : Translation fault on TLB miss (if 0 -> table walk is perform)
//INNER cachability for TTBR0

#define TCR_IRGN0_NC 0x000ULL //Inner Non-cacheable
#define TCR_IRGN0_WB_RW 0x100ULL // Inner Write-Back Read-Allocate Write-Allocate Cacheable.
#define TCR_IRGN0_WT_R 0x200ULL // Inner Write-Through Read-Allocate No Write-Allocate Cacheable.
#define TCR_IRGN0_WB_R 0x300ULL//Inner Write-Back Read-Allocate No Write-Allocate Cacheable.

#define TCR_ORGN0_NC 0x000ULL //Outer Non-cacheable
#define TCR_ORGN0_WB_RW 0x400ULL // Outer Write-Back Read-Allocate Write-Allocate Cacheable.
#define TCR_ORGN0_WT_R 0x800ULL // Outer Write-Through Read-Allocate No Write-Allocate Cacheable.
#define TCR_ORGN0_WB_R 0xC00ULL//Outer Write-Back Read-Allocate No Write-Allocate Cacheable.

//Shareability
#define TCR_SH0_NS  0x0000ULL //Non-shareable
#define TCR_SH0_IN  0x3000ULL //Inner Shareable.
#define TCR_SH0_OUT 0x2000ULL //Outer Shareable.

//pagesize (granularity)
#define TCR_TG0_4KB  0x0000ull
#define TCR_TG0_16KB 0x8000ull
#define TCR_TG0_64KB 0x4000ull

//Intermediate Physical Address Size. (Hypervisor)
#define TCR_PS_32 0x00000ull
#define TCR_PS_36 0x10000ull
#define TCR_PS_40 0x20000ull
#define TCR_PS_42 0x30000ull
#define TCR_PS_44 0x40000ull
#define TCR_PS_48 0x50000ull
#define TCR_PS_52 0x60000ull
//Intermediate Physical Address Size.
#define TCR_IPS_32 0x000000000ull
#define TCR_IPS_36 0x100000000ull
#define TCR_IPS_40 0x200000000ull
#define TCR_IPS_42 0x300000000ull
#define TCR_IPS_44 0x400000000ull
#define TCR_IPS_48 0x500000000ull
#define TCR_IPS_52 0x600000000ull
#define TCR_IPS_MASK 0x700000000ull


//TOZ (number of adress bit)
#define TCR_T0SZ_32 0x20ull
#define TCR_T0SZ_48 0x10ull
#define TCR_T0SZ_64 0x00ull
//A1
#define TCR_A1 0x400000ull //TTBR_EL1 define ASID

//TBI0=> Top Byte ignored
#define TCR_TBI0 (1ULL<<37)
//HA=> Update acces flag (acces flag is set when acesing pagetable)
#define TCR_HA (1ULL<<39)
//HD
#define TCR_HD (1ULL << 40)
//HPD0
#define TCR_HPD0 (1ULL << 41)
//HWU059 -> HWU062
#define TCR_HWU059 (1ULL << 43)
#define TCR_HWU060 (1ULL << 44)
#define TCR_HWU061 (1ULL << 45)
#define TCR_HWU062 (1ULL << 46)

typedef union TCR_EL3_S{
 struct {
    unsigned char t0sz : 6,//number of byte for matching table
     : 2,
     irgn0 : 2,//inner cachability (0=>Non, 1=>WB_RW_allocate,2=>WT_R_allocate,3=>WB_R_allocate)
     orgn0 : 2,//outer cachability (0=>Non, 1=>WB_RW_allocate,2=>WT_R_allocate,3=>WB_R_allocate)
     sh0 : 2,//shareability (0=>Non,2=>outer,3=>inner)
     tg0 : 2,//granular (0=>4KB,1=>64KB,2=>16KB)
     ps : 3,// Physical space size 
      : 1,
     tbi : 1,//set => top byte ignore in address calculation
     ha : 1,//set => hardware set access flag
     hd : 1,
      : 1,
     hpd:  1,//set -> disable hierarchical permission (AP, PXN UXN)
     hwu59 : 1,
     hwu60 : 1,
     hwu61 : 1,
     hwu62 : 1,
     tbid: 1,//set -> tbi only apply for data
     tcma : 1,
      : 1,
     ds : 1;
} info;
size_t raw;
} TCR_EL3_t;

typedef union TCR_EL21_S{
 struct {
    unsigned char t0sz : 6,//number of byte for matching table
    :0,
     epd0 : 1,//Translation fault on TLB miss (if 0 -> table walk is perform)
     irgn0 : 2,//inner cachability (0=>Non, 1=>WB_RW_allocate,2=>WT_R_allocate,3=>WB_R_allocate)
     orgn0 : 2,//outer cachability (0=>Non, 1=>WB_RW_allocate,2=>WT_R_allocate,3=>WB_R_allocate)
     sh0 : 2,//shareability (0=>Non,2=>outer,3=>inner)
     tg0 : 2,//granular (0=>4KB,1=>64KB,2=>16KB)
     ts1z : 6,//number of byte for matching table (TTBR1)
     a1 :1,//
     epd1 : 1,//
     irgn1 : 2,//inner cachability (0=>Non, 1=>WB_RW_allocate,2=>WT_R_allocate,3=>WB_R_allocate)
     orgn1 : 2,//outer cachability (0=>Non, 1=>WB_RW_allocate,2=>WT_R_allocate,3=>WB_R_allocate)
     sh1 : 2,//shareability (0=>Non,2=>outer,3=>inner)
     tg1 : 2,//granular (0=>4KB,1=>64KB,2=>16KB)
     ips : 3,// intermediate Physical space size 
      : 1,
     as :1,//0=>8 bit asid, 1=>16bit asid
     tbi0 : 1,//set => top byte ignore in address calculation
     tbi1 : 1,//set => top byte ignore in address calculation
     ha : 1,//set => hardware set access flag
     hd : 1,
     hpd0:  1,//set -> disable hierarchical permission (AP, PXN UXN)
     hpd1:  1,//set -> disable hierarchical permission (AP, PXN UXN)
     hwu059 : 1,
     hwu060 : 1,
     hwu061 : 1,
     hwu062 : 1,
     hwu159 : 1,
     hwu160 : 1,
     hwu161 : 1,
     hwu162 : 1,
     tbid0: 1,//set -> tbi only apply for data
     tbid1: 1,//set -> tbi only apply for data
     nfd0:1,
     nfd1:1,
     e0pd0:1,
     e0pd1:1,
     tcma0 : 1,
     tcma1 : 1,
     ds : 1,
      : 4;
    
} info;
size_t raw;
} TCR_EL21_t;

//size of memory
//AS=> set use the upper bit of TTBR0 et TTBR1

#define TCR_AS  0x1000000000uul

#define TCR_TTBR1(v) ((((((v & 0x3FFFLL) | (0x8000ULL)) << 16) | ((v & TCR_TBI0) << 1LL)) | ((v&TCR_HPD0)<<1LL)) | ((v&(TCR_HWU059|TCR_HWU060|TCR_HWU061|TCR_HWU062))<<4LL))