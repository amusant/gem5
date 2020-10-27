
// Put a 64-bit value with little endianness.
.macro PUT_64B high, low 
.word \low 
.word \high 
.endm

// Create an entry pointing to a next-level table.
.macro TABLE_ENTRY PA, ATTR
PUT_64B   \ATTR, (\PA) + 0x3
.endm

// Create an entry for a 1GB block.
.macro BLOCK_1GB PA, ATTR_HI, ATTR_LO
PUT_64B \ATTR_HI, ((\PA) & 0xC0000000) | \ATTR_LO | 0x1
.endm

// Create an entry for a 2MB block.
.macro BLOCK_2MB PA, ATTR_HI, ATTR_LO
PUT_64B \ATTR_HI, ((\PA) & 0xFFE00000) | \ATTR_LO | 0x1
.endm


.text
	.globl	_start
        
	_start:
		LDR x0,  =0xa0000000;
		MOV sp, x0;
        ldr	x0, =CNTFRQ
        msr	cntfrq_el0, x0
        /*
         * EL3 initialisation
         */
        mrs	x0, CurrentEL
        cmp	x0, #0xc			// EL3?
        b.ne	start_ns			// skip EL3 initialisation

        mov	x0, #0x30			// RES1
        orr	x0, x0, #(1 << 0)		// Non-secure EL1
        orr	x0, x0, #(1 << 8)		// HVC enable
        orr	x0, x0, #(1 << 10)		// 64-bit EL2
        msr	scr_el3, x0

        msr	cptr_el3, xzr			// Disable copro. traps to EL3

        /*
         * Check for the primary CPU to avoid a race on the distributor
         * registers.
         */
        mrs	x0, mpidr_el1
        // ARM MPIDR_EL1 bytes: Aff3 (AArch64), Stuff, Aff2, Aff1, Aff0
        // Test the the MPIDR_EL1 register against 0xff00ffffff to
        // extract the primary CPU.
        ldr x1, =0xff00ffffff
#ifdef GICV3
        and	x2, x0, #0xff // use Aff0 as cpuid for now...
        tst	x0, x1 // check for cpuid==zero
        b.ne	1f // secondary CPU

        ldr	x1, =GIC_DIST_BASE // GICD_CTLR
        mov	w0, #7 // EnableGrp0 | EnableGrp1NS | EnableGrp1S
        str	w0, [x1]


1:      ldr	x1, =GIC_REDIST_BASE + 0x10000 + 0x80 // GICR_IGROUPR0
        // 128K for each redistributor, 256K strided...
        mov	x3, #1 << 18 // GICv4
        mul	x3, x3, x2
        add	x1, x1, x3
        mov	w0, #~0 // Grp1 interrupts
        str	w0, [x1], #4
        b.ne	2f // Only local interrupts for secondary CPUs
        ldr	x1, =GIC_DIST_BASE + 0x84 // GICD_IGROUPR
        str	w0, [x1], #4
        str	w0, [x1], #4
        str	w0, [x1], #4

        /* SRE & Disable IRQ/FIQ Bypass & Allow EL2 access to ICC_SRE_EL2 */
2:      mrs	x10, S3_6_C12_C12_5 // read ICC_SRE_EL3
        orr	x10, x10, #0xf      // enable 0xf
        msr	S3_6_C12_C12_5, x10 // write ICC_SRE_EL3
        isb

        mov	x0, #1
        msr	S3_0_c12_c12_6, x0 // ICC_IGRPEN0_EL1 Enable
        msr	S3_0_C12_C12_7, x0 // ICC_IGRPEN1_EL1 Enable
#else
        tst x0, x1                    // check for cpuid==zero
        b.ne	1f				      // secondary CPU

        ldr	x1, =GIC_DIST_BASE		// GICD_CTLR
        mov	w0, #3				// EnableGrp0 | EnableGrp1
        str	w0, [x1]

1:	ldr	x1, =GIC_DIST_BASE + 0x80	// GICD_IGROUPR
        mov	w0, #~0				// Grp1 interrupts
        str	w0, [x1], #4
        b.ne	2f				// Only local interrupts for secondary CPUs
        str	w0, [x1], #4
        str	w0, [x1], #4

