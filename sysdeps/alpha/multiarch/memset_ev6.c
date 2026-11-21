/* memset for Alpha EV6 (21264).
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

/* This is the generic memset (string/memset.c) with the partial words
   merged by MSKQL/INSQL and MSKQH/INSQH, which take the address itself,
   and with sets of 768 bytes and more handed to a leaf assembly routine,
   __memset_claim_ev6.  It is entered with BR so that this function stays
   a leaf with no GP and no stack frame, and it returns straight to the
   caller.

   That routine and the loop here for 128 to 767 bytes claim each
   destination line with wh64 before writing it, so that the line is
   never read from memory.  Only lines that the set overwrites entirely
   are claimed.  The thresholds are empirical.

   memset_ev7.c includes this file with MEMSET_EV7 set, which claims no
   lines and sends sets of 768 bytes and more to __memset_plain_ev7 or,
   from 1344 bytes, to __memset_pf_ev7.  */

#if IS_IN (libc)
# include <string.h>
# include <memcopy.h>
# include <string-prefetch.h>

# ifndef MEMSET
#  define MEMSET __memset_ev6
# endif
# ifndef MEMSET_EV7
#  define MEMSET_EV7 0
# endif

/* Store CCCC into the bytes of the word W from address A to the end of
   the word, and into the bytes of W below address END.  */
# define SET_HEAD(w, cccc, a) \
  (__builtin_alpha_mskql ((w), (a)) | __builtin_alpha_insql ((cccc), (a)))
# define SET_TAIL(w, cccc, end) \
  (__builtin_alpha_mskqh ((w), (end)) | __builtin_alpha_insqh ((cccc), (end)))

extern void *__memset_claim_ev6 (long int, op_t, size_t, void *)
  attribute_hidden;
extern void *__memset_pf_ev7 (long int, op_t, size_t, void *)
  attribute_hidden;
extern void *__memset_plain_ev7 (long int, op_t, size_t, void *)
  attribute_hidden;

# define MEMSET_STR1(x) #x
# define MEMSET_STR(x) MEMSET_STR1 (x)

/* Tail-jump to FN with memset's own return address still in $26.  GCC
   will not emit a sibling call to an external function on Alpha, and a
   real call would need a GP and a stack frame on every path through
   this function.  This is only correct while MEMSET is a leaf that saves
   nothing, which the objdump of every build has to bear out.  */
# define TAIL_JUMP(fn)							      \
  do									      \
    {									      \
      register long int r16 __asm__ ("$16") = dstp;			      \
      register op_t r17 __asm__ ("$17") = cccc;				      \
      register size_t r18 __asm__ ("$18") = len;			      \
      register void *r19 __asm__ ("$19") = dstpp;			      \
      __asm__ volatile ("br $31," MEMSET_STR (fn)			      \
			: : "r" (r16), "r" (r17), "r" (r18), "r" (r19)	      \
			: "memory");					      \
      __builtin_unreachable ();						      \
    }									      \
  while (0)

# define SET_EIGHT_WORDS						      \
  do									      \
    {									      \
      ((op_t *) dstp)[0] = cccc;					      \
      ((op_t *) dstp)[1] = cccc;					      \
      ((op_t *) dstp)[2] = cccc;					      \
      ((op_t *) dstp)[3] = cccc;					      \
      ((op_t *) dstp)[4] = cccc;					      \
      ((op_t *) dstp)[5] = cccc;					      \
      ((op_t *) dstp)[6] = cccc;					      \
      ((op_t *) dstp)[7] = cccc;					      \
      dstp += 8 * OPSIZ;						      \
    }									      \
  while (0)

void *
inhibit_loop_to_libcall
MEMSET (void *dstpp, int c, size_t len)
{
  long int dstp = (long int) dstpp;

  if (len >= OPSIZ)
    {
      size_t xlen;
      op_t cccc;

      cccc = (unsigned char) c;
      cccc |= cccc << 8;
      cccc |= cccc << 16;
      cccc |= (cccc << 16) << 16;

      /* A short set is a partial word at either end and a few whole words
	 between them.  */
      if (len < 8 * OPSIZ)
	{
	  if (dstp % OPSIZ != 0)
	    {
	      op_t *w = (op_t *) (dstp & -OPSIZ);

	      *w = SET_HEAD (*w, cccc, dstp);
	      len -= OPSIZ - dstp % OPSIZ;
	      dstp = (dstp & -OPSIZ) + OPSIZ;
	    }

	  xlen = len / OPSIZ;
	  if (xlen >= 4)
	    {
	      ((op_t *) dstp)[0] = cccc;
	      ((op_t *) dstp)[1] = cccc;
	      ((op_t *) dstp)[2] = cccc;
	      ((op_t *) dstp)[3] = cccc;
	      dstp += 4 * OPSIZ;
	      xlen -= 4;
	    }
	  while (xlen > 0)
	    {
	      ((op_t *) dstp)[0] = cccc;
	      dstp += OPSIZ;
	      xlen -= 1;
	    }

	  if (len % OPSIZ != 0)
	    {
	      op_t *w = (op_t *) dstp;

	      *w = SET_TAIL (*w, cccc, dstp + len % OPSIZ);
	    }

	  return dstpp;
	}

      if (dstp % OPSIZ != 0)
	{
	  op_t *w = (op_t *) (dstp & -OPSIZ);

	  *w = SET_HEAD (*w, cccc, dstp);
	  len -= OPSIZ - dstp % OPSIZ;
	  dstp = (dstp & -OPSIZ) + OPSIZ;
	}

      if (len >= 768)
	{
# if MEMSET_EV7
	  if (len >= 1344)
	    TAIL_JUMP (__memset_pf_ev7);
	  TAIL_JUMP (__memset_plain_ev7);
# else
	  TAIL_JUMP (__memset_claim_ev6);
# endif
	}

# if !MEMSET_EV7
      if (len >= 128)
	{
	  /* Claim every whole line: the first one up front, then the next
	     one while that is still part of the set.  LEN >= 72 once DSTP
	     is aligned to the line, so the first line is whole.  */
	  while (dstp % 64 != 0)
	    {
	      ((op_t *) dstp)[0] = cccc;
	      dstp += OPSIZ;
	      len -= OPSIZ;
	    }
	  xlen = len / 64;
	  __asm__ __volatile__ ("wh64 (%0)" : : "r" (dstp) : "memory");
	  while (xlen > 0)
	    {
	      if (xlen > 1)
		__asm__ __volatile__ ("wh64 (%0)"
				      : : "r" (dstp + 64) : "memory");
	      SET_EIGHT_WORDS;
	      xlen -= 1;
	    }
	}
      else
# endif
	{
	  /* Write 8 `op_t' per iteration until less than 8 `op_t' remain.  */
	  xlen = len / (OPSIZ * 8);
	  while (xlen > 0)
	    {
	      SET_EIGHT_WORDS;
	      xlen -= 1;
	    }
	}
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

      xlen = len / OPSIZ;
      while (xlen > 0)
	{
	  ((op_t *) dstp)[0] = cccc;
	  dstp += OPSIZ;
	  xlen -= 1;
	}
      len %= OPSIZ;

      /* Write the trailing partial word, keeping the bytes past the end
	 as they were.  */
      if (len > 0)
	{
	  op_t *w = (op_t *) dstp;

	  *w = SET_TAIL (*w, cccc, dstp + len);
	}
      return dstpp;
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
#endif
