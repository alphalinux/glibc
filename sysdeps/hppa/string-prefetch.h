/* Software prefetch hooks for the generic string routines.  HPPA version.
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
/* PA 2.0 defines a load to %r0 as a prefetch, and GCC lowers
   __builtin_prefetch to one.  For PA 1.1 it emits nothing, so leave the
   distance at zero there.  */
#ifdef _PA_RISC2_0

/* The distance is the best of 256, 384 and 768 bytes measured on a PA8900;
   the stride and the destination alignment are the 64 bytes it was
   measured with.  */
# ifndef STRING_PREFETCH_AHEAD
#  define STRING_PREFETCH_AHEAD	256
# endif
# ifndef STRING_COPY_BLOCK_ALIGN
#  define STRING_COPY_BLOCK_ALIGN 64
# endif
# ifndef STRING_COPY_BLOCK_MIN
#  define STRING_COPY_BLOCK_MIN 256
# endif

#endif

#include <sysdeps/generic/string-prefetch.h>
