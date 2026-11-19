/* Multiple versions of stpcpy.  Alpha version.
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
# undef stpcpy
# define stpcpy __redirect_stpcpy
# undef __stpcpy
# define __stpcpy __redirect___stpcpy
/* string.h defines __stpcpy as a macro calling __builtin_stpcpy, and
   redirects __builtin_stpcpy back to __stpcpy in the static library;
   both get in the way of redirecting the name here.  */
# define __NO_STRING_INLINES
# define NO_MEMPCPY_STPCPY_REDIRECT
# include <string.h>
# include <init-arch.h>

extern __typeof (__redirect___stpcpy) __libc___stpcpy;

extern __typeof (__redirect___stpcpy) ___stpcpy_ev5 attribute_hidden;
extern __typeof (__redirect___stpcpy) ___stpcpy_ev67 attribute_hidden;

static inline __typeof (__redirect___stpcpy) *
select_stpcpy_ifunc (void)
{
  if (HAS_CIX)
    return ___stpcpy_ev67;

  return ___stpcpy_ev5;
}

libc_ifunc (__libc___stpcpy, select_stpcpy_ifunc ());

# undef stpcpy
# undef __stpcpy
strong_alias (__libc___stpcpy, __stpcpy);
weak_alias (__stpcpy, stpcpy);
/* Not libc_hidden_def: string.h declared the hidden prototype under the
   redirected name, so that would alias to a __GI_ symbol nothing defines.
   Alias both internal names to the IFUNC so internal callers also get the
   implementation chosen for this CPU.  */
# ifdef SHARED
__hidden_ver1 (__stpcpy, __GI___stpcpy, __redirect___stpcpy)
  __attribute__ ((visibility ("hidden"))) __attribute_copy__ (stpcpy);
__hidden_ver1 (__stpcpy, __GI_stpcpy, __redirect_stpcpy)
  __attribute__ ((visibility ("hidden"))) __attribute_copy__ (stpcpy);
# endif
#endif
