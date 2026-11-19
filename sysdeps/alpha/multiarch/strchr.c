/* Multiple versions of strchr.  Alpha version.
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
# undef strchr
# define strchr __redirect_strchr
# include <string.h>
# include <init-arch.h>

extern __typeof (__redirect_strchr) __libc_strchr;

extern __typeof (__redirect_strchr) __strchr_ev5 attribute_hidden;
extern __typeof (__redirect_strchr) __strchr_ev67 attribute_hidden;

static inline __typeof (__redirect_strchr) *
select_strchr_ifunc (void)
{
  if (HAS_CIX)
    return __strchr_ev67;

  return __strchr_ev5;
}

libc_ifunc (__libc_strchr, select_strchr_ifunc ());

# undef strchr
strong_alias (__libc_strchr, strchr);
weak_alias (strchr, index);
/* Internal callers reach this through __GI_strchr.  Alias it to the IFUNC
   so that they get the implementation chosen for this CPU too.  */
# ifdef SHARED
__hidden_ver1 (__libc_strchr, __GI_strchr, __redirect_strchr)
  __attribute__ ((visibility ("hidden"))) __attribute_copy__ (strchr);
# endif
#endif
