/*
 * s3ja.h
 * Copyright (C) 2018, 2021, 2022, 2025, Ciprian Niculescu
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

#ifndef __LIBx1f4l2_S3JA_H__
#define __LIBx1f4l2_S3JA_H__

#include <Judy.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define sxname				"judy"

#undef __HEAD_CAST_DECK__
#define __HEAD_CAST_DECK__		0

#define x1f4_pass_s3deck(___l, ___k) \
    ({									      \
	int ___r;							      \
									      \
	JSLD(___r, (___l), (uint8_t *) (___k));				      \
									      \
	!___r;								      \
    })

#define x1f4_find_s3deck(___l, ___k, ___d) \
    ({									      \
	Word_t *___p;							      \
									      \
	JSLG(___p, (___l), (uint8_t *) (___k));				      \
									      \
	___p != NULL;							      \
    })

#define x1f4_fini_s3deck(___l) \
    ({									      \
	Word_t ___w;							      \
									      \
	JSLFA(___w, *(___l));						      \
	/* fprintf(stderr, "freed %lu bytes\n", ___w); */		      \
									      \
	0;								      \
    })

#define x1f4_init_s3deck(___l, ___b, ___a) \
    ({									      \
	*(___l) = NULL;							      \
									      \
	0;								      \
    })

#define __HEAD_NOTE_DECK__		0

#define x1f4_lime_s3deck(___l, ___c, ___f) \
    ({									      \
	uint8_t ___v[8192];						      \
	void *___p;							      \
									      \
	___v[0] = 0;							      \
	JSLF(___p, (___l), ___v);					      \
	while (___p != NULL) {						      \
	    (___f)((___c), ___p);					      \
	    JSLN(___p, (___l), ___v);					      \
	}								      \
									      \
	0;								      \
    })

#define x1f4_list_s3deck(___l, ___c, ___f, ___m) \
    ({									      \
	uint8_t *___i;							      \
	void *___p;							      \
									      \
	___i = (uint8_t *) (___m);					      \
	___i[0] = 0;							      \
	JSLF(___p, (___l), ___i);					      \
	while (___p != NULL) {						      \
	    (___f)((___c), (char *) ___i, strlen((char *) ___i));	      \
	    JSLN(___p, (___l), ___i);					      \
	}								      \
									      \
	0;								      \
    })

#define x1f4_post_s3deck(___l, ___k, ___d) \
    ({									      \
	Word_t *___p;							      \
									      \
	JSLI(___p, (___l), (uint8_t *) (___k));				      \
	*___p = (Word_t) ___d;						      \
									      \
	0;								      \
    })

#undef __post_args
#define __post_args			void **rift

#undef __post_copy
#define __post_copy			list = *rift

#undef __post_line
#define __post_line			void *list

#undef __post_list
#define __post_list(a)			&(a)

#undef __post_type
#define __post_type			void **

#undef __post_wrap
#define __post_wrap			*rift = list

#endif				/* __LIBx1f4l2_S3JA_H__ */
