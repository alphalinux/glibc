/* memcpy for Alpha EV6 (21264).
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

/* This is the generic memcpy (string/memcpy.c) with the aligned case
   handed to assembly and the short cases reworked.

   When both pointers are word aligned, or become so once the destination
   is aligned, copies of 64 bytes and more go to one of three leaf
   assembly routines, entered with BR so that this
   function stays a leaf with no GP and no stack frame and they return
   straight to the caller:

     __memcpy_claim2_ev6   768 bytes and more   claim two lines ahead
     __memcpy_claim1_ev6   256 to 767 bytes     claim one line ahead
     __memcpy_plain_ev6    64 to 255 bytes, or DST == SRC

   The claiming routines write each destination line with wh64 first, so
   that it is never read from memory; see memcpy-claim-ev6.S.  That
   destroys the source when DST == SRC, which is undefined but which GCC
   emits for a structure assigned to itself, so that case goes to the
   plain routine instead.  Partial overlap remains undefined, as for any
   memcpy.  The thresholds are empirical.

   memcpy_ev7.c includes this file with MEMCPY_EV7 set for the EV7
   (21364) dispatch.

   Short copies and copies with an operand that is not word aligned are
   done here, in C:

   - fewer than 64 bytes between aligned pointers: straight-line 32, 16
     and 8 byte steps and a 4, 2, 1 byte tail, with no loop;
   - fewer than 32 bytes from an unaligned source: unaligned word loads,
     and a tail taken from the last eight source bytes, all of which are
     part of the copy;
   - otherwise the generic code's shift-merge loop, with its tail stored
     from the word already loaded.

   This must be compiled with BWX (-mcpu=ev6), for the byte and word
   stores in the tails.  */

#if IS_IN (libc)
# include <string.h>
# include <memcopy.h>
# include <string-prefetch.h>

# ifndef MEMCPY
#  define MEMCPY __memcpy_ev6
# endif
# ifndef MEMCPY_EV7
#  define MEMCPY_EV7 0
# endif

/* Copy eight words a trip.  HINT is a constant: on a short copy the
   caller passes zero, because a hint aimed a prefetch distance ahead
   would reach past the end of the buffer.  */
# define COPY_EIGHT_WORDS(hint)						      \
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
# define MERGE_FOUR_WORDS(hint)						      \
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

typedef unsigned int __attribute__ ((may_alias)) u32_a;
typedef unsigned short int __attribute__ ((may_alias)) u16_a;

/* Load the eight bytes at P, which need not be aligned.  */
static __always_inline op_t
load_unaligned (unsigned long int p)
{
  op_t v;
  __builtin_memcpy (&v, (const void *) p, sizeof v);
  return v;
}

/* Store the low N (< 8) bytes of W at the aligned DSTP, largest piece
   first so each one stays aligned.  */
# define STORE_TAIL(w, n)						      \
  do									      \
    {									      \
      if ((n) & 4)							      \
	{ *(u32_a *) dstp = (w); (w) >>= 32; dstp += 4; }		      \
      if ((n) & 2)							      \
	{ *(u16_a *) dstp = (w); (w) >>= 16; dstp += 2; }		      \
      if ((n) & 1)							      \
	*(unsigned char *) dstp = (w);					      \
    }									      \
  while (0)

/* Tail of N (< 8) bytes with both pointers aligned: one load and one
   store per piece, no reading past the end of the source.  */
# define ALIGNED_TAIL(n)						      \
  do									      \
    {									      \
      if ((n) & 4)							      \
	{ *(u32_a *) dstp = *(const u32_a *) srcp; dstp += 4; srcp += 4; } \
      if ((n) & 2)							      \
	{ *(u16_a *) dstp = *(const u16_a *) srcp; dstp += 2; srcp += 2; } \
      if ((n) & 1)							      \
	*(unsigned char *) dstp = *(const unsigned char *) srcp;	      \
    }									      \
  while (0)

/* The assembly routines: DST and SRC 8-byte aligned, LEN as above.  */
extern void *__memcpy_claim1_ev6 (unsigned long int, unsigned long int,
				  size_t, void *) attribute_hidden;
extern void *__memcpy_claim2_ev6 (unsigned long int, unsigned long int,
				  size_t, void *) attribute_hidden;
extern void *__memcpy_plain_ev6 (unsigned long int, unsigned long int,
				 size_t, void *) attribute_hidden;
extern void *__memcpy_bulk_ev7 (unsigned long int, unsigned long int,
				size_t, void *) attribute_hidden;

# define MEMCPY_STR1(x) #x
# define MEMCPY_STR(x) MEMCPY_STR1 (x)

/* Tail-jump to FN with memcpy's own return address still in $26.  GCC
   will not emit a sibling call to an external function on Alpha, and a
   real call would need a GP and a stack frame on every path through
   this function.  This is only correct while MEMCPY is a leaf that saves
   nothing, which the objdump of every build has to bear out.  */
