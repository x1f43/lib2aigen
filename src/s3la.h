/*
 * s3la.h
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

#include <art.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define sxname				"lart"

#undef __HEAD_CAST_DECK__
#define __HEAD_CAST_DECK__		0

#undef __PATH_FOR_DECK__
#define __PATH_FOR_DECK__		1

#define x1f4_find_s3path(___l, ___k, ___s, ___d) \
    ({									      \
	*(___d) = art_search((___l), (unsigned char *) (___k), (___s));	      \
									      \
	1;								      \
    })

#define x1f4_fini_s3deck(___l) \
    ({									      \
	/* fprintf(stderr, "LART size is %d\n", (int) art_size(*(___l))); */  \
	art_tree_destroy(*(___l));					      \
									      \
	0;								      \
    })

#define x1f4_init_s3deck(___l, ___b, ___a) \
    ({									      \
	*(___l) = malloc(sizeof(art_tree));				      \
	art_tree_init(*(___l));						      \
									      \
	0;								      \
    })

#define __HEAD_NOTE_DECK__		0

#define x1f4_lime_s3deck(___l, ___c, ___f) \
    ({									      \
	0;								      \
    })

#define x1f4_list_s3deck(___l, ___c, ___f, ___m) \
    ({									      \
	0;								      \
    })

#define x1f4_post_s3path(___l, ___k, ___s, ___d) \
    ({									      \
	art_insert((___l), (unsigned char *) (___k), (___s), (___d));	      \
									      \
	0;								      \
    })

#endif				/* __LIBx1f4l2_S3JA_H__ */
