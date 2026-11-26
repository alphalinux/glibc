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

/* Alpha has no hardware prefetcher, so a linear scan takes a full miss on
   every cache line unless the loads are hinted ahead of time.  GCC lowers
   a write hint to a prefetch with modify intent (LDS to F31 on EV6 and
   later).  */
#ifndef STRING_PREFETCH_AHEAD
# define STRING_PREFETCH_AHEAD	384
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

/* An Alpha without BWX has no byte store at all, and even with it a run of
   byte stores to a word already in cache costs more than the load, mask
   and store of the whole word.  To a word that misses, the load has to
   wait for the line where the byte stores would not.  This is what
   sysdeps/alpha/memset.S has always done.  */
#ifndef STRING_SET_MASKED_PARTIAL
# define STRING_SET_MASKED_PARTIAL 1
#endif

#include <sysdeps/generic/string-prefetch.h>