# define TAIL_JUMP(fn)							      \
  do									      \
    {									      \
      register unsigned long int r16 __asm__ ("$16") = dstp;		      \
      register unsigned long int r17 __asm__ ("$17") = srcp;		      \
      register size_t r18 __asm__ ("$18") = len;			      \
      register void *r19 __asm__ ("$19") = dstpp;			      \
      __asm__ volatile ("br $31," MEMCPY_STR (fn)			      \
			: : "r" (r16), "r" (r17), "r" (r18), "r" (r19)	      \
			: "memory");					      \
      __builtin_unreachable ();						      \
    }									      \
  while (0)

void *
MEMCPY (void *dstpp, const void *srcpp, size_t len)
{
  unsigned long int dstp = (long int) dstpp;
  unsigned long int srcp = (long int) srcpp;

  if (((dstp | srcp) % OPSIZ) == 0)
    {
    aligned:
      if (__builtin_expect (len < 8 * OPSIZ, 1))
	goto short_words;
# if MEMCPY_EV7
      if (__builtin_expect (len >= 256, 1))
	TAIL_JUMP (__memcpy_bulk_ev7);
# else
      if (len >= 768)
	{
	  if (__builtin_expect (dstp != srcp, 1))
	    TAIL_JUMP (__memcpy_claim2_ev6);
	}
      else if (__builtin_expect (len >= 256, 1)
	       && __builtin_expect (dstp != srcp, 1))
	TAIL_JUMP (__memcpy_claim1_ev6);
# endif
      TAIL_JUMP (__memcpy_plain_ev6);

    short_words:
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

      /* LEN < 32 here: no loop, so no end-pointer compare chain.  */
      if (len & 16)
	{
	  op_t a0 = ((op_t *) srcp)[0];
	  op_t a1 = ((op_t *) srcp)[1];
	  ((op_t *) dstp)[0] = a0;
	  ((op_t *) dstp)[1] = a1;
	  srcp += 2 * OPSIZ;
	  dstp += 2 * OPSIZ;
	}
      if (len & 8)
	{
	  ((op_t *) dstp)[0] = ((op_t *) srcp)[0];
	  srcp += OPSIZ;
	  dstp += OPSIZ;
	}
      len &= OPSIZ - 1;

      if (len != 0)
	ALIGNED_TAIL (len);
      return dstpp;
    }
  else if (len >= OPSIZ)
    {
      /* Copy just a few bytes to make DSTP aligned.  */
      size_t k = (-dstp) % OPSIZ;
      if (k != 0)
	{
	  /* LEN >= OPSIZ, so all eight bytes are part of the copy.  Store
	     them smallest piece first, each one aligned.  */
	  op_t w = load_unaligned (srcp);
	  if (k & 1)
	    { *(unsigned char *) dstp = w; w >>= 8; dstp += 1; }
	  if (k & 2)
	    { *(u16_a *) dstp = w; w >>= 16; dstp += 2; }
	  if (k & 4)
	    { *(u32_a *) dstp = w; dstp += 4; }
	  srcp += k;
	  len -= k;
	}
      /* A short copy from a source that is not aligned: load each word
	 unaligned rather than set up the shift-merge loop below.  The tail
	 is the low end of the last eight source bytes, all of which are part
	 of the copy, so nothing past the end of the source is read.  */
      if (len < 4 * OPSIZ && srcp % OPSIZ != 0)
	{
	  if (__builtin_expect ((len & 16) != 0, 0))
	    {
	      op_t a0 = load_unaligned (srcp);
	      op_t a1 = load_unaligned (srcp + OPSIZ);
	      ((op_t *) dstp)[0] = a0;
	      ((op_t *) dstp)[1] = a1;
	      srcp += 2 * OPSIZ;
	      dstp += 2 * OPSIZ;
	    }
	  if (__builtin_expect ((len & 8) != 0, 0))
	    {
	      ((op_t *) dstp)[0] = load_unaligned (srcp);
	      srcp += OPSIZ;
	      dstp += OPSIZ;
	    }
	  len &= OPSIZ - 1;
	  if (len != 0)
	    {
	      op_t w = load_unaligned (srcp + len - OPSIZ) >> (8 * (OPSIZ - len));
	      STORE_TAIL (w, len);
	    }
	  return dstpp;
	}

      if (srcp % OPSIZ == 0)
	/* Both pointers are aligned now.  */
	goto aligned;

      /* SRCP is not aligned.  Read whole words from the source and
	 shift each pair together.  */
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
      /* A0 holds the source bytes up to the end of its word; read the
	 next word only if the tail reaches into it.  */
      if (len != 0)
	{
	  op_t w = a0 >> sh_1;
	  if (len > (size_t) sh_2 / 8)
	    w |= sw[1] << sh_2;
	  STORE_TAIL (w, len);
	}
      return dstpp;
    }

  /* There are just a few bytes to copy.  Use byte memory operations.  */
  BYTE_COPY_FWD (dstp, srcp, len);

  return dstpp;
}
#endif
