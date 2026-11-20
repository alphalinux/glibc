/* Copy memory to memory until the specified number of bytes
   has been copied.  Overlap is handled correctly.
   Copyright (C) 1991-2026 Free Software Foundation, Inc.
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

/* All this is so that bcopy.c can #include
   this file after defining some things.  */
#ifndef	a1
#define	a1	dest	/* First arg is DEST.  */
#define	a1const
#define	a2	src	/* Second arg is SRC.  */
#define	a2const	const
#undef memmove
#endif
#if	!defined(RETURN) || !defined(rettype)
#define	RETURN(s)	return (s)	/* Return DEST.  */
#define	rettype		void *
#endif

#ifndef MEMMOVE
#define MEMMOVE memmove
#endif

/* Copy eight words a trip, storing each pair of words as soon as it is
   loaded.  HINT is a constant: on a short copy the caller passes zero,
   because a hint aimed a prefetch distance ahead would reach past the end of
   the buffer.  Only the source is hinted.  A hint on the destination as well
   measured no faster for lines that miss and slower for lines already in
   cache, unlike in the shift-merge loop below, which keeps it.  */
#define COPY_EIGHT_WORDS(hint)						      \
  while (len >= 8 * OPSIZ)						      \
    {									      \
      op_t a0 = ((op_t *) srcp)[0];					      \
      op_t a1 = ((op_t *) srcp)[1];					      \
      ((op_t *) dstp)[0] = a0;						      \
      ((op_t *) dstp)[1] = a1;						      \
      op_t a2 = ((op_t *) srcp)[2];					      \
      op_t a3 = ((op_t *) srcp)[3];					      \
      ((op_t *) dstp)[2] = a2;						      \
      ((op_t *) dstp)[3] = a3;						      \
      op_t a4 = ((op_t *) srcp)[4];					      \
      op_t a5 = ((op_t *) srcp)[5];					      \
      ((op_t *) dstp)[4] = a4;						      \
      ((op_t *) dstp)[5] = a5;						      \
      op_t a6 = ((op_t *) srcp)[6];					      \
      op_t a7 = ((op_t *) srcp)[7];					      \
      ((op_t *) dstp)[6] = a6;						      \
      ((op_t *) dstp)[7] = a7;						      \
									      \
      if (hint)								      \
	string_prefetch ((const void *) srcp);				      \
									      \
      srcp += 8 * OPSIZ;						      \
      dstp += 8 * OPSIZ;						      \
      len -= 8 * OPSIZ;							      \
    }

/* The same for a source that is not aligned: read whole words and shift
   each pair of them together.  */
#define MERGE_FOUR_WORDS(hint)						      \
  while (len >= 4 * OPSIZ)						      \
    {									      \
      op_t b0 = sw[1];							      \
      op_t b1 = sw[2];							      \
      op_t b2 = sw[3];							      \
      op_t b3 = sw[4];							      \
									      \
      if (hint)								      \
	{								      \
	  string_prefetch ((const void *) sw);				      \
	  string_prefetch_store ((void *) dstp);			      \
	}								      \
									      \
      ((op_t *) dstp)[0] = MERGE (a0, sh_1, b0, sh_2);			      \
      ((op_t *) dstp)[1] = MERGE (b0, sh_1, b1, sh_2);			      \
      ((op_t *) dstp)[2] = MERGE (b1, sh_1, b2, sh_2);			      \
      ((op_t *) dstp)[3] = MERGE (b2, sh_1, b3, sh_2);			      \
									      \
      a0 = b3;								      \
      sw += 4;								      \
      dstp += 4 * OPSIZ;						      \
      srcp += 4 * OPSIZ;						      \
      len -= 4 * OPSIZ;							      \
    }


/* The same two blocks walking down towards lower addresses.  DSTP and SRCP
   point one past the end of what is left to copy.  The eight word block
   loads all of its words before storing any: storing each pair as it is
   loaded, as the forward block does, made some long overlapping moves
   slower on EV7.  */
