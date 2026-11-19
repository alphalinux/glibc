/* stpcpy for Alpha, EV67 version for multiarch dispatch.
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

#include <sysdep.h>

/* Rename unconditionally, in both the libc and rtld builds: the plain
   "__stpcpy" name is reserved for whichever wrapper is the safe rtld
   bootstrap default (stpcpy_ev5.S), so this file must never define it,
   in either build.  */
#if IS_IN (libc) || IS_IN (rtld)
# define __stpcpy ___stpcpy_ev67
#endif

#if IS_IN (libc)
# undef weak_alias
# define weak_alias(a, b)

# undef libc_hidden_def
# define libc_hidden_def(name)

# undef libc_hidden_builtin_def
# define libc_hidden_builtin_def(name)
#endif

#include <sysdeps/alpha/alphaev67/stpcpy.S>
