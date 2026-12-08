/*
 * bqja.h
 * Copyright (C) 2018, Ciprian Niculescu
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

#ifndef __LIBx1f4l2_BQJA_H__
#define __LIBx1f4l2_BQJA_H__

#include <Judy.h>
#include <stddef.h>
#include <stdio.h>

#define __SPLIT_ARRAY__			1

#define bqline				"JX"

#define x1f4_case_bqfset(___l) \
    ({									      \
	Word_t ___r;							      \
									      \
	JLC(___r, bqar, 0, -1);						      \
									      \
	___r;								      \
    })

#define x1f4_cast_bqfset(___l, ___k) \
    ({									      \
	int ___r;							      \
									      \
	JLD(___r, bqar, (Word_t) *(integral_q *) (___k));		      \
									      \
	!___r;								      \
    })

#define x1f4_find_bqfset(___l, ___k, ___d) \
    ({									      \
	Word_t *___p;							      \
									      \
	JLG(___p, bqar, (Word_t) *(integral_q *) (___k));		      \
									      \
	___p != NULL;							      \
    })

#define x1f4_fini_bqfset(___l) \
    ({									      \
	Word_t ___w;							      \
									      \
	JLFA(___w, bqar);						      \
	/* fprintf(stderr, "freed %lu bytes\n", ___w); */		      \
									      \
	0;								      \
    })

#define x1f4_init_bqfset(___l, ___b, ___a) \
    ({									      \
	*(___l) = NULL;							      \
	bqar = NULL;							      \
									      \
	0;								      \
    })

#define x1f4_post_bqfset(___l, ___k, ___d) \
    ({									      \
	Word_t *___p;							      \
									      \
	JLI(___p, bqar, (Word_t) *(integral_q *) (___k));		      \
	*(___d) = ___p;							      \
									      \
	0;								      \
    })

static void *bqar;

#endif				/* __LIBx1f4l2_BQJA_H__ */
