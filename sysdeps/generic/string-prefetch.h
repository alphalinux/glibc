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

static __always_inline void
string_prefetch_initial (const void *s, size_t len)
{
}

static __always_inline void
string_prefetch (const void *s)
{
}

#endif /* string-prefetch.h */
