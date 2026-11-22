/* Copyright (C) 1991-2026 Free Software Foundation, Inc.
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

#include <stdint.h>
#include <string-fzb.h>
#include <string-fzc.h>
#include <string-fzi.h>
#include <string.h>
#include <memcopy.h>

#ifdef STRCMP
# define strcmp STRCMP
#endif

static inline int
final_cmp (const op_t w1, const op_t w2)
{
  unsigned int idx = index_first_zero_ne (w1, w2);
  return extractbyte (w1, idx) - extractbyte (w2, idx);
}

/* Aligned loop: if a difference is found, exit to compare the bytes.  Else
   if a zero is found we have equal strings.  */
static inline int
strcmp_aligned_loop (const op_t *x1, const op_t *x2, op_t w1, op_t w2)
{
  while (w1 == w2)
    {
      if (has_zero (w1))
	return 0;
      w1 = *x1++;
      w2 = *x2++;
    }

  return final_cmp (w1, w2);
}

/* Return W with the bytes that come before OFS in memory set to 0xff, so
   that they compare equal and are not taken for end-of-string.  */
static __always_inline op_t
mask_before (op_t w, uintptr_t ofs)
{
#if __BYTE_ORDER == __LITTLE_ENDIAN
  return w | (((op_t) 1 << (ofs * CHAR_BIT)) - 1);
#else
  return w | ~((op_t) -1 >> (ofs * CHAR_BIT));
#endif
}

/* Unaligned loop: compare the aligned words of one string, W1 first and
   then from X1, with the other string's words shifted by OFS bytes, each
   merged from two of its aligned words, W2A first and then from X2.  The
   first partial of P2 is padded with 0xff for the rest of the bytes so
   that we can also apply the has_zero test to see if we have already
   reached EOS.  If we have, then we can simply fall through to the final
   comparison.  */
static inline int
strcmp_unaligned_loop (const op_t *x1, const op_t *x2, op_t w1, op_t w2a,
		       uintptr_t ofs)
{
  uintptr_t sh_1 = ofs * CHAR_BIT;
  uintptr_t sh_2 = sizeof(op_t) * CHAR_BIT - sh_1;

  op_t w2 = MERGE (w2a, sh_1, (op_t)-1, sh_2);
  if (!has_zero (w2))
    {
      op_t w2b;

      /* Unaligned loop.  The invariant is that W2B, which is "ahead" of W1,
	 does not contain end-of-string.  Therefore it is safe (and necessary)
	 to read another word from each while we do not have a difference.  */
      while (1)
	{
	  w2b = *x2++;
	  w2 = MERGE (w2a, sh_1, w2b, sh_2);
	  if (w1 != w2)
	    return final_cmp (w1, w2);
	  if (has_zero (w2b))
	    break;
	  w1 = *x1++;
	  w2a = w2b;
	}

      /* Zero found in the second partial of P2.  If we had EOS in the aligned
	 word, we have equality.  */
      if (has_zero (w1))
	return 0;

      /* Load the final word of P1 and align the final partial of P2.  */
      w1 = *x1++;
      w2 = MERGE (w2b, sh_1, 0, sh_2);
    }

  return final_cmp (w1, w2);
}

/* Compare the strings at P1 and P2, which start OFS1 and OFS2 bytes into
   a word, with OFS1 < OFS2.  Read the words that hold their first bytes,
   with the bytes before the strings set to 0xff.  Byte OFS1 of P1's word
   lines up with byte OFS2 of P2's word, so the merged words of P2 begin
   OFS2 - OFS1 bytes into its words, and the first of them starts with the
   0xff bytes that line up with those of P1's word.  Neither string is read
   before the word that holds its first byte.  */
static __always_inline int
strcmp_misaligned (const char *p1, uintptr_t ofs1, const char *p2,
		   uintptr_t ofs2)
{
  const op_t *x1 = (const op_t *) (p1 - ofs1);
  const op_t *x2 = (const op_t *) (p2 - ofs2);
  op_t w1 = mask_before (*x1++, ofs1);
  op_t w2a = mask_before (*x2++, ofs2);

  return strcmp_unaligned_loop (x1, x2, w1, w2a, ofs2 - ofs1);
}

/* Compare S1 and S2, returning less than, equal to or
   greater than zero if S1 is lexicographically less than,
   equal to or greater than S2.  */
int
strcmp (const char *p1, const char *p2)
{
  uintptr_t ofs1 = (uintptr_t) p1 % sizeof (op_t);
  uintptr_t ofs2 = (uintptr_t) p2 % sizeof (op_t);

  /* If both strings start at the same offset into a word, compare whole
     words, with the bytes before the strings set to 0xff in both.  */
  if (ofs1 == ofs2)
    {
      const op_t *x1 = (const op_t *) (p1 - ofs1);
      const op_t *x2 = (const op_t *) (p2 - ofs2);
      op_t w1 = *x1++;
      op_t w2 = *x2++;
      if (ofs1 != 0)
	{
	  w1 = mask_before (w1, ofs1);
	  w2 = mask_before (w2, ofs1);
	}

      return strcmp_aligned_loop (x1, x2, w1, w2);
    }

  /* Otherwise the string that starts nearer the beginning of its word
     supplies the aligned words, so that the other one is not read before
     its first word.  */
  if (ofs1 < ofs2)
    return strcmp_misaligned (p1, ofs1, p2, ofs2);
  else
    return -strcmp_misaligned (p2, ofs2, p1, ofs1);
}
#ifndef STRCMP
libc_hidden_builtin_def (strcmp)
#endif
