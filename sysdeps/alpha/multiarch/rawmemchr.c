/* Multiple versions of rawmemchr.  Alpha version.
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

#if IS_IN (libc)
# undef rawmemchr
# define rawmemchr __redirect_rawmemchr
# undef __rawmemchr
# define __rawmemchr __redirect___rawmemchr
# include <string.h>
# include <init-arch.h>

extern __typeof (__redirect___rawmemchr) __libc___rawmemchr;

extern __typeof (__redirect___rawmemchr) ___rawmemchr_ev5 attribute_hidden;
extern __typeof (__redirect___rawmemchr) ___rawmemchr_ev67 attribute_hidden;

static inline __typeof (__redirect___rawmemchr) *
select_rawmemchr_ifunc (void)
{
  if (HAS_CIX)
    return ___rawmemchr_ev67;

  return ___rawmemchr_ev5;
}

libc_ifunc (__libc___rawmemchr, select_rawmemchr_ifunc ());

# undef rawmemchr
# undef __rawmemchr
strong_alias (__libc___rawmemchr, __rawmemchr);
weak_alias (__rawmemchr, rawmemchr);
/* Not libc_hidden_def: string.h declared the hidden prototype under the
   redirected name, so that would alias to a __GI_ symbol nothing defines.
   Alias it to the IFUNC so internal callers also get the implementation
   chosen for this CPU.  */
# ifdef SHARED
__hidden_ver1 (__rawmemchr, __GI___rawmemchr, __redirect___rawmemchr)
  __attribute__ ((visibility ("hidden"))) __attribute_copy__ (rawmemchr);
# endif
#endif
