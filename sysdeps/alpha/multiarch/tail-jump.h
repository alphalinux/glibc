/* Tail jump from a C string function to an assembly routine.  Alpha version.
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

#ifndef _ALPHA_TAIL_JUMP_H
#define _ALPHA_TAIL_JUMP_H 1

#define ALPHA_TAIL_JUMP_STR1(x) #x
#define ALPHA_TAIL_JUMP_STR(x) ALPHA_TAIL_JUMP_STR1 (x)

/* Branch to FN with A0 to A3 in its argument registers and the caller's
   own return address still in $26, so that FN returns straight to the
   caller's caller.  GCC will not emit a sibling call to an external
   function on Alpha, and a real call would need a GP and a stack frame on
   every path through the caller.

   This is only correct while the calling function is a leaf that has no
   stack frame and saves nothing.  The files that use it are built without
   the stack protector, which would add a frame, and check-tail-jump in
   this directory's Makefile fails if their objects touch the stack.  */
#define ALPHA_TAIL_JUMP(fn, a0, a1, a2, a3)				      \
  do									      \
    {									      \
      register __typeof__ (a0) r16 __asm__ ("$16") = (a0);		      \
      register __typeof__ (a1) r17 __asm__ ("$17") = (a1);		      \
      register __typeof__ (a2) r18 __asm__ ("$18") = (a2);		      \
      register __typeof__ (a3) r19 __asm__ ("$19") = (a3);		      \
      __asm__ volatile ("br $31," ALPHA_TAIL_JUMP_STR (fn)		      \
			: : "r" (r16), "r" (r17), "r" (r18), "r" (r19)	      \
			: "memory");					      \
      __builtin_unreachable ();						      \
    }									      \
  while (0)

#endif /* tail-jump.h */
