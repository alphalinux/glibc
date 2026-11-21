/* Plain aligned bulk copy for the EV6 and EV7 memcpy.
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

/* __memcpy_plain_ev6 (dst, src, len, ret): DST and SRC are 8-byte
   aligned, the regions either do not overlap or are the same, and
   LEN >= 64.  Returns RET in $0.  memcpy_ev6.c and memcpy_ev7.c branch
   here with BR in place of returning, so this is a leaf with no GP and no
   frame and returns straight to memcpy's caller.

   The loop copies 64 bytes a trip, loading all eight words before storing
   any.  It is in assembly so that its placement is fixed: in C, builds
   whose loop code was the same took from 89 to 125 ns for 512 bytes in
   cache depending on where GCC placed it.  There is no wh64, so DST ==
   SRC is safe.  */

#include <sysdep.h>

	.arch ev6
	.set noreorder
	.set noat
	.text
	.align 6
	.globl __memcpy_plain_ev6
	.hidden __memcpy_plain_ev6
	.type __memcpy_plain_ev6,@function
	.ent __memcpy_plain_ev6
__memcpy_plain_ev6:
	.frame $30,0,$26,0
	.prologue 0
	srl	$18,6,$2		/* 64-byte trips, >= 1 */
	mov	$19,$0
	and	$18,63,$18
	unop
	.align 4
$loop:
	ldq	$5,0($17)
	ldq	$6,8($17)
	ldq	$7,16($17)
	ldq	$8,24($17)
	ldq	$20,32($17)
	ldq	$21,40($17)
	ldq	$22,48($17)
	ldq	$23,56($17)
	lda	$17,64($17)
	subq	$2,1,$2
	stq	$5,0($16)
	stq	$6,8($16)
	stq	$7,16($16)
	stq	$8,24($16)
	stq	$20,32($16)
	stq	$21,40($16)
	stq	$22,48($16)
	stq	$23,56($16)
	lda	$16,64($16)
	bne	$2,$loop
	beq	$18,$done		/* whole lines: nothing left */
	.align 4
#include "memcpy-tail-ev6.S"
	.end __memcpy_plain_ev6
	.size __memcpy_plain_ev6,.-__memcpy_plain_ev6
