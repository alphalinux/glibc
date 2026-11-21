/* memcpy for Alpha EV7 (21364).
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

/* The EV6 version with its aligned dispatch replaced: from 256 bytes
   both pointers word aligned go to __memcpy_bulk_ev7, which does not
   claim lines with wh64, and 64 to 255 bytes to __memcpy_plain_ev6.
   The threshold is empirical.  */

#define MEMCPY __memcpy_ev7
#define MEMCPY_EV7 1
#include "memcpy_ev6.c"
