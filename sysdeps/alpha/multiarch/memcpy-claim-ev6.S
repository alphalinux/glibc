/* Aligned bulk copy for the EV6 memcpy, claiming destination lines.
   Copyright (C) 2026 Free Software Foundation, Inc.
   This file is part of the GNU C Library.

   The GNU C Library is free software; you can redistribute it and/or
   modify it under the terms of the GNU Lesser General Public
   License as published by the Free Software Foundation; either
   version 2.1 of the License, or (at your option) any later version.

   The GNU C Library is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
   Lesser General Public License for more details.

   You should have received a copy of the GNU Lesser General Public
   License along with the GNU C Library; if not, see
   <https://www.gnu.org/licenses/>.  */

/* Included by memcpy_claim1_ev6.S and memcpy_claim2_ev6.S, which define
   CLAIMFN and AHEAD.

   CLAIMFN (dst, src, len, ret): DST and SRC are 8-byte aligned, the two
   regions do not overlap at all, and LEN >= 128.  Returns RET in $0.
   memcpy_ev6.c branches here with BR in place of returning, so this is a
   leaf with no GP and no frame and returns straight to memcpy's caller.

   Each 64-byte line of the destination is claimed with wh64 before it is
   written, so that the line is never read from memory.  wh64 leaves the
   line's contents undefined, so only a line that the copy will overwrite
   entirely is ever claimed: the line AHEAD lines ahead while that still
   lies wholly inside the copy, and after that the line about to be
   written.  The address is chosen with CMOVLT rather than a branch.

   Because the line is claimed before the source for it has been loaded,
   the regions must not overlap.  memcpy_ev6.c sends DST == SRC elsewhere;
   that case is undefined but GCC emits it for a structure assigned to
   itself.

   The loop is in assembly so that its placement is fixed: on EV68 the
   same loop written in C ran at different speeds in cache depending on
   where GCC put it, for reasons not understood.  The nops leave at most
   two loads or stores in each aligned group of four instructions; that
   schedule was chosen by measurement.

   Copies of 64KB and more take a second loop that also prefetches the
   source.  For a copy in cache the prefetch costs more than it gains
   next to wh64.  The 64KB threshold and both distances are empirical.  */

#include <sysdep.h>

#define PF_AHEAD 4

	.arch ev6
	.set noreorder
	.set noat
	.text
	.align 6
	.globl CLAIMFN
	.hidden CLAIMFN
	.type CLAIMFN,@function
	.ent CLAIMFN
CLAIMFN:
	.frame $30,0,$26,0
	.prologue 0
	and	$16,63,$1
	mov	$19,$0
	beq	$1,$aligned
$align:					/* word copies up to a line boundary */
	ldq	$1,0($17)
	lda	$17,8($17)
	lda	$18,-8($18)
	stq	$1,0($16)
	lda	$16,8($16)
	and	$16,63,$1
	bne	$1,$align
$aligned:
	ldah	$1,1($31)		/* 65536 */
	cmpult	$18,$1,$1
	beq	$1,$pf
	.align 6
$claim:
	lda	$7,AHEAD*64($16)	/* $7: the line to claim */
	lda	$2,-(AHEAD+1)*64($18)
	cmovlt	$2,$16,$7		/* or this one, if that is past the end */
$loop:
	wh64	($7)
	ldq	$6,0($17)
	ldq	$4,8($17)
	nop
	ldq	$5,16($17)
	ldq	$3,24($17)
	addq	$7,64,$7
	nop
	ldq	$8,32($17)
	ldq	$22,40($17)
	addq	$16,64,$23
	nop
	ldq	$24,48($17)
	ldq	$25,56($17)
	addq	$17,64,$17
	lda	$2,-(AHEAD+2)*64($18)
	stq	$6,0($16)
	stq	$4,8($16)
	nop
	nop
	stq	$5,16($16)
	stq	$3,24($16)
	subq	$18,64,$18
	cmple	$18,63,$1
	stq	$8,32($16)
	stq	$22,40($16)
	nop
	nop
	stq	$24,48($16)
	stq	$25,56($16)
	addq	$16,64,$16
	cmovlt	$2,$23,$7		/* next line past the end: claim $23 */
	beq	$1,$loop
	br	$31,$words
	.align 4
$block:					/* $2 plain 64-byte blocks */
	ldq	$5,0($17)
	ldq	$6,8($17)
	lda	$17,64($17)
	subq	$2,1,$2
	stq	$5,0($16)
	stq	$6,8($16)
	ldq	$5,-48($17)
	ldq	$6,-40($17)
	stq	$5,16($16)
	stq	$6,24($16)
	ldq	$5,-32($17)
	ldq	$6,-24($17)
	stq	$5,32($16)
	stq	$6,40($16)
	ldq	$5,-16($17)
	ldq	$6,-8($17)
	stq	$5,48($16)
	stq	$6,56($16)
	lda	$16,64($16)
	bne	$2,$block
$words:					/* $18 < 64 */
	and	$18,32,$1
	beq	$1,4f
	ldq	$1,0($17)
	ldq	$2,8($17)
	ldq	$3,16($17)
	ldq	$4,24($17)
	lda	$17,32($17)
	stq	$1,0($16)
	stq	$2,8($16)
	stq	$3,16($16)
	stq	$4,24($16)
	lda	$16,32($16)
4:	and	$18,16,$1
	beq	$1,5f
	ldq	$1,0($17)
	ldq	$2,8($17)
	lda	$17,16($17)
	stq	$1,0($16)
	stq	$2,8($16)
	lda	$16,16($16)
5:	and	$18,8,$1
	beq	$1,6f
	ldq	$1,0($17)
	lda	$17,8($17)
	stq	$1,0($16)
	lda	$16,8($16)
6:	and	$18,7,$18
	bne	$18,$pieces
	ret	$31,($26),1
$pieces:				/* 1 to 7 bytes: 1, 2, 4 from the end */
	blbc	$18,1f
	subq	$18,1,$18
	addq	$17,$18,$4
	addq	$16,$18,$5
	ldbu	$4,0($4)
	stb	$4,0($5)
1:	and	$18,2,$1
	beq	$1,2f
	subq	$18,2,$18
	addq	$17,$18,$4
	addq	$16,$18,$5
	ldwu	$4,0($4)
	stw	$4,0($5)
2:	beq	$18,3f
	ldl	$4,0($17)
	stl	$4,0($16)
3:	ret	$31,($26),1

	/* 64KB and up: claim PF_AHEAD lines ahead and prefetch the source
	   too.  The loop leaves PF_AHEAD lines and LEN % 64 bytes, which
	   $block and $words copy.  */
	.align 6
$pf:
	lda	$2,-PF_AHEAD*64($18)
	srl	$2,6,$2
$pfloop:
	lda	$4,PF_AHEAD*64($16)
	wh64	($4)
	ldq	$5,0($17)
	ldq	$6,8($17)
	subq	$2,1,$2
	ldl	$31,384($17)
	stq	$5,0($16)
	stq	$6,8($16)
	ldq	$5,16($17)
	ldq	$6,24($17)
	stq	$5,16($16)
	stq	$6,24($16)
	ldq	$5,32($17)
	ldq	$6,40($17)
	stq	$5,32($16)
	stq	$6,40($16)
	ldq	$5,48($17)
	ldq	$6,56($17)
	lda	$17,64($17)
	stq	$5,48($16)
	stq	$6,56($16)
	lda	$16,64($16)
	bne	$2,$pfloop
	and	$18,63,$18
	lda	$2,PF_AHEAD($31)
	br	$31,$block
	.end CLAIMFN
	.size CLAIMFN,.-CLAIMFN
