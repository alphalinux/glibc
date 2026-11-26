/* Scan memory for a character.  Generic version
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

#include <libc-pointer-arith.h>
#include <string-fza.h>
#include <string-fzb.h>
#include <string-fzc.h>
#include <string-fzi.h>
#include <string-prefetch.h>
#include <string-shift.h>
#include <string.h>

#undef memchr

#ifdef MEMCHR
# define __memchr MEMCHR
#endif

static __always_inline const char *
sadd (uintptr_t x, uintptr_t y)
{
  return (const char *)(y > UINTPTR_MAX - x ? UINTPTR_MAX : x + y);
}

/* Return whether any of the eight words at P holds a byte equal to the
   one repeated in C.  */
static __always_inline int
has_eq_block (const op_t *p, op_t c)
{
  return (find_eq_all (p[0], c) | find_eq_all (p[1], c)
	  | find_eq_all (p[2], c) | find_eq_all (p[3], c)
	  | find_eq_all (p[4], c) | find_eq_all (p[5], c)
	  | find_eq_all (p[6], c) | find_eq_all (p[7], c)) != 0;
}

/* Search no more than N bytes of S for C.  */
void *
__memchr (void const *s, int c_in, size_t n)
{
  if (__glibc_unlikely (n == 0))
    return NULL;

  /* Read the first word, but munge it so that bytes before the array
     will not match goal.  */
  const op_t *word_ptr = PTR_ALIGN_DOWN (s, sizeof (op_t));
  uintptr_t s_int = (uintptr_t) s;

  op_t word = *word_ptr;
  op_t repeated_c = repeat_bytes (c_in);
  /* Compute the address of the last byte taking in consideration possible
     overflow.  */
  const char *lbyte = sadd (s_int, n - 1);
  /* And also the address of the word containing the last byte. */
  const op_t *lword = (const op_t *) PTR_ALIGN_DOWN (lbyte, sizeof (op_t));

  find_t mask = shift_find (find_eq_all (word, repeated_c), s_int);
  if (mask != 0)
    {
      char *ret = (char *) s + index_first (mask);
      return (ret <= lbyte) ? ret : NULL;
    }
  if (word_ptr == lword)
    return NULL;

  string_prefetch_initial (word_ptr,
			   (const char *) lword - (const char *) word_ptr);

  /* Test a block of eight words per branch, merging their match masks, and
     leave a block that matches to the word loop below, which reads it
     again and finds the first match.  The block stops short of LWORD, whose
     match may lie past the end of the array.  The block is aligned to its
     own size, so that it never reaches into another page: N may be larger
     than the array, as long as there is a match before its end.  A short
     scan, which the blocks cannot help, skips them.  */
  ++word_ptr;
  if (lword - word_ptr >= 16)
    {
      /* A machine that sets STRING_SCAN_PREFETCH_AHEAD hints the lines up
	 to that far ahead once, and then the line that far ahead of each
	 block for as long as it holds part of the array, so that no hint
	 lands past the end.  The others hint as each word and block go.  */
      if (STRING_SCAN_PREFETCH_AHEAD != 0
	  && ((const char *) lword - (const char *) word_ptr
	      >= STRING_SCAN_PREFETCH_AHEAD))
	string_prefetch_scan_initial (word_ptr);

      while ((uintptr_t) word_ptr % (8 * sizeof (op_t)) != 0)
	{
	  if (STRING_SCAN_PREFETCH_AHEAD == 0)
	    string_prefetch (word_ptr);
	  word = *word_ptr;
	  if (has_eq (word, repeated_c))
	    return (char *) word_ptr + index_first_eq (word, repeated_c);
	  ++word_ptr;
	}
      if (STRING_SCAN_PREFETCH_AHEAD != 0)
	while ((const char *) lword - (const char *) word_ptr
	       >= STRING_SCAN_PREFETCH_AHEAD)
	  {
	    string_prefetch_scan (word_ptr);
	    if (has_eq_block (word_ptr, repeated_c))
	      goto block_found;
	    word_ptr += 8;
	  }
      while (lword - word_ptr >= 8)
	{
	  if (has_eq_block (word_ptr, repeated_c))
	    break;
	  if (STRING_SCAN_PREFETCH_AHEAD == 0)
	    string_prefetch (word_ptr);
	  word_ptr += 8;
	}
    }
 block_found:

  word = *word_ptr;
  /* With the -funroll-loops that sysdeps/alpha/Makefile gives this file,
     GCC unrolls this loop.  On alpha that made some scans of 96 to 512
     bytes in cache up to 27% faster, but those of 16 to 64 bytes up to
     21% slower, and scans from 16 bytes to 4K slower on average.  The
     choice is empirical.  */
#pragma GCC unroll 1
  while (word_ptr != lword)
    {
      if (STRING_SCAN_PREFETCH_AHEAD == 0)
	string_prefetch (word_ptr);
      if (has_eq (word, repeated_c))
	return (char *) word_ptr + index_first_eq (word, repeated_c);
      word = *++word_ptr;
    }

  if (has_eq (word, repeated_c))
    {
      /* We found a match, but it might be in a byte past the end of the
	 array.  */
      char *ret = (char *) word_ptr + index_first_eq (word, repeated_c);
      if (ret <= lbyte)
	return ret;
    }
  return NULL;
}
#ifndef MEMCHR
weak_alias (__memchr, memchr)
libc_hidden_builtin_def (memchr)
#endif
