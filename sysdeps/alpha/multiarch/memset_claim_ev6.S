/* Aligned bulk set for the EV6 memset, claiming destination lines.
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

/* __memset_claim_ev6 (dst, cccc, len, ret): DST is 8-byte aligned,
   CCCC is the byte replicated in all eight bytes, and LEN >= 64.
   Returns RET in $0.  memset_ev6.c branches here with BR in place of
   returning, so this is a leaf with no GP and no frame and returns
   straight to memset's caller.

   Each 64-byte line is claimed with wh64 before it is written, so that
   it is never read from memory.  wh64 leaves the line's contents
   undefined, so only lines the set overwrites entirely are claimed: the
   first AHEAD lines up front, then the line AHEAD lines ahead of the one
   being written, for all but the last AHEAD lines.  Computing the claim
   address from the store pointer alone, rather than switching it near
   the end, and claiming four lines ahead were chosen by measurement on
   EV68.  */

#include <sysdep.h>

#define AHEAD 4

	.arch ev6
	.set noreorder
	.set noat
	.text
	.align 6
	.globl __memset_claim_ev6
	.hidden __memset_claim_ev6
	.type __memset_claim_ev6,@function
	.ent __memset_claim_ev6
__memset_claim_ev6:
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
	/* Claim the first AHEAD lines, which the loop's look-ahead skips.  */
	wh64	($16)
	.irp	k,1,2,3
	cmpule	$18,(\k+1)*64-1,$1
	lda	$7,\k*64($16)
	bne	$1,1f
	wh64	($7)
	.endr
1:	srl	$18,6,$2
	and	$18,63,$18
	subq	$2,AHEAD,$3		/* claiming trips */
	addq	$2,0,$4
	ble	$3,$plain
	subq	$4,$3,$4		/* = AHEAD trips left over */
	.align 4
$claim:	lda	$7,AHEAD*64($16)
	wh64	($7)
	stq	$17,0($16)
	stq	$17,8($16)
	subq	$3,1,$3
	stq	$17,16($16)
	stq	$17,24($16)
	stq	$17,32($16)
	stq	$17,40($16)
	stq	$17,48($16)
	stq	$17,56($16)
	lda	$16,64($16)
	bne	$3,$claim
$plain:	beq	$4,$words
$ploop:	stq	$17,0($16)
	stq	$17,8($16)
	subq	$4,1,$4
	stq	$17,16($16)
	stq	$17,24($16)
	stq	$17,32($16)
	stq	$17,40($16)
	stq	$17,48($16)
	stq	$17,56($16)
	lda	$16,64($16)
	bne	$4,$ploop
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
	.end __memset_claim_ev6
	.size __memset_claim_ev6,.-__memset_claim_ev6
