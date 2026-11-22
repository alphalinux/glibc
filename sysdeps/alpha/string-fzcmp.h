/* Compare the first zero or differing bytes of two words.  Alpha version.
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

#include <string-fza.h>

/* Given words X1 and X2 such that X1 contains a zero byte or the two
   differ, compare the bytes at the first such position in memory order as
   unsigned char.  Return a negative value, zero, or a positive value as
   the byte of X1 is less than, equal to, or greater than that of X2.

   Isolate the lowest bit of the cmpbge mask, which is the first byte in
   memory order, and compare the two words with every other byte cleared,
   instead of computing the byte index.  */
static __always_inline int
cmp_first_zero_ne (op_t x1, op_t x2)
{
  find_t m = find_zero_ne_all (x1, x2);
  m &= -m;
  op_t a = __builtin_alpha_zapnot (x1, m);
  op_t b = __builtin_alpha_zapnot (x2, m);
  return (a > b) - (a < b);
}

#endif /* _STRING_FZCMP_H */
