/* Tail of the aligned Alpha memset routines.  EV6 version.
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

/* Included at the end of the loops of __memset_claim_ev6 and the EV7
   routines.  Entered at $words with DST in $16 8-byte aligned, the fill
   word in $17, what is left in $18 and the return value already in $0;
   stores what is left and returns.  */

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
