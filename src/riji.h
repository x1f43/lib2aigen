/*
 * riji.h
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

#ifndef __LIBx1f4l2_RIJI_H__
#define __LIBx1f4l2_RIJI_H__

#include <Judy.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#if SIZEOF_VOID_P == SIZEOF_LONG
# define integral_q			unsigned long
#else
# define integral_q			unsigned
#endif				/* SIZEOF_VOID_P == SIZEOF_LONG */

#define rxname				"j1"

#define x1f4_pass_rideck(___l, ___k) \
    ({									      \
	int ___r;							      \
									      \
	J1U(___r, riar, (___k));					      \
									      \
	0;								      \
    })

#define x1f4_find_rideck(___l, ___k, ___d) \
    ({									      \
	int ___p;							      \
	integral_q ___x;						      \
									      \
	___x = *(integral_q *) (___k);					      \
	___x = __builtin_bswap64(___x);					      \
	J1T(___p, riar, ___x);						      \
									      \
	___p;								      \
    })

#define x1f4_fini_rideck(___l) \
    ({									      \
	Word_t ___w;							      \
									      \
	J1FA(___w, riar);						      \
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

#define x1f4_list_rideck(___l, ___c, ___f, ___m) \
    ({									      \
	int ___p;							      \
	integral_q ___i;						      \
									      \
	___i = 0;							      \
	J1F(___p, riar, ___i);						      \
	while (___p) {							      \
	    (___f)((___c), (char *) &___i);				      \
	    J1N(___p, riar, ___i);					      \
	}								      \
									      \
	0;								      \
    })

#define x1f4_post_rideck(___l, ___k, ___d) \
    ({									      \
	int ___p;							      \
									      \
	J1S(___p, riar, *(integral_q *) (___k));			      \
									      \
	0;								      \
    })

#undef x1f4_post_rideck

#define x1f4_post_rideck(___l, ___k, ___d) \
    ({									      \
	int ___p;							      \
	integral_q ___x;						      \
									      \
	___x = *(integral_q *) (___k);					      \
	___x = __builtin_bswap64(___x);					      \
	J1S(___p, riar, ___x);						      \
									      \
	0;								      \
    })

static void *riar;

#endif				/* __LIBx1f4l2_RIJI_H__ */
