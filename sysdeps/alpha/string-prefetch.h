/* Software prefetch hooks for the generic string routines.  Alpha version.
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

/* Alpha has no hardware prefetcher, so a linear scan takes a full miss on
   every cache line unless the loads are hinted ahead of time.  */

#ifndef STRING_PREFETCH_AHEAD
# define STRING_PREFETCH_AHEAD	384
#endif
#ifndef STRING_PREFETCH_STRIDE
# define STRING_PREFETCH_STRIDE	64
#endif

/* A store that covers only part of a cache line has to read the rest of it
   first, so the unrolled copy and set loops line their destination up with
   a 64 byte block before they start.  */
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

/* An Alpha without BWX has no byte store at all, and even with it a run of
   byte stores to a word already in cache costs more than the load, mask
   and store of the whole word.  To a word that misses, the load has to
   wait for the line where the byte stores would not.  This is what
   sysdeps/alpha/memset.S has always done.  */
#ifndef STRING_SET_MASKED_PARTIAL
# define STRING_SET_MASKED_PARTIAL 1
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

/* Stores need the line in a writeable state.  A prefetch with modify
   intent (LDS to F31 on EV6 and later) fetches it that way, which keeps
   the store from stalling on a read-for-ownership of its own.  */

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

/* A loop that walks down towards lower addresses wants the lines below it,
   so the same hints run in the other direction.  */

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

/* The memchr block loop does better with its own, shorter distance than
   with the hints above.  The distance is empirical: 256 bytes was faster
   than the 192 of the old sysdeps/alpha/memchr.c on cold buffers of 384
   bytes and more on both EV68 and EV7.  */
#ifndef STRING_SCAN_PREFETCH_AHEAD
# define STRING_SCAN_PREFETCH_AHEAD 256
#endif

static __always_inline void
string_prefetch_scan_initial (const void *s)
{
  for (unsigned int i = STRING_PREFETCH_STRIDE;
       i <= STRING_SCAN_PREFETCH_AHEAD; i += STRING_PREFETCH_STRIDE)
    __builtin_prefetch ((const char *) s + i, 0, 3);
}

static __always_inline void
string_prefetch_scan (const void *s)
{
  __builtin_prefetch ((const char *) s + STRING_SCAN_PREFETCH_AHEAD, 0, 3);
}

#endif /* string-prefetch.h */
