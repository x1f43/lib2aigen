/*
 * rixx.h
 * Copyright (C) 2021, 2022, 2024, 2025, Ciprian Niculescu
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

#ifndef __LIBx1f4l2_RIXX_H__
#define __LIBx1f4l2_RIXX_H__

#define __BQFSET__			7

#define __RISSET__			8

#define __RIDECK__			9

#define __STREAM__			64

/*
 * foreign ds
 */
#define __JALIEN__			128

/*
 * foreign ds
 */
#define __JARRAY__			129

#define __XXDECK__			__RISSET__

#define ____XXDECK__			__XXDECK__

#if ____XXDECK__ == __BQFSET__
# define rxname				"bQ"
#elif __XXDECK__ == __RIDECK__
# define rxname				"ri"
#elif __XXDECK__ == __RISSET__
# define rxname				"r1"
#elif __XXDECK__ == __STREAM__
# define rxname				"sb"
#endif				/* ____XXDECK__ == __BQFSET__ */

#if ____XXDECK__ == __BQFSET__
# define x1f4_rideck_type		x1f4_bqfset_type
#elif __XXDECK__ == __RIDECK__
#elif __XXDECK__ == __RISSET__
# define x1f4_rideck_type		x1f4_risset_type
#elif __XXDECK__ == __STREAM__
# define x1f4_rideck_type		x1f4_bqfset_type
#endif				/* ____XXDECK__ == __BQFSET__ */

#if ____XXDECK__ == __BQFSET__
# define x1f4_copy_rideck		x1f4_copy_bqfset
# define x1f4_find_rideck(a, b, c)	x1f4_find_bqpset(a, *(void **) b)
# define x1f4_fini_rideck		x1f4_fini_bqfset
# define x1f4_flow_rideck		x1f4_flow_bqpset
# define x1f4_init_rideck		x1f4_init_bqfset
# define x1f4_list_rideck(a, b, c, d)	0
# define x1f4_post_rideck(a, b, c)	x1f4_post_bqpset(a, *(void **) b)
# define x1f4_text_rideck		x1f4_text_bqfset
#elif __XXDECK__ == __RIDECK__
#elif __XXDECK__ == __RISSET__
# define x1f4_copy_rideck		x1f4_copy_risset
# define x1f4_find_rideck(a, b, c)	x1f4_find_risset(a, b)
# define x1f4_fini_rideck		x1f4_fini_risset
# define x1f4_flow_rideck		x1f4_flow_risset
# define x1f4_init_rideck		x1f4_init_risset
# define x1f4_list_rideck		x1f4_list_risset
# define x1f4_post_rideck(a, b, c)	x1f4_post_risset(a, b)
# define x1f4_text_rideck		x1f4_text_risset
#elif __XXDECK__ == __STREAM__
# define x1f4_copy_rideck		x1f4_copy_bqfset
# define x1f4_find_rideck(a, b, c)	libx1f4l2_find_card(a, b)
# define x1f4_fini_rideck		x1f4_fini_bqfset
# define x1f4_flow_rideck(a)		0
# define x1f4_init_rideck		libx1f4l2_init_card
# define x1f4_list_rideck(a, b, c, d)	0
# define x1f4_post_rideck(a, b, c)	libx1f4l2_post_card(a, b)
# define x1f4_text_rideck		x1f4_text_bqfset
#endif				/* ____XXDECK__ == __BQFSET__ */

#if ____XXDECK__ == __RIDECK__
# define __find_none__			0
#else
# define __find_none__			1
#endif				/* ____XXDECK__ == __RIDECK__ */

#if __find_none__
# define __find_decls__
#else
# define __find_args__			&data
# define __find_decls__			const void *data;
#endif				/* __find_none__ */

#if ____XXDECK__ == __BQFSET__
#elif __XXDECK__ == __JALIEN__
# include <riji.h>
#elif __XXDECK__ == __JARRAY__
# include <rija.h>
#endif				/* ____XXDECK__ == __BQFSET__ */

#endif				/* __LIBx1f4l2_RIXX_H__ */
