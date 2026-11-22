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

/* Set to one on machines with no unaligned store, where filling the odd
   bytes at the ends of a memset with a read-modify-write of the whole word
   beats storing them one at a time.

   This reads and writes back the bytes of the first and last word that lie
   outside the destination.  The values do not change, but the stores are
   real: they race with a concurrent writer of the neighboring bytes, and a
   memory checker sees a write past the object.  Only turn it on for a
   machine whose own assembly already does this, so that nothing is losing a
   guarantee it used to have.  */
#ifndef STRING_SET_MASKED_PARTIAL
# define STRING_SET_MASKED_PARTIAL 0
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

/* The same hints for a loop that walks down towards lower addresses.  */

static __always_inline void
string_prefetch_initial_bwd (const void *s, size_t len)
{
}

static __always_inline void
string_prefetch_bwd (const void *s)
{
}

static __always_inline void
string_prefetch_store_initial_bwd (void *s, size_t len)
{
}

static __always_inline void
string_prefetch_store_bwd (void *s)
{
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
