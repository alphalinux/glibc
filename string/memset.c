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

#include <string.h>
#include <memcopy.h>
#include <string-prefetch.h>

/* Mask covering the first N bytes of an op_t in memory order, 0 < N < OPSIZ.  */
#if __BYTE_ORDER == __LITTLE_ENDIAN
# define STRING_LOW_BYTES_MASK(n)	((((op_t) 1) << (8 * (n))) - 1)
#else
# define STRING_LOW_BYTES_MASK(n)	(~(op_t) 0 << (8 * (OPSIZ - (n))))
#endif

#ifndef MEMSET
# define MEMSET memset
#endif

/* Write eight words a trip.  HINT is a constant: a short set passes zero,
   because a hint aimed a prefetch distance ahead would reach past the end
   of the buffer.  */
#define SET_EIGHT_WORDS(hint)						      \
  while (xlen > 0)							      \
    {									      \
      if (hint)								      \
	string_prefetch_store ((void *) dstp);				      \
      ((op_t *) dstp)[0] = cccc;					      \
      ((op_t *) dstp)[1] = cccc;					      \
      ((op_t *) dstp)[2] = cccc;					      \
      ((op_t *) dstp)[3] = cccc;					      \
      ((op_t *) dstp)[4] = cccc;					      \
      ((op_t *) dstp)[5] = cccc;					      \
      ((op_t *) dstp)[6] = cccc;					      \
      ((op_t *) dstp)[7] = cccc;					      \
      dstp += 8 * OPSIZ;						      \
      xlen -= 1;							      \
    }


void *
inhibit_loop_to_libcall
MEMSET (void *dstpp, int c, size_t len)
{
  long int dstp = (long int) dstpp;

  if (len >= 8)
    {
      size_t xlen;
      op_t cccc;

      cccc = (unsigned char) c;
      cccc |= cccc << 8;
      cccc |= cccc << 16;
      if (OPSIZ > 4)
	/* Do the shift in two steps to avoid warning if long has 32 bits.  */
	cccc |= (cccc << 16) << 16;

      /* A short set is a partial word at either end and a few whole words
	 between them; none of the blocking below can help it.  */
      if (STRING_SET_MASKED_PARTIAL && len < 8 * OPSIZ)
	{
	  if (dstp % OPSIZ != 0)
	    {
	      size_t skip = dstp % OPSIZ;
	      op_t *w = (op_t *) (dstp - skip);
	      op_t keep = STRING_LOW_BYTES_MASK (skip);

	      *w = (*w & keep) | (cccc & ~keep);
	      len -= OPSIZ - skip;
	      dstp += OPSIZ - skip;
	    }

	  if (len >= 4 * OPSIZ)
	    {
	      ((op_t *) dstp)[0] = cccc;
	      ((op_t *) dstp)[1] = cccc;
	      ((op_t *) dstp)[2] = cccc;
	      ((op_t *) dstp)[3] = cccc;
	      dstp += 4 * OPSIZ;
	      len -= 4 * OPSIZ;
	    }

	  while (len >= OPSIZ)
	    {
	      ((op_t *) dstp)[0] = cccc;
	      dstp += OPSIZ;
	      len -= OPSIZ;
	    }

	  if (len > 0)
	    {
	      op_t *w = (op_t *) dstp;
	      op_t fill = STRING_LOW_BYTES_MASK (len);

	      *w = (*w & ~fill) | (cccc & fill);
	    }

	  return dstpp;
	}

      /* There are at least some bytes to set.
	 No need to test for LEN == 0 in this alignment loop.  */
      if (STRING_SET_MASKED_PARTIAL && dstp % OPSIZ != 0)
	{
	  /* Fill the leading partial word by rewriting the whole word,
	     keeping the bytes below DSTP as they were.  */
	  size_t skip = dstp % OPSIZ;
	  op_t *w = (op_t *) (dstp - skip);
	  op_t keep = STRING_LOW_BYTES_MASK (skip);

	  *w = (*w & keep) | (cccc & ~keep);
	  len -= OPSIZ - skip;
	  dstp += OPSIZ - skip;
	}
      else
	while (dstp % OPSIZ != 0)
	  {
	    ((byte *) dstp)[0] = c;
	    dstp += 1;
	    len -= 1;
	  }

      /* Line the destination up with a cache line so that each block of
	 stores below covers whole lines.  */
      if (STRING_COPY_BLOCK_ALIGN > OPSIZ && len >= 4 * STRING_COPY_BLOCK_MIN)
	while (len >= 8 * OPSIZ && dstp % STRING_COPY_BLOCK_ALIGN != 0)
	  {
	    ((op_t *) dstp)[0] = cccc;
	    dstp += OPSIZ;
	    len -= OPSIZ;
	  }

      /* Write 8 `op_t' per iteration until less than 8 `op_t' remain.  */
      xlen = len / (OPSIZ * 8);
      string_prefetch_store_initial ((void *) dstp, len);
      if (len >= STRING_PREFETCH_MIN)
	SET_EIGHT_WORDS (1)
      else
	SET_EIGHT_WORDS (0)
      len %= OPSIZ * 8;

      /* Write four `op_t' if that many remain, then one at a time.  */
      if (len >= 4 * OPSIZ)
	{
	  ((op_t *) dstp)[0] = cccc;
	  ((op_t *) dstp)[1] = cccc;
	  ((op_t *) dstp)[2] = cccc;
	  ((op_t *) dstp)[3] = cccc;
	  dstp += 4 * OPSIZ;
	  len -= 4 * OPSIZ;
	}

      /* Write 1 `op_t' per iteration until less than OPSIZ bytes remain.  */
      xlen = len / OPSIZ;
      while (xlen > 0)
	{
	  ((op_t *) dstp)[0] = cccc;
	  dstp += OPSIZ;
	  xlen -= 1;
	}
      len %= OPSIZ;

      /* Write the trailing partial word, the pattern for it already in
	 hand, keeping the bytes past the end as they were.  */
      if (STRING_SET_MASKED_PARTIAL && len > 0)
	{
	  op_t *w = (op_t *) dstp;
	  op_t fill = STRING_LOW_BYTES_MASK (len);

	  *w = (*w & ~fill) | (cccc & fill);
	  return dstpp;
	}
    }

  /* Write the last few bytes.  */
  while (len > 0)
    {
      ((byte *) dstp)[0] = c;
      dstp += 1;
      len -= 1;
    }

  return dstpp;
}
libc_hidden_builtin_def (MEMSET)
