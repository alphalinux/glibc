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

/* This header replaces the generic one, so it answers for every knob the
   generic one defines.  A hint aimed a prefetch distance ahead is worth
   issuing once there is at least that much left on either side of it.  */
#ifndef STRING_PREFETCH_MIN
# define STRING_PREFETCH_MIN	(2 * STRING_PREFETCH_AHEAD)
#endif

static __always_inline void
string_prefetch_initial (const void *s, size_t len)
{
  if (len >= STRING_PREFETCH_AHEAD)
    for (unsigned int i = STRING_PREFETCH_STRIDE; i < STRING_PREFETCH_AHEAD;
	 i += STRING_PREFETCH_STRIDE)
      __builtin_prefetch ((const char *) s + i, 0, 3);
}

static __always_inline void
string_prefetch (const void *s)
{
  __builtin_prefetch ((const char *) s + STRING_PREFETCH_AHEAD, 0, 3);
}

#endif /* string-prefetch.h */
