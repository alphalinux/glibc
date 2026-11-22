/* Compare the first zero or differing bytes of two words.  Generic C version.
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
   <http://www.gnu.org/licenses/>.  */

#ifndef _STRING_FZCMP_H
#define _STRING_FZCMP_H 1

#include <string-fzc.h>
#include <string-misc.h>

/* Given words X1 and X2 such that X1 contains a zero byte or the two
   differ, compare the bytes at the first such position in memory order as
   unsigned char.  Return a negative value, zero, or a positive value as
   the byte of X1 is less than, equal to, or greater than that of X2.  */
static __always_inline int
cmp_first_zero_ne (op_t x1, op_t x2)
{
  unsigned int idx = index_first_zero_ne (x1, x2);
  return extractbyte (x1, idx) - extractbyte (x2, idx);
}

#endif /* _STRING_FZCMP_H */
