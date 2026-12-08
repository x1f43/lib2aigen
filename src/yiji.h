/*
 * yiji.h
 * Copyright (C) 2018, 2021, 2022, 2024, 2025, Ciprian Niculescu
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

#ifndef __LIBx1f4l2_YIJI_H__
#define __LIBx1f4l2_YIJI_H__

#include <Judy.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#if SIZEOF_VOID_P == SIZEOF_LONG
# define integral_q			unsigned long
#else
# define integral_q			unsigned
#endif				/* SIZEOF_VOID_P == SIZEOF_LONG */

#define yyname				"j1"

#define x1f4_peek_ysrate(___l, ___s, ___f) \
    ({									      \
	int ___p;							      \
									      \
	J1BC(___p, yiar, ___s, fiar);					      \
	*(___f) = &fiar;						      \
									      \
	0;								      \
    })

#define x1f4_seek_ysrate(___l, ___k, ___m, ___y, ___d) \
    ({									      \
	int ___p;							      \
									      \
	*(___y) = J1C(___p, yiar, 0, *(integral_q *) (___k));		      \
									      \
	0;								      \
    })

#undef x1f4_seek_ysrate

#define x1f4_seek_ysrate(___l, ___k, ___m, ___y, ___d) \
    ({									      \
	*(___y) = Judy1Count(yiar, 0, *(integral_q *) (___k), PJE0);	      \
									      \
	0;								      \
    })

#define x1f4_size_ysrate(___l, ___y) \
    ({									      \
	*(___y) = Judy1Count(yiar, 0, ~(integral_q) 0, PJE0);		      \
									      \
	0;								      \
    })

#define x1f4_fini_ysrate(___l) \
    ({									      \
	Word_t ___w;							      \
									      \
	J1FA(___w, yiar);						      \
	/* fprintf(stderr, "freed %lu bytes\n", ___w); */		      \
									      \
	0;								      \
    })

#define x1f4_flow_ysrate(___l)		0

#define x1f4_init_ysrate(___l, ___b, ___a) \
    ({									      \
	*(___l) = NULL;							      \
	yiar = NULL;							      \
									      \
	0;								      \
    })

#define x1f4_land_ysrate(___l, ___k, ___m, ___d) \
    ({									      \
	int ___p;							      \
									      \
	J1S(___p, yiar, *(integral_q *) (___k));			      \
									      \
	0;								      \
    })

static Word_t fiar;
static void *yiar;

#endif				/* __LIBx1f4l2_YIJI_H__ */
