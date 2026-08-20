/* Software prefetch hooks for the generic string routines.  Generic version.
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

#ifndef _STRING_PREFETCH_H
#define _STRING_PREFETCH_H 1

#include <stddef.h>

/* Machines whose hardware prefetcher already covers a linear scan define
   these as no-ops.  */

/* Copy loops align the destination to this many bytes before entering the
   unrolled block, so that a block of stores lands in whole cache lines.
   One means the machine does not care.  The uses test it against OPSIZ
   before taking the destination modulo it; zero would draw a division
   by zero warning even behind that test.  */
#ifndef STRING_COPY_BLOCK_ALIGN
# define STRING_COPY_BLOCK_ALIGN 1
#endif

/* Lining the destination up costs a few single word stores, so only do it
   for copies long enough to earn it back.  */
#ifndef STRING_COPY_BLOCK_MIN
# define STRING_COPY_BLOCK_MIN 1024
#endif

/* Below this length a hint issued from inside a loop aims past the end of
   the buffer, where it can only cost instructions and pull in lines the
   caller never touches.  Loops leave the hints out below it.  */
#ifndef STRING_PREFETCH_MIN
# define STRING_PREFETCH_MIN 0
#endif

static __always_inline void
string_prefetch_initial (const void *s, size_t len)
{
}

static __always_inline void
string_prefetch (const void *s)
{
}

static __always_inline void
string_prefetch_store_initial (void *s, size_t len)
{
}

static __always_inline void
string_prefetch_store (void *s)
{
}

#endif /* string-prefetch.h */
