/* The Operating System (TOS) */

#include <tos/region.h>
#include <tos/stddef.S>

	.equ	TOS_VERSION, 0x0162	/* <major><minor> in BCD */
	.equ	TOS_RELEASE, 0x01011990	/* <month><day><year> in BCD */

	.equ	TOS_REGION_SE, (TOS_COUNTRY_SE << 1) | TOS_PAL

	.text

	/*
	 * The first 8 bytes of the ROM are mirrored at address zero:
	 *
	 *  $000 reset: initial supervisor stack pointer (SSP)
	 *  $004 reset: initial program counter (PC)
	 *
	 *  The SSP is repurposed to contain a bra.s instruction and
	 *  the TOS version.
	 */
	.globl	_rom
_rom:	bra.s	.reset
	.dc.w	TOS_VERSION
	.dc.l	.reset

	.dc.l	0		/* FIXME: Base of OS */
	.dc.l	0		/* FIXME */
	.dc.l	0		/* Reserved */
	.dc.l	0		/* FIXME */
	.dc.l	TOS_RELEASE
	.dc.w	TOS_REGION_SE
	.dc.w	0		/* FIXME: TOS release date in GEMDOS format */
	.dc.l	0		/* FIXME */
	.dc.l	0		/* FIXME */
	.dc.l	0		/* FIXME */
	.dc.l	0		/* FIXME */

.reset:	move	#0x2700,sr	/* Disable interrupts */
	lea	_usp_top,sp
	move	sp,%usp		/* Set a valid user stack pointer */
	lea	_ssp_top,sp	/* Set a valid supervisor stack pointer */
	move.b	#0x40,0xfffa17	/* Set MFP exception vector base, SEI=0 */

	/* Halt on exception vectors */
	move.l	#0x8,a1
.0:	move.l	#.halt,(a1)+
	cmp.l	#0x64,a1
	bne.s	.0

	/* Ignore other exceptions */
.1:	move.l	#.ignore,(a1)+
	cmp.l	#0x140,a1
	bne.s	.1

	/*
	 * Initially disable noise and tone in IOMIX PSG register as some
	 * SNDH files are known to inadvertently play sounds otherwise.
	 */
	move.l	#0x07003f00,0xffff8800.w

	/* Install GEMDOS and XBIOS vectors */
	move.l	#.gemdos,0x84
	move.l	#.xbios,0xb8

	/* Install VBL and timer A, B, C and D vectors */
	move.l	#vbl_exception,0x70
	move.l	#timer_a_exception,0x134
	move.l	#timer_b_exception,0x120
	move.l	#timer_c_exception,0x114
	move.l	#timer_d_exception,0x110

	move.l	d2,-(sp)	/* uint32_t timer */
	move.l	d1,-(sp)	/* uint32_t track */
	move.l	a0,-(sp)	/* void *sndh */
	move.l	d0,-(sp)	/* size_t size */
	jsr	start
	sub.l	#16,sp

.halt:	stop	#0x2700
	bra.s	.halt

.ignore:
	rte

.macro	trap	name
.\name:
	/*
	 * BIOS, GEMDOS and XBIOS clobber d0-d2/a0-a2 and save d3-d7/a3-a7.
	 * C calling convention clobbers d0-d1/a0-a1 and saves d2-d7/a2-a7.
	 *
	 * All return in d0, and C calling convention may also return in a0.
	 */
	move.l	sp,-(sp)
	addq.l	#6,(sp)		/* skip SR and PC saved by the trap */
	jsr	\name\()_trap
	addq.l	#4,sp
	rte
.endm

	trap gemdos
	trap xbios
