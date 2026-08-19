/* Copyright (C) 1991-2026 Free Software Foundation, Inc.
   This file is part of the GNU C Library.
   Contributed by Torbjorn Granlund (tege@sics.se).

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

#ifdef HAVE_CONFIG_H
# include "config.h"
#endif

#if defined HAVE_STRING_H || defined _LIBC
# include <string.h>
#endif

#undef memcmp

#ifndef MEMCMP
# define MEMCMP memcmp
#endif

#ifdef _LIBC

# include <memcopy.h>
# include <endian.h>
# include <string-prefetch.h>

# if __BYTE_ORDER == __BIG_ENDIAN
#  define WORDS_BIGENDIAN
# endif

#else	/* Not in the GNU C library.  */

# include <sys/types.h>

/* Type to use for aligned memory operations.
   This should normally be the biggest type supported by a single load
   and store.  Must be an unsigned type.  */
# define OPSIZ	(sizeof (op_t))

/* Type to use for unaligned operations.  */
typedef unsigned char byte;

# ifndef WORDS_BIGENDIAN
#  define MERGE(w0, sh_1, w1, sh_2) (((w0) >> (sh_1)) | ((w1) << (sh_2)))
# else
#  define MERGE(w0, sh_1, w1, sh_2) (((w0) << (sh_1)) | ((w1) >> (sh_2)))
# endif

#endif	/* In the GNU C library.  */

#ifdef WORDS_BIGENDIAN
# define CMP_LT_OR_GT(a, b) ((a) > (b) ? 1 : -1)
#else
# define CMP_LT_OR_GT(a, b) memcmp_bytes ((a), (b))
#endif

/* BE VERY CAREFUL IF YOU CHANGE THIS CODE!  */

/* The strategy of this memcmp is:

   1. Compare bytes until one of the block pointers is aligned.

   2. Compare using memcmp_common_alignment or
      memcmp_not_common_alignment, regarding the alignment of the other
      block after the initial byte operations.  The maximum number of
      full words (of type op_t) are compared in this way.

   3. Compare the few remaining bytes.  */

#ifndef WORDS_BIGENDIAN
/* memcmp_bytes -- Compare A and B bytewise in the byte order of the machine.
   A and B are known to be different.
   This is needed only on little-endian machines.  */

static int memcmp_bytes (op_t, op_t) __THROW;

static int
memcmp_bytes (op_t a, op_t b)
{
  long int srcp1 = (long int) &a;
  long int srcp2 = (long int) &b;
  op_t a0, b0;

  do
    {
      a0 = ((byte *) srcp1)[0];
      b0 = ((byte *) srcp2)[0];
      srcp1 += 1;
      srcp2 += 1;
    }
  while (a0 == b0);
  return a0 - b0;
}
#endif

/* memcmp_common_alignment -- Compare blocks at P1 and P2 with LEN `op_t'
   objects (not LEN bytes!).  Both P1 and P2 should be aligned for memory
   operations on `op_t's.

   Accumulate the differences of a block of eight words and test them
   together, so that the loop closes with a single branch rather than one
   per word.  A block that differs is left to the word loop, which reads
   its words again and finds the first that differs; keeping the words of
   the block live instead would take more registers than a leaf function
   has to spare.  HINT says whether to hint the next lines of both blocks
   ahead; it is a constant in each copy of the loop.  */
static __always_inline int
memcmp_common_alignment (const op_t *p1, const op_t *p2, size_t len,
			 const int hint)
{
  while (len >= 8)
    {
      op_t d = ((p1[0] ^ p2[0]) | (p1[1] ^ p2[1])
		| (p1[2] ^ p2[2]) | (p1[3] ^ p2[3])
		| (p1[4] ^ p2[4]) | (p1[5] ^ p2[5])
		| (p1[6] ^ p2[6]) | (p1[7] ^ p2[7]));
      if (d != 0)
	break;
      p1 += 8;
      p2 += 8;
      len -= 8;
      if (hint)
	{
	  string_prefetch (p1);
	  string_prefetch (p2);
	}
    }

  while (len != 0)
    {
      op_t a0 = *p1++, b0 = *p2++;
      if (a0 != b0)
	return CMP_LT_OR_GT (a0, b0);
      len--;
    }

  return 0;
}

