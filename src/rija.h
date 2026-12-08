/*
 * rija.h
 * Copyright (C) 2018, 2021, 2022, 2024, Ciprian Niculescu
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

#ifndef __LIBx1f4l2_RIJA_H__
#define __LIBx1f4l2_RIJA_H__

#include <Judy.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#if SIZEOF_VOID_P == SIZEOF_LONG
# define integral_q			unsigned long
#else
# define integral_q			unsigned
#endif				/* SIZEOF_VOID_P == SIZEOF_LONG */

#define rxname				"jL"

#define x1f4_pass_rideck(___l, ___k) \
    ({									      \
	int ___r;							      \
									      \
	JLD(___r, riar, (___k));					      \
									      \
	!___r;								      \
    })

#define x1f4_find_rideck(___l, ___k, ___d) \
    ({									      \
	Word_t *___p;							      \
	integral_q ___x;						      \
									      \
	___x = *(integral_q *) (___k);					      \
	___x = __builtin_bswap64(___x);					      \
	JLG(___p, riar, ___x);						      \
									      \
	___p != NULL;							      \
    })

#define x1f4_fini_rideck(___l) \
    ({									      \
	Word_t ___w;							      \
									      \
	JLFA(___w, riar);						      \
	/* fprintf(stderr, "freed %lu bytes\n", ___w); */		      \
									      \
	0;								      \
    })

#define x1f4_flow_rideck(___l)		0

#define x1f4_init_rideck(___l, ___b, ___a) \
    ({									      \
	*(___l) = NULL;							      \
	riar = NULL;							      \
									      \
	0;								      \
    })

#define x1f4_lime_rideck(___l, ___c, ___f) \
    ({									      \
	integral_q ___i;						      \
	void *___p;							      \
									      \
	___i = 0;							      \
	JLF(___p, riar, ___i);						      \
	while (___p != NULL) {						      \
	    (___f)((___c), ___p);					      \
	    JLN(___p, riar, ___i);					      \
	}								      \
									      \
	0;								      \
    })

#define x1f4_list_rideck(___l, ___c, ___f, ___m) \
    ({									      \
	integral_q ___i;						      \
	void *___p;							      \
									      \
	___i = 0;							      \
	JLF(___p, riar, ___i);						      \
	while (___p != NULL) {						      \
	    (___f)((___c), (char *) &___i);				      \
	    JLN(___p, riar, ___i);					      \
	}								      \
									      \
	0;								      \
    })

#define x1f4_post_rideck(___l, ___k, ___d) \
    ({									      \
	Word_t *___p;							      \
									      \
	JLI(___p, riar, *(integral_q *) (___k));			      \
	*___p = (Word_t) ___d;						      \
									      \
	0;								      \
    })

#undef x1f4_post_rideck

#define x1f4_post_rideck(___l, ___k, ___d) \
    ({									      \
	Word_t *___p;							      \
	integral_q ___x;						      \
									      \
	___x = *(integral_q *) (___k);					      \
	___x = __builtin_bswap64(___x);					      \
	JLI(___p, riar, ___x);						      \
	*___p = (Word_t) ___d;						      \
									      \
	0;								      \
    })

static void *riar;

#endif				/* __LIBx1f4l2_RIJA_H__ */
