/* Enumerate available IFUNC implementations of a function.  Alpha version.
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

#include <assert.h>
#include <string.h>
#include <wchar.h>
#include <ifunc-impl-list.h>
#include <init-arch.h>

size_t
__libc_ifunc_impl_list (const char *name, struct libc_ifunc_impl *array,
			size_t max)
{
  size_t i = max;

  IFUNC_IMPL (i, name, memcpy,
	      IFUNC_IMPL_ADD (array, i, memcpy, IS_EV7_OR_LATER, __memcpy_ev7)
	      IFUNC_IMPL_ADD (array, i, memcpy, IS_EV6_OR_LATER, __memcpy_ev6)
	      IFUNC_IMPL_ADD (array, i, memcpy, 1, __memcpy_generic));

  IFUNC_IMPL (i, name, memset,
	      IFUNC_IMPL_ADD (array, i, memset, IS_EV7_OR_LATER, __memset_ev7)
	      IFUNC_IMPL_ADD (array, i, memset, IS_EV6_OR_LATER, __memset_ev6)
	      IFUNC_IMPL_ADD (array, i, memset, 1, __memset_generic));

  IFUNC_IMPL (i, name, rawmemchr,
	      IFUNC_IMPL_ADD (array, i, rawmemchr, HAS_CIX, ___rawmemchr_ev67)
	      IFUNC_IMPL_ADD (array, i, rawmemchr, 1, ___rawmemchr_ev5));

  IFUNC_IMPL (i, name, stpcpy,
	      IFUNC_IMPL_ADD (array, i, stpcpy, HAS_CIX, ___stpcpy_ev67)
	      IFUNC_IMPL_ADD (array, i, stpcpy, 1, ___stpcpy_ev5));

  IFUNC_IMPL (i, name, stpncpy,
	      IFUNC_IMPL_ADD (array, i, stpncpy, HAS_CIX, ___stpncpy_ev67)
	      IFUNC_IMPL_ADD (array, i, stpncpy, 1, ___stpncpy_ev5));

  IFUNC_IMPL (i, name, strcat,
	      IFUNC_IMPL_ADD (array, i, strcat, HAS_CIX, __strcat_ev67)
	      IFUNC_IMPL_ADD (array, i, strcat, 1, __strcat_ev5));

  IFUNC_IMPL (i, name, strchr,
	      IFUNC_IMPL_ADD (array, i, strchr, HAS_CIX, __strchr_ev67)
	      IFUNC_IMPL_ADD (array, i, strchr, 1, __strchr_ev5));

  IFUNC_IMPL (i, name, strlen,
	      IFUNC_IMPL_ADD (array, i, strlen, HAS_CIX, __strlen_ev67)
	      IFUNC_IMPL_ADD (array, i, strlen, 1, __strlen_ev5));

  IFUNC_IMPL (i, name, strncat,
	      IFUNC_IMPL_ADD (array, i, strncat, HAS_CIX, __strncat_ev67)
	      IFUNC_IMPL_ADD (array, i, strncat, 1, __strncat_ev5));

  return 0;
}