#define COPY_EIGHT_WORDS_BWD(hint)					      \
  while (len >= 8 * OPSIZ)						      \
    {									      \
      op_t a0 = ((const op_t *) srcp)[-1];				      \
      op_t a1 = ((const op_t *) srcp)[-2];				      \
      op_t a2 = ((const op_t *) srcp)[-3];				      \
      op_t a3 = ((const op_t *) srcp)[-4];				      \
      op_t a4 = ((const op_t *) srcp)[-5];				      \
      op_t a5 = ((const op_t *) srcp)[-6];				      \
      op_t a6 = ((const op_t *) srcp)[-7];				      \
      op_t a7 = ((const op_t *) srcp)[-8];				      \
									      \
      if (hint)								      \
	string_prefetch_bwd ((const void *) srcp);			      \
									      \
      ((op_t *) dstp)[-1] = a0;						      \
      ((op_t *) dstp)[-2] = a1;						      \
      ((op_t *) dstp)[-3] = a2;						      \
      ((op_t *) dstp)[-4] = a3;						      \
      ((op_t *) dstp)[-5] = a4;						      \
      ((op_t *) dstp)[-6] = a5;						      \
      ((op_t *) dstp)[-7] = a6;						      \
      ((op_t *) dstp)[-8] = a7;						      \
									      \
      srcp -= 8 * OPSIZ;						      \
      dstp -= 8 * OPSIZ;						      \
      len -= 8 * OPSIZ;							      \
    }

#define MERGE_FOUR_WORDS_BWD(hint)					      \
  while (len >= 4 * OPSIZ)						      \
    {									      \
      op_t b0 = sw[-1];							      \
      op_t b1 = sw[-2];							      \
      op_t b2 = sw[-3];							      \
      op_t b3 = sw[-4];							      \
									      \
      if (hint)								      \
	{								      \
	  string_prefetch_bwd ((const void *) sw);			      \
	  string_prefetch_store_bwd ((void *) dstp);			      \
	}								      \
									      \
      ((op_t *) dstp)[-1] = MERGE (b0, sh_1, a1, sh_2);			      \
      ((op_t *) dstp)[-2] = MERGE (b1, sh_1, b0, sh_2);			      \
      ((op_t *) dstp)[-3] = MERGE (b2, sh_1, b1, sh_2);			      \
      ((op_t *) dstp)[-4] = MERGE (b3, sh_1, b2, sh_2);			      \
									      \
      a1 = b3;								      \
      sw -= 4;								      \
      dstp -= 4 * OPSIZ;						      \
      srcp -= 4 * OPSIZ;						      \
      len -= 4 * OPSIZ;							      \
    }


