/* Multiple versions of stpncpy.  Alpha version.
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
# undef stpncpy
# define stpncpy __redirect_stpncpy
# undef __stpncpy
# define __stpncpy __redirect___stpncpy
# include <string.h>
# include <init-arch.h>

extern __typeof (__redirect___stpncpy) __libc___stpncpy;

extern __typeof (__redirect___stpncpy) ___stpncpy_ev5 attribute_hidden;
extern __typeof (__redirect___stpncpy) ___stpncpy_ev67 attribute_hidden;

static inline __typeof (__redirect___stpncpy) *
select_stpncpy_ifunc (void)
{
  if (HAS_CIX)
    return ___stpncpy_ev67;

  return ___stpncpy_ev5;
}

libc_ifunc (__libc___stpncpy, select_stpncpy_ifunc ());

# undef stpncpy
# undef __stpncpy
strong_alias (__libc___stpncpy, __stpncpy);
weak_alias (__stpncpy, stpncpy);
/* Not libc_hidden_def: string.h declared the hidden prototype under the
   redirected name, so that would alias to a __GI_ symbol nothing defines.
   Alias it to the IFUNC so internal callers also get the implementation
   chosen for this CPU.  */
# ifdef SHARED
__hidden_ver1 (__stpncpy, __GI___stpncpy, __redirect___stpncpy)
  __attribute__ ((visibility ("hidden"))) __attribute_copy__ (stpncpy);
# endif
#endif
