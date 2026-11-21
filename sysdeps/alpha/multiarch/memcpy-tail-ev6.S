/* Tail of the aligned Alpha memcpy routines.  EV6 version.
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

/* Included at the end of the loop of __memcpy_plain_ev6, the claiming
   routines and __memcpy_bulk_ev7.  Entered at $words with fewer than 64
   bytes left in $18, DST and SRC in $16 and $17 still 8-byte aligned, and
   the return value already in $0; copies what is left and returns.  */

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
$done:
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
