/* Multiple versions of strcat.  Alpha version.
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
# undef strcat
# define strcat __redirect_strcat
# include <string.h>
# include <init-arch.h>

extern __typeof (__redirect_strcat) __libc_strcat;

extern __typeof (__redirect_strcat) __strcat_ev5 attribute_hidden;
extern __typeof (__redirect_strcat) __strcat_ev67 attribute_hidden;

static inline __typeof (__redirect_strcat) *
select_strcat_ifunc (void)
{
  if (HAS_CIX)
    return __strcat_ev67;

  return __strcat_ev5;
}

libc_ifunc (__libc_strcat, select_strcat_ifunc ());

# undef strcat
strong_alias (__libc_strcat, strcat);
/* Internal callers reach this through __GI_strcat.  Alias it to the IFUNC
   so that they get the implementation chosen for this CPU too.  */
# ifdef SHARED
__hidden_ver1 (__libc_strcat, __GI_strcat, __redirect_strcat)
  __attribute__ ((visibility ("hidden"))) __attribute_copy__ (strcat);
# endif
#endif
