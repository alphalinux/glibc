/* Aligned bulk copy for the EV7 memcpy.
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

/* __memcpy_bulk_ev7 (dst, src, len, ret): DST and SRC are 8-byte
   aligned and LEN >= 128.  Returns RET in $0.  memcpy_ev7.c branches
   here with BR in place of returning, so this is a leaf with no GP and
   no frame and returns straight to memcpy's caller.

   Unlike the EV6 version this claims no lines with wh64, so only
   memcpy's usual overlap is undefined and DST == SRC is safe.

   From 4KB the loop hints both streams 256 bytes ahead, the destination
   with a prefetch-modify.  Both numbers are empirical.  */

#include <sysdep.h>

#define PFMIN	4096
#define PFDIST	256

	.arch ev6
	.set noreorder
	.set noat
	.text
	.align 6
	.globl __memcpy_bulk_ev7
	.hidden __memcpy_bulk_ev7
	.type __memcpy_bulk_ev7,@function
	.ent __memcpy_bulk_ev7
__memcpy_bulk_ev7:
	.frame $30,0,$26,0
	.prologue 0
	and	$16,63,$1
	mov	$19,$0
	beq	$1,$aligned
	.align 4
$align:					/* word copies up to a line boundary */
	ldq	$1,0($17)
	subq	$18,8,$18
	addq	$17,8,$17
	nop
	stq	$1,0($16)
	addq	$16,8,$16
	and	$16,63,$1
	bne	$1,$align
$aligned:
	lda	$1,-PFMIN($18)
	srl	$18,6,$2		/* 64-byte trips, >= 1 */
	and	$18,63,$18
	blt	$1,$nopf
	.align 4
$pf:
	lds	$f31,PFDIST($16)
	ldl	$31,PFDIST($17)
	ldq	$1,0($17)
	ldq	$3,8($17)
	ldq	$4,16($17)
	ldq	$5,24($17)
	ldq	$6,32($17)
	ldq	$7,40($17)
	ldq	$8,48($17)
	ldq	$22,56($17)
	lda	$17,64($17)
	subq	$2,1,$2
	stq	$1,0($16)
	stq	$3,8($16)
	stq	$4,16($16)
	stq	$5,24($16)
	stq	$6,32($16)
	stq	$7,40($16)
	stq	$8,48($16)
	stq	$22,56($16)
	lda	$16,64($16)
	bne	$2,$pf
	br	$31,$words
	.align 4
$nopf:
	ldq	$1,0($17)
	ldq	$3,8($17)
	ldq	$4,16($17)
	ldq	$5,24($17)
	ldq	$6,32($17)
	ldq	$7,40($17)
	ldq	$8,48($17)
	ldq	$22,56($17)
	lda	$17,64($17)
	subq	$2,1,$2
	stq	$1,0($16)
	stq	$3,8($16)
	stq	$4,16($16)
	stq	$5,24($16)
	stq	$6,32($16)
	stq	$7,40($16)
	stq	$8,48($16)
	stq	$22,56($16)
	lda	$16,64($16)
	bne	$2,$nopf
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
	.end __memcpy_bulk_ev7
	.size __memcpy_bulk_ev7,.-__memcpy_bulk_ev7
