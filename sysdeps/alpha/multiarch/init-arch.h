/* Define IFUNC resolver CPU detection for Alpha.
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

#ifndef _ALPHA_INIT_ARCH_H
#define _ALPHA_INIT_ARCH_H

/* implver returns:
     0 = EV4 (21064)
     1 = EV5 (21164)
     2 = EV6 (21264)
     3 = EV7 (21364)  */

static inline unsigned long
__attribute__ ((always_inline))
alpha_implver (void)
{
  return __builtin_alpha_implver ();
}

/* amask tests for optional extensions.  Returns zero bits for
   supported features.  Known bits:
     0x01 = BWX (byte/word extensions, EV56+)
     0x02 = FIX (sqrt/ftoi extensions, EV6+)
     0x04 = CIX (count extensions, EV67+)
     0x100 = MVI (multimedia extensions, PCA56+)  */

static inline unsigned long
__attribute__ ((always_inline))
alpha_amask (unsigned long mask)
{
  return __builtin_alpha_amask (mask);
}

#define ALPHA_IMPL_EV4		0
#define ALPHA_IMPL_EV5		1
#define ALPHA_IMPL_EV6		2
#define ALPHA_IMPL_EV7		3

#define ALPHA_AMASK_BWX		0x01
#define ALPHA_AMASK_FIX		0x02
#define ALPHA_AMASK_CIX		0x04
#define ALPHA_AMASK_MVI		0x100

#define IS_EV6_OR_LATER		(alpha_implver () >= ALPHA_IMPL_EV6)
#define IS_EV7_OR_LATER		(alpha_implver () >= ALPHA_IMPL_EV7)
#define HAS_CIX			(!(alpha_amask (ALPHA_AMASK_CIX)))

#define INIT_ARCH()

#endif /* _ALPHA_INIT_ARCH_H */
