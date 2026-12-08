/*
 * s3yr.h
 * Copyright (C) 2008-2014, 2018-2025, Ciprian Niculescu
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

#ifndef __LIBx1f4l2_S3YR_H__
#define __LIBx1f4l2_S3YR_H__

/*
 * hybrid (fixed length) sorted array radix tree
 */
#define __RIDECK__			32

/*
 * hybrid (fixed length) sorted set radix tree
 */
#define __RISSET__			33

/*
 * hybrid (compact) sorted array radix tree
 */
#define __SIDECK__			34

#define __PATH_FOR_DECK__		0

#define __SIZED_DECK__			__COMPACT_DECK__

#define __XXDECK__			__RISSET__

#define ____XXDECK__			__XXDECK__

#if ____XXDECK__ == __RIDECK__
# define sxname				"ri"
#elif __XXDECK__ == __RISSET__
# define sxname				"r1"
#elif __XXDECK__ == __SIDECK__
# define sxname				"si"
#endif				/* ____XXDECK__ == __RIDECK__ */

#if ____XXDECK__ == __SIDECK__
# undef __PATH_FOR_DECK__
# define __PATH_FOR_DECK__		1
#endif				/* ____XXDECK__ == __SIDECK__ */

#if ____XXDECK__ == __SIDECK__
# define __ELASTIC_DECK__		1
#else
# define __ELASTIC_DECK__		0
#endif				/* ____XXDECK__ == __SIDECK__ */

#define __COMPACT_DECK__		!__ELASTIC_DECK__

#if ____XXDECK__ == __RIDECK__
# define x1f4_s3deck_type		x1f4_rideck_type
#elif __XXDECK__ == __RISSET__
# define x1f4_s3deck_type		x1f4_risset_type
#elif __XXDECK__ == __SIDECK__
# define x1f4_s3deck_type		x1f4_sideck_type
#endif				/* ____XXDECK__ == __RIDECK__ */

#if ____XXDECK__ == __RIDECK__
# define x1f4_fini_s3deck		x1f4_fini_rideck
# define x1f4_flow_s3deck		x1f4_flow_rideck
# define x1f4_init_s3deck		x1f4_init_rideck
# define x1f4_post_s3deck		x1f4_post_rideck
# define x1f4_rush_s3deck		x1f4_rush_rideck
#elif __XXDECK__ == __RISSET__
# define x1f4_fini_s3deck		x1f4_fini_risset
# define x1f4_flow_s3deck		x1f4_flow_risset
# define x1f4_init_s3deck		x1f4_init_risset
# define x1f4_post_s3deck(a, b, c)	x1f4_post_risset(a, b)
# define x1f4_rush_s3deck		x1f4_rush_risset
#elif __XXDECK__ == __SIDECK__
# define x1f4_fini_s3deck		x1f4_fini_sideck
# define x1f4_flow_s3deck		x1f4_flow_sideck
# define x1f4_init_s3deck		x1f4_init_sideck
# define x1f4_post_s3path		x1f4_post_sipath
# define x1f4_rush_s3deck		x1f4_rush_sideck
#endif				/* ____XXDECK__ == __RIDECK__ */

#endif				/* __LIBx1f4l2_S3YR_H__ */
