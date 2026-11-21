/* Symbol redirection for loader/static initialization code.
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

#ifndef _DL_IFUNC_GENERIC_H
#define _DL_IFUNC_GENERIC_H

/* Only the static dynamic linker needs these: the real ld.so pulls the
   same multiarch objects in as libc does, and each _ev6/_ev67 wrapper
   never defines the plain name in that case, leaving it to the safe
   baseline (_ev5/generic).  Redirecting here too would just be
   redundant for the shared build.  */
#ifndef SHARED

asm ("memcpy = __memcpy_generic");
asm ("memset = __memset_generic");
asm ("strlen = __strlen_ev5");

#endif /* !SHARED */

#endif
