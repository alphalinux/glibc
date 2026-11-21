/* Multiple versions of memset.  Alpha version.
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
# undef memset
# define memset __redirect_memset
# include <string.h>
# include <init-arch.h>

extern __typeof (__redirect_memset) __libc_memset;

extern __typeof (__redirect_memset) __memset_generic attribute_hidden;
extern __typeof (__redirect_memset) __memset_ev6 attribute_hidden;
extern __typeof (__redirect_memset) __memset_ev7 attribute_hidden;

static inline __typeof (__redirect_memset) *
select_memset_ifunc (void)
{
  unsigned long int implver = alpha_implver ();

  if (implver >= ALPHA_IMPL_EV7)
    return __memset_ev7;
  if (implver == ALPHA_IMPL_EV6)
    return __memset_ev6;

  return __memset_generic;
}

libc_ifunc (__libc_memset, select_memset_ifunc ());

# undef memset
strong_alias (__libc_memset, memset);
/* Internal callers reach this through __GI_memset.  Alias it to the IFUNC
   so that they get the implementation chosen for this CPU too.  */
# ifdef SHARED
__hidden_ver1 (__libc_memset, __GI_memset, __redirect_memset)
  __attribute__ ((visibility ("hidden"))) __attribute_copy__ (memset);
# endif
#else
# include <string/memset.c>
#endif
