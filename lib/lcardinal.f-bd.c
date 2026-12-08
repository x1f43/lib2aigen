/*
 * lcardinal.f-bd.c
 * Copyright (C) 2002-2008, Ciprian Niculescu
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include <config.h>

#include <stdio.h>

#if defined LIBx1f4i0
# include <inter.h>
#endif				/* LIBx1f4i0 */
#if !defined LIBx1f4i0
# include <lcardinal.p-bd.h>
#endif				/* !LIBx1f4i0 */

#define BASE_SIZE		(SIZEOF_UNSIGNED_LONG << 3)
#define THIS_SIZE		(BASE_SIZE << 1)

int
x1f4_fprint_bdlcardinal(FILE *file, unsigned b, unsigned long c)
{
    char data[THIS_SIZE], *mode;

    mode = data + THIS_SIZE;
    x1f4_xprint_bdlcardinal(&mode, b, c);

    return fprintf(file, "%.*s", (int) (data + THIS_SIZE - mode), mode);
}