2:	ldr	x1, =GIC_CPU_BASE		// GICC_CTLR
        ldr	w0, [x1]
        mov	w0, #3				// EnableGrp0 | EnableGrp1
        str	w0, [x1]

        mov	w0, #1 << 7			// allow NS access to GICC_PMR
        str	w0, [x1, #4]			// GICC_PMR
#endif

        msr	sctlr_el2, xzr

		MRS x0,PMUSERENR_EL0
		orr x0,x0, #7
		MSR PMUSERENR_EL0,x0
		//start timing
		MRS x0, PMCR_EL0
		orr x0,x0, #7
		MRS x0, PMCR_EL0

		MRS x0, PMCNTENSET_EL0
		orr x0,x0,#(1<<31)
		MRS x0, PMCNTENSET_EL0

        /*
         * Prepare the switch to the EL2_SP1 mode from EL3
         */
        ldr	x0, =start_ns			// Return after mode switch
        mov	x1, #0x3c9			// EL2_SP1 | D | A | I | F
        msr	elr_el3, x0
        msr	spsr_el3, x1
        eret

	start_ns:
        /*
         * Kernel parameters
         */
        mov	x0, xzr
        mov	x1, xzr
        mov	x2, xzr
        mov	x3, xzr

		//***************************************
		//MMU setup (EL2 hypervisor level)
		//**************************************
		LDR X1, =0x3520 // 4GB space 4KB granularity
		// Inner-shareable.
		MSR TCR_EL2, X1 // Normal Inner and Outer Cacheable.
		LDR X1, =0xFF440400 // ATTR0 Device-nGnRnE ATTR1 Device.
		MSR MAIR_EL2, X1 // ATTR2 Normal Non-Cacheable.

		// ATTR3 Normal Cacheable.
		LDR X0, =ttb0_base // ttb0_base must be a 4KB-aligned address.
		MSR TTBR0_EL2, X0
		MRS X0, S3_1_C15_C2_1
		ORR X0, X0, #(0x1 << 6) // The SMP bit.
		MSR S3_1_C15_C2_1, X0
		// Enable caches and the MMU.
		MRS X0, SCTLR_EL2
		ORR X0, X0, #(0x1 << 2) // The C bit (data cache).
		ORR X0, X0, #(0x1 << 12) // The I bit (instruction cache).
           #ifdef ENABLE_MMU
		        ORR X0, X0, #0x1 // The M bit (MMU).
            #endif
		MSR SCTLR_EL2, X0
		DSB SY
		ISB
	   

        mrs	x4, mpidr_el1
        // ARM MPIDR_EL1 bytes: Aff3 (AArch64), Stuff, Aff2, Aff1, Aff0
        // Test the the MPIDR_EL1 register against 0xff00ffffff to
        // extract the primary CPU.
        ldr x1, =0xff00ffffff
        tst x4, x1                    // check for cpuid==zero
        mov x1, xzr                   // load previous 'xzr' value back to x1
        b.eq	2f				      // secondary CPU

        /*
         * Secondary CPUs
         */
        LDR w0,=0xb0000000;
	MOV wsp, w0;
	bl main2
	wfe
	b . //while true

1:	wfe
        ldr	x4, =PHYS_OFFSET + 0xfff8
        ldr     x4, [x4]
        cbz	x4, 1b
        br	x4				// branch to the given address

2:
        /*
         * UART initialisation (38400 8N1)
         */
        ldr	x4, =UART_BASE			// UART base
        mov	w5, #0x10			// ibrd
        str	w5, [x4, #0x24]
        mov	w5, #0xc300
        orr	w5, w5, #0x0001			// cr
        str	w5, [x4, #0x30]

        /*
         * CLCD output site MB
         */
        //ldr	x4, =SYSREGS_BASE
        //ldr	w5, =(1 << 31) | (1 << 30) | (7 << 20) | (0 << 16)	// START|WRITE|MUXFPGA|SITE_MB
        //str	wzr, [x4, #0xa0]		// V2M_SYS_CFGDATA
        //str	w5, [x4, #0xa4]			// V2M_SYS_CFGCTRL

        /*
         * Primary CPU
         */
        //ldr	x0, =PHYS_OFFSET + 0x8000000	 // device tree blob
        //ldr     x6, =PHYS_OFFSET + 0x80000       // kernel start address
        //br	x6




		//passage dans la m�moire RAM
		LDR x0,  =0xa0000000;
		MOV sp, x0;
		bl main
		b .
        .ltorg

		
	.align 12 // 12 for 4KB granule.
	ttb0_base:
		TABLE_ENTRY level2_pagetable, 0
		BLOCK_1GB 0x40000000, 0, 0x74C
		BLOCK_1GB 0x80000000, 0, 0x74C
		BLOCK_1GB 0xC0000000, 0, 0x74C
	
	.align 12 // 12 for 4KB granule.
	level2_pagetable:
	.set ADDR, 0x000 // The current page address.
	.rept 0x50
		BLOCK_2MB (ADDR << 20), 0, 0x74C
		.set ADDR, ADDR+2
	.endr
	.rept 0x150
		BLOCK_2MB (ADDR << 20), 0, 0x740
		.set ADDR, ADDR+2
	.endr