/* memcmp_not_common_alignment -- Compare blocks at SRCP1 and P2 with LEN
   `op_t' objects (not LEN bytes!).  P2 should be aligned for memory
   operations on `op_t', but SRCP1 *should be unaligned*.

   SRCP1 is read as the aligned words that cover it, each word compared
   being merged from two of them.  The block loop compares four merged words
   per branch, the way memcmp_common_alignment compares eight, and leaves a
   block that differs to the word loop.  Both loops read the aligned word
   that holds the last byte of SRCP1, and no further.  */
static __always_inline int
memcmp_not_common_alignment (long int srcp1, const op_t *p2, size_t len,
			     const int hint)
{
  int shl = 8 * (srcp1 % OPSIZ);
  int shr = 8 * OPSIZ - shl;
  const op_t *p1 = (const op_t *) (srcp1 & -OPSIZ);
  op_t a0 = p1[0];

  while (len >= 4)
    {
      op_t a1 = p1[1], a2 = p1[2], a3 = p1[3], a4 = p1[4];
      op_t d = ((MERGE (a0, shl, a1, shr) ^ p2[0])
		| (MERGE (a1, shl, a2, shr) ^ p2[1])
		| (MERGE (a2, shl, a3, shr) ^ p2[2])
		| (MERGE (a3, shl, a4, shr) ^ p2[3]));
      if (d != 0)
	break;
      a0 = a4;
      p1 += 4;
      p2 += 4;
      len -= 4;
      if (hint)
	{
	  string_prefetch (p1);
	  string_prefetch (p2);
	}
    }

  while (len != 0)
    {
      op_t a1 = p1[1];
      op_t x = MERGE (a0, shl, a1, shr);
      if (x != *p2)
	return CMP_LT_OR_GT (x, *p2);
      a0 = a1;
      p1++;
      p2++;
      len--;
    }

  return 0;
}

int
MEMCMP (const void *s1, const void *s2, size_t len)
{
  op_t a0;
  op_t b0;
  long int srcp1 = (long int) s1;
  long int srcp2 = (long int) s2;
  op_t res;

  if (len >= OP_T_THRES)
    {
      /* There are at least some bytes to compare.  No need to test
	 for LEN == 0 in this alignment loop.  */
      while (srcp2 % OPSIZ != 0)
	{
	  a0 = ((byte *) srcp1)[0];
	  b0 = ((byte *) srcp2)[0];
	  srcp1 += 1;
	  srcp2 += 1;
	  res = a0 - b0;
	  if (res != 0)
	    return res;
	  len -= 1;
	}

      /* SRCP2 is now aligned for memory operations on `op_t'.
	 SRCP1 alignment determines if we can do a simple,
	 aligned compare or need to shuffle bits.  */

      string_prefetch_initial ((const void *) srcp1, len);
      string_prefetch_initial ((const void *) srcp2, len);

      /* A hint issued from inside a loop aims a prefetch distance ahead;
	 leave the hints out when the block is too short for one to land
	 inside it.  Each loop is instantiated with and without them, so
	 that the choice is made once here rather than once per trip.  */
      const op_t *p2 = (const op_t *) srcp2;
      size_t words = len / OPSIZ;
      if (srcp1 % OPSIZ == 0)
	res = (len >= STRING_PREFETCH_MIN
	       ? memcmp_common_alignment ((const op_t *) srcp1, p2, words, 1)
	       : memcmp_common_alignment ((const op_t *) srcp1, p2, words, 0));
      else
	res = (len >= STRING_PREFETCH_MIN
	       ? memcmp_not_common_alignment (srcp1, p2, words, 1)
	       : memcmp_not_common_alignment (srcp1, p2, words, 0));
      if (res != 0)
	return res;

      /* Number of bytes remaining in the interval [0..OPSIZ-1].  */
      srcp1 += len & -OPSIZ;
      srcp2 += len & -OPSIZ;
      len %= OPSIZ;
    }

  /* There are just a few bytes to compare.  Use byte memory operations.  */
  while (len != 0)
    {
      a0 = ((byte *) srcp1)[0];
      b0 = ((byte *) srcp2)[0];
      srcp1 += 1;
      srcp2 += 1;
      res = a0 - b0;
      if (res != 0)
	return res;
      len -= 1;
    }

  return 0;
}
libc_hidden_builtin_def(memcmp)
#ifdef weak_alias
# undef bcmp
weak_alias (memcmp, bcmp)
#endif

#undef __memcmpeq
strong_alias (memcmp, __memcmpeq)
libc_hidden_def(__memcmpeq)
