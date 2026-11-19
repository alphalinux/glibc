/* Multiple versions of strncat.  Alpha version.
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
# undef strncat
# define strncat __redirect_strncat
# include <string.h>
# include <init-arch.h>

extern __typeof (__redirect_strncat) __libc_strncat;

extern __typeof (__redirect_strncat) __strncat_ev5 attribute_hidden;
extern __typeof (__redirect_strncat) __strncat_ev67 attribute_hidden;

static inline __typeof (__redirect_strncat) *
select_strncat_ifunc (void)
{
  if (HAS_CIX)
    return __strncat_ev67;

  return __strncat_ev5;
}

libc_ifunc (__libc_strncat, select_strncat_ifunc ());

# undef strncat
strong_alias (__libc_strncat, strncat);
/* Internal callers reach this through __GI_strncat.  Alias it to the IFUNC
   so that they get the implementation chosen for this CPU too.  */
# ifdef SHARED
__hidden_ver1 (__libc_strncat, __GI_strncat, __redirect_strncat)
  __attribute__ ((visibility ("hidden"))) __attribute_copy__ (strncat);
# endif
#endif