rettype
inhibit_loop_to_libcall
MEMMOVE (a1const void *a1, a2const void *a2, size_t len)
{
  unsigned long int dstp = (long int) dest;
  unsigned long int srcp = (long int) src;

  /* This test makes the forward copying code be used whenever possible.
     Reduces the working set.  */
  if (dstp - srcp >= len)	/* *Unsigned* compare!  */
    {
      /* Copy from the beginning to the end.  */

#if MEMCPY_OK_FOR_FWD_MEMMOVE
      dest = memcpy (dest, src, len);
#else
      /* Whole words between two aligned pointers: the common case, and one
	 that needs none of the alignment work below.  A move long enough
	 for the kernel to do it by page is sent the long way round, so
	 that PAGE_COPY_FWD_MAYBE still sees it.  */
      if (MEMCOPY_INLINE_WORD_LOOPS
	  && (!PAGE_COPY_THRESHOLD || len < PAGE_COPY_THRESHOLD)
	  && ((dstp | srcp | len) % OPSIZ) == 0)
	{
	  if (STRING_COPY_BLOCK_ALIGN > OPSIZ && len >= STRING_COPY_BLOCK_MIN)
	    while (len >= 8 * OPSIZ && dstp % STRING_COPY_BLOCK_ALIGN != 0)
	      {
		((op_t *) dstp)[0] = ((op_t *) srcp)[0];
		srcp += OPSIZ;
		dstp += OPSIZ;
		len -= OPSIZ;
	      }

	  if (len >= STRING_PREFETCH_MIN)
	    {
	      string_prefetch_initial ((const void *) srcp, len);
	      string_prefetch_store_initial ((void *) dstp, len);
	      COPY_EIGHT_WORDS (1)
	    }
	  else
	    COPY_EIGHT_WORDS (0)

	  if (len >= 4 * OPSIZ)
	    {
	      op_t a0 = ((op_t *) srcp)[0];
	      op_t a1 = ((op_t *) srcp)[1];
	      op_t a2 = ((op_t *) srcp)[2];
	      op_t a3 = ((op_t *) srcp)[3];

	      ((op_t *) dstp)[0] = a0;
	      ((op_t *) dstp)[1] = a1;
	      ((op_t *) dstp)[2] = a2;
	      ((op_t *) dstp)[3] = a3;

	      srcp += 4 * OPSIZ;
	      dstp += 4 * OPSIZ;
	      len -= 4 * OPSIZ;
	    }

	  while (len >= OPSIZ)
	    {
	      ((op_t *) dstp)[0] = ((op_t *) srcp)[0];
	      srcp += OPSIZ;
	      dstp += OPSIZ;
	      len -= OPSIZ;
	    }

	  RETURN (dest);
	}
      /* If there not too few bytes to copy, use word copy.  */
      else if (len >= OP_T_THRES)
	{
	  /* Copy just a few bytes to make DSTP aligned.  */
	  len -= (-dstp) % OPSIZ;
	  BYTE_COPY_FWD (dstp, srcp, (-dstp) % OPSIZ);

	  /* Copy whole pages from SRCP to DSTP by virtual address
	     manipulation, as much as possible.  */

	  PAGE_COPY_FWD_MAYBE (dstp, srcp, len, len);

	  /* Copy from SRCP to DSTP taking advantage of the known
	     alignment of DSTP.  Number of bytes remaining is put
	     in the third argument, i.e. in LEN.  This number may
	     vary from machine to machine.  */

#if MEMCOPY_INLINE_WORD_LOOPS
	  if (srcp % OPSIZ == 0)
	    {
	      /* Both pointers are aligned.  Copy eight words a trip, all
		 loads before all stores, and hint both streams ahead on
		 the machines that need software prefetch.  */
	      /* Line the destination up with a cache line so that each block
		 of stores below covers whole lines.  */
	      if (STRING_COPY_BLOCK_ALIGN > OPSIZ && len >= STRING_COPY_BLOCK_MIN)
		while (len >= 8 * OPSIZ
		       && dstp % STRING_COPY_BLOCK_ALIGN != 0)
		  {
		    ((op_t *) dstp)[0] = ((op_t *) srcp)[0];
		    srcp += OPSIZ;
		    dstp += OPSIZ;
		    len -= OPSIZ;
		  }

	      string_prefetch_initial ((const void *) srcp, len);
	      string_prefetch_store_initial ((void *) dstp, len);

	      if (len >= STRING_PREFETCH_MIN)
		COPY_EIGHT_WORDS (1)
	      else
		COPY_EIGHT_WORDS (0)

	      if (len >= 4 * OPSIZ)
		{
		  op_t a0 = ((op_t *) srcp)[0];
		  op_t a1 = ((op_t *) srcp)[1];
		  op_t a2 = ((op_t *) srcp)[2];
		  op_t a3 = ((op_t *) srcp)[3];

		  ((op_t *) dstp)[0] = a0;
		  ((op_t *) dstp)[1] = a1;
		  ((op_t *) dstp)[2] = a2;
		  ((op_t *) dstp)[3] = a3;

		  srcp += 4 * OPSIZ;
		  dstp += 4 * OPSIZ;
		  len -= 4 * OPSIZ;
		}

	      while (len >= OPSIZ)
		{
		  ((op_t *) dstp)[0] = ((op_t *) srcp)[0];
		  srcp += OPSIZ;
		  dstp += OPSIZ;
		  len -= OPSIZ;
		}
	    }
	  else
	    {
	      /* SRCP is not aligned.  Read whole words and shift each pair
		 together inline, so that MEMMOVE stays a leaf function.  */
	      int sh_1 = 8 * (srcp % OPSIZ);
	      int sh_2 = 8 * OPSIZ - sh_1;
	      const op_t *sw = (const op_t *) (srcp & -(long int) OPSIZ);
	      op_t a0 = sw[0];

	      string_prefetch_initial ((const void *) sw, len);
	      string_prefetch_store_initial ((void *) dstp, len);

	      if (len >= STRING_PREFETCH_MIN)
		MERGE_FOUR_WORDS (1)
	      else
		MERGE_FOUR_WORDS (0)

	      if (len >= 2 * OPSIZ)
		{
		  op_t b0 = sw[1];
		  op_t b1 = sw[2];

		  ((op_t *) dstp)[0] = MERGE (a0, sh_1, b0, sh_2);
		  ((op_t *) dstp)[1] = MERGE (b0, sh_1, b1, sh_2);

		  a0 = b1;
		  sw += 2;
		  dstp += 2 * OPSIZ;
		  srcp += 2 * OPSIZ;
		  len -= 2 * OPSIZ;
		}

	      while (len >= OPSIZ)
		{
		  op_t a1 = sw[1];

		  ((op_t *) dstp)[0] = MERGE (a0, sh_1, a1, sh_2);
		  a0 = a1;
		  sw += 1;
		  dstp += OPSIZ;
		  srcp += OPSIZ;
		  len -= OPSIZ;
		}
	    }
#else
	  WORD_COPY_FWD (dstp, srcp, len, len);
#endif

	  /* Fall out and copy the tail.  */
	}

      /* There are just a few bytes to copy.  Use byte memory operations.  */
      BYTE_COPY_FWD (dstp, srcp, len);
#endif /* MEMCPY_OK_FOR_FWD_MEMMOVE */
    }
  else
    {
      /* Copy from the end to the beginning.  */
      srcp += len;
      dstp += len;

      /* If there not too few bytes to copy, use word copy.  */
      if (len >= OP_T_THRES)
	{
	  /* Copy just a few bytes to make DSTP aligned.  */
	  len -= dstp % OPSIZ;
	  BYTE_COPY_BWD (dstp, srcp, dstp % OPSIZ);

	  /* Copy from SRCP to DSTP taking advantage of the known
	     alignment of DSTP.  Number of bytes remaining is put
	     in the third argument, i.e. in LEN.  This number may
	     vary from machine to machine.  */

#if MEMCOPY_INLINE_WORD_LOOPS
	  if (srcp % OPSIZ == 0)
	    {
	      /* Both pointers are aligned.  Everything the forward loop does
		 is worth doing here too; one test keeps a short move out of
		 it.  */
	      if (len >= 8 * OPSIZ)
		{
		  /* Line the destination up with a cache line, from the top,
		     so that each block of stores covers whole lines.  */
		  if (STRING_COPY_BLOCK_ALIGN > OPSIZ
		      && len >= STRING_COPY_BLOCK_MIN)
		    while (len >= 8 * OPSIZ
			   && dstp % STRING_COPY_BLOCK_ALIGN != 0)
		      {
			dstp -= OPSIZ;
			srcp -= OPSIZ;
			((op_t *) dstp)[0] = ((op_t *) srcp)[0];
			len -= OPSIZ;
		      }

		  string_prefetch_initial_bwd ((const void *) srcp, len);
		  string_prefetch_store_initial_bwd ((void *) dstp, len);

		  if (len >= STRING_PREFETCH_MIN)
		    COPY_EIGHT_WORDS_BWD (1)
		  else
		    COPY_EIGHT_WORDS_BWD (0)
		}

	      while (len >= OPSIZ)
		{
		  dstp -= OPSIZ;
		  srcp -= OPSIZ;
		  ((op_t *) dstp)[0] = ((op_t *) srcp)[0];
		  len -= OPSIZ;
		}
	    }
	  else
	    {
	      /* The same merge as the forward loop, walking down instead.  */
	      int sh_1 = 8 * (srcp % OPSIZ);
	      int sh_2 = 8 * OPSIZ - sh_1;
	      const op_t *sw = (const op_t *) (srcp & -(long int) OPSIZ);
	      op_t a1 = sw[0];

	      if (len >= 4 * OPSIZ)
		{
		  string_prefetch_initial_bwd ((const void *) sw, len);
		  string_prefetch_store_initial_bwd ((void *) dstp, len);

		  if (len >= STRING_PREFETCH_MIN)
		    MERGE_FOUR_WORDS_BWD (1)
		  else
		    MERGE_FOUR_WORDS_BWD (0)
		}

	      while (len >= OPSIZ)
		{
		  op_t a0 = sw[-1];

		  dstp -= OPSIZ;
		  srcp -= OPSIZ;
		  ((op_t *) dstp)[0] = MERGE (a0, sh_1, a1, sh_2);
		  a1 = a0;
		  sw -= 1;
		  len -= OPSIZ;
		}
	    }
#else
	  WORD_COPY_BWD (dstp, srcp, len, len);
#endif

	  /* Fall out and copy the tail.  */
	}

      /* There are just a few bytes to copy.  Use byte memory operations.  */
      BYTE_COPY_BWD (dstp, srcp, len);
    }

  RETURN (dest);
}
#ifndef memmove
libc_hidden_builtin_def (memmove)
#endif
