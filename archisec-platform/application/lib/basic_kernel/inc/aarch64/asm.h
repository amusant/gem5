#pragma once
#define asm __asm
#define str1(x) #x
#define str(x) str1(x)

#define ALL_REGISTER_CLOBBERED \
"x0","x1","x2","x3","x4","x5","x6","x7","x8","x9","x10",\
"x11","x12","x13","x14","x15","x16","x17","x18","x19","x20",\
"x21","x22","x23","x24","x25","x26","x27","x28","x29","x30"
/*
 * Stack pushing/popping (register pairs only). Equivalent to store decrement
 * before, load increment after.
 */

asm(".macro	push, xreg1, xreg2\n"
	"stp	\\xreg1, \\xreg2, [sp, #-16]!\n"
	".endm\n"
	".macro	pop, xreg1, xreg2\n"
	"ldp	\\xreg1, \\xreg2, [sp], #16\n"
	".endm\n");
/*
 * Enable and disable interrupts.
 */
asm(".macro	disable_irq\n"
	"msr	daifset, #2\n"
	".endm\n"
	".macro	enable_irq\n"
	"msr	daifclr, #2\n"
	".endm\n");
/*
 * Save/disable and restore interrupts.
 */
asm(".macro	save_and_disable_irqs, olddaif\n"
	"mrs	\\olddaif, daif\n"
	"disable_irq\n"
	".endm\n"
    ".macro	restore_irqs, olddaif\n"
	"msr	daif, \\olddaif\n"
	".endm \n");
/*
 * Enable and disable debug exceptions.
 */
asm(".macro	disable_dbg\n"
	"msr	daifset, #8\n"
	".endm\n"
	".macro	enable_dbg\n"
	"msr	daifclr, #8\n"
	".endm\n"
	".macro	disable_step, tmp\n"
	"mrs	\\tmp, mdscr_el1\n"
	"bic	\\tmp, \\tmp, #1\n"
	"msr	mdscr_el1, \tmp\n"
	".endm\n"
	".macro	enable_step, tmp\n"
	"mrs	\\tmp, mdscr_el1\n"
	"orr	\\tmp, \\tmp, #1\n"
	"msr	mdscr_el1, \\tmp\n"
	".endm\n"
	".macro	enable_dbg_if_not_stepping, tmp\n"
	"mrs	\\tmp, mdscr_el1\n"
	"tbnz	\\tmp, #0, 9990f\n"
	"enable_dbg\n"
"9990:\n"
	".endm\n");

#define CALL_ASM_METHOD(_method) __asm("BL " str(_method) :::ALL_REGISTER_CLOBBERED )
