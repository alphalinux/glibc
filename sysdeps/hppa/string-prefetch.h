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

/* PA 2.0 defines a load to %r0 as a prefetch, which cannot fault, and the
   compiler lowers __builtin_prefetch to one.  On PA 1.1 the same load is an
   ordinary one, so a hint aimed past the end of a buffer could fault, and
   the compiler emits nothing for __builtin_prefetch; keep the no-op hooks
   there.  */
#ifndef _PA_RISC2_0
# include <sysdeps/generic/string-prefetch.h>
#else

#ifndef _STRING_PREFETCH_H
#define _STRING_PREFETCH_H 1

#include <stddef.h>

/* The distance is the best of 256, 384 and 768 bytes measured on a PA8900;
   the stride and the destination alignment are the 64 bytes it was
   measured with.  */
#ifndef STRING_PREFETCH_AHEAD
# define STRING_PREFETCH_AHEAD	256
#endif
#ifndef STRING_PREFETCH_STRIDE
# define STRING_PREFETCH_STRIDE	64
#endif
#ifndef STRING_COPY_BLOCK_ALIGN
# define STRING_COPY_BLOCK_ALIGN 64
#endif
#ifndef STRING_COPY_BLOCK_MIN
# define STRING_COPY_BLOCK_MIN 256
#endif

/* This header replaces the generic one, so it answers for every knob the
   generic one defines.  A hint aimed a prefetch distance ahead is worth
   issuing once there is at least that much left on either side of it.  */
#ifndef STRING_PREFETCH_MIN
# define STRING_PREFETCH_MIN	(2 * STRING_PREFETCH_AHEAD)
#endif
#ifndef STRING_SET_MASKED_PARTIAL
# define STRING_SET_MASKED_PARTIAL 0
#endif

static __always_inline void
string_prefetch_initial (const void *s, size_t len)
{
  if (len >= 3 * STRING_PREFETCH_AHEAD)
    for (unsigned int i = STRING_PREFETCH_STRIDE; i < STRING_PREFETCH_AHEAD;
	 i += STRING_PREFETCH_STRIDE)
      __builtin_prefetch ((const char *) s + i, 0, 3);
}

static __always_inline void
string_prefetch (const void *s)
{
  __builtin_prefetch ((const char *) s + STRING_PREFETCH_AHEAD, 0, 3);
}

/* A prefetch for write (a doubleword load to %r0) fetches the line for
   modification.  */

static __always_inline void
string_prefetch_store_initial (void *s, size_t len)
{
  if (len >= 3 * STRING_PREFETCH_AHEAD)
    for (unsigned int i = STRING_PREFETCH_STRIDE; i < STRING_PREFETCH_AHEAD;
	 i += STRING_PREFETCH_STRIDE)
      __builtin_prefetch ((char *) s + i, 1, 3);
}

static __always_inline void
string_prefetch_store (void *s)
{
  __builtin_prefetch ((char *) s + STRING_PREFETCH_AHEAD, 1, 3);
}

/* The same hints for a scan that walks down from the end.  */

static __always_inline void
string_prefetch_initial_bwd (const void *s, size_t len)
{
  if (len >= 3 * STRING_PREFETCH_AHEAD)
    for (unsigned int i = STRING_PREFETCH_STRIDE; i < STRING_PREFETCH_AHEAD;
	 i += STRING_PREFETCH_STRIDE)
      __builtin_prefetch ((const char *) s - i, 0, 3);
}

static __always_inline void
string_prefetch_bwd (const void *s)
{
  __builtin_prefetch ((const char *) s - STRING_PREFETCH_AHEAD, 0, 3);
}

static __always_inline void
string_prefetch_store_initial_bwd (void *s, size_t len)
{
  if (len >= 3 * STRING_PREFETCH_AHEAD)
    for (unsigned int i = STRING_PREFETCH_STRIDE; i < STRING_PREFETCH_AHEAD;
	 i += STRING_PREFETCH_STRIDE)
      __builtin_prefetch ((char *) s - i, 1, 3);
}

static __always_inline void
string_prefetch_store_bwd (void *s)
{
  __builtin_prefetch ((char *) s - STRING_PREFETCH_AHEAD, 1, 3);
}

/* A scan that looks at a long block per branch, as memchr does, can
   instead hint the lines up to STRING_SCAN_PREFETCH_AHEAD bytes ahead once,
   with string_prefetch_scan_initial, and then the line that far ahead of
   each block with string_prefetch_scan.  Zero leaves the scan to the hints
   above.  */
#ifndef STRING_SCAN_PREFETCH_AHEAD
# define STRING_SCAN_PREFETCH_AHEAD 0
#endif

static __always_inline void
string_prefetch_scan_initial (const void *s)
{
}

static __always_inline void
string_prefetch_scan (const void *s)
{
}

#endif /* string-prefetch.h */
#endif /* _PA_RISC2_0 */
