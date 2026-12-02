#include "xparameters.h"

.global _boot
.global __stack
.global freertos_risc_trap_handler

.section .text.init,"ax"

_boot:
    /* FIXME: Initialize mtvec CSR to _trap_handler */
    la	    t0, freertos_risc_v_trap_handler
    csrw	mtvec, t0
    csrwi   mstatus, 0
    csrwi   mie, 0

    /* Enable interrupts (taken from riscv_enable_interrupts.S in xilinx-bsp) */
    /* Read the mie CSR register */
    csrr	t1, mie
    /* Set the mie interrupt enable bits MEIE (bit 11), MTIE (bit 7), and MSIE (bit 3) */
    li	t2, 0x888
    or	t1, t1, t2
    /* Save the mie CSR register */
    csrw	mie, t1
    /* Set the mstatus interrupt enable bit MIE (bit 3) */
    csrsi	mstatus, 0x8
    /* Initialize processor registers to 0 */
    addi    x1,  x0, 0
    addi	x3,  x0, 0
    addi	x4,  x0, 0
    addi	x5,  x0, 0
    addi	x6,  x0, 0
    addi	x7,  x0, 0
    addi	x8,  x0, 0
    addi	x9,  x0, 0
    addi	x10, x0, 0
    addi	x11, x0, 0
    addi	x12, x0, 0
    addi	x13, x0, 0
    addi	x14, x0, 0
    addi	x15, x0, 0
    addi	x16, x0, 0
    addi	x17, x0, 0
    addi	x18, x0, 0
    addi	x19, x0, 0
    addi	x20, x0, 0
    addi	x21, x0, 0
    addi	x22, x0, 0
    addi	x23, x0, 0
    addi	x24, x0, 0
    addi	x25, x0, 0
    addi	x26, x0, 0
    addi	x27, x0, 0
    addi	x28, x0, 0
    addi	x29, x0, 0
    addi	x30, x0, 0
    addi	x31, x0, 0

    /* Initialize stack pointer */
    .option push
    .option norelax
    la	    sp, __stack
    .option pop
    sw	    zero, 0 (sp)	/* Initialize argc to zero */
    j 	    _start		    /* jump to C startup code */

.align 2
.Ldone:	j	.Ldone		/* We should only get here for unhandled traps*/

.end


