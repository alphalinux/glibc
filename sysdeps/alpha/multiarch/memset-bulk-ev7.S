/* Aligned bulk set for the EV7 memset.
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

/* Included by memset_pf_ev7.S and memset_plain_ev7.S, which define SETFN
   and PF.

   SETFN (dst, cccc, len, ret): DST is 8-byte aligned, CCCC is the byte
   replicated in all eight bytes, and LEN >= 64.  Returns RET in $0.
   memset_ev7.c branches here with BR in place of returning, so this is
   a leaf with no GP and no frame and returns straight to memset's
   caller.

   No wh64: on EV7 claiming lines that are already in cache measured 16%
   to 22% slower for sets of 1.5KB to 3KB.  With PF set the loop
   prefetches each line with modify intent 384 bytes ahead, and for sets
   of 1152 bytes and more the first lines up to that distance before the
   loop starts.  The loop is in assembly so that its placement is
   fixed.  */

#include <sysdep.h>

	.arch ev6
	.set noreorder
	.set noat
	.text
	.align 6
	.globl SETFN
	.hidden SETFN
	.type SETFN,@function
	.ent SETFN
SETFN:
	.frame $30,0,$26,0
	.prologue 0
	mov	$19,$0
	and	$16,63,$1
	beq	$1,$al
$a:	stq	$17,0($16)		/* word stores up to a line boundary */
	lda	$16,8($16)
	lda	$18,-8($18)
	and	$16,63,$1
	bne	$1,$a
$al:	cmple	$18,63,$1
	bne	$1,$words
	srl	$18,6,$2
	and	$18,63,$18
#if PF
	cmpult	$2,18,$1		/* fewer than 1152 bytes of lines */
	bne	$1,$loop
	lds	$f31,64($16)
	lds	$f31,128($16)
	lds	$f31,192($16)
	lds	$f31,256($16)
	lds	$f31,320($16)
#endif
	.align 4
$loop:
#if PF
	lds	$f31,384($16)
#endif
	stq	$17,0($16)
	stq	$17,8($16)
	subq	$2,1,$2
	stq	$17,16($16)
	stq	$17,24($16)
	stq	$17,32($16)
	stq	$17,40($16)
	stq	$17,48($16)
	stq	$17,56($16)
	lda	$16,64($16)
	bne	$2,$loop
$words:	cmple	$18,7,$1
	bne	$1,$tail
$w:	stq	$17,0($16)
	lda	$16,8($16)
	lda	$18,-8($18)
	cmple	$18,7,$1
	beq	$1,$w
$tail:	beq	$18,$ret
	addq	$16,$18,$5		/* partial last word, 1-7 bytes */
	ldq	$1,0($16)
	mskqh	$1,$5,$1
	mskql	$17,$5,$2
	or	$1,$2,$1
	stq	$1,0($16)
$ret:
	ret	$31,($26),1
	.end SETFN
	.size SETFN,.-SETFN
