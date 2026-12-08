/*
 * bqfx.h
 * Copyright (C) 2018, 2019, Ciprian Niculescu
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

#ifndef __LIBx1f4l2_BQFX_H__
#define __LIBx1f4l2_BQFX_H__

#include <stddef.h>

#define __BPFSET__			1
#define __BQFSET__			2
#define __BSFSET__			3

#define __XXRATE__			__BQFSET__

#define ____XXRATE__			__XXRATE__

#if ____XXRATE__ == __BPFSET__
# define bqline				"BP"
#elif __XXRATE__ == __BQFSET__
# define bqline				"BQ"
#elif __XXRATE__ == __BSFSET__
# define bqline				"BS"
#endif				/* ____XXRATE__ == __BPFSET__ */

#if ____XXRATE__ == __BPFSET__
# define bqname				"bp"
#elif __XXRATE__ == __BQFSET__
# define bqname				"bq"
#elif __XXRATE__ == __BSFSET__
# define bqname				"bs"
#endif				/* ____XXRATE__ == __BPFSET__ */

#if ____XXRATE__ == __BPFSET__
# define x1f4_bqfset_type		x1f4_bpfset_type
#elif __XXRATE__ == __BSFSET__
# define x1f4_bqfset_type		x1f4_bsfset_type
#endif				/* ____XXRATE__ == __BPFSET__ */

#if ____XXRATE__ == __BPFSET__
# define x1f4_case_bqfset		x1f4_case_bpfset
# define x1f4_cast_bqfset(a, b)		0
# define x1f4_cast_bqpset		x1f4_cast_bppset
# define x1f4_find_bqfset(a, b, c)	0
# define x1f4_find_bqpset		x1f4_find_bppset
# define x1f4_fini_bqfset		x1f4_fini_bpfset
# define x1f4_flow_bqpset		x1f4_flow_bppset
# define x1f4_init_bqfset		x1f4_init_bpfset
# define x1f4_lime_bqfset		x1f4_lime_bpfset
# define x1f4_post_bqfset(a, b, c)	((integral_q) (data = NULL))
# define x1f4_post_bqpset		x1f4_post_bppset
#elif __XXRATE__ == __BSFSET__
# define x1f4_case_bqfset		x1f4_case_bsfset
# define x1f4_cast_bqfset(a, b)		0
# define x1f4_cast_bqpset(a, b)		0
# define x1f4_find_bqfset(a, b, c)	0
# define x1f4_find_bqpset		x1f4_find_bspset
# define x1f4_fini_bqfset		x1f4_fini_bsfset
# define x1f4_flow_bqpset		x1f4_flow_bspset
# define x1f4_init_bqfset		x1f4_init_bsfset
# define x1f4_lime_bqfset		x1f4_lime_bsfset
# define x1f4_post_bqfset(a, b, c)	((integral_q) (data = NULL))
# define x1f4_post_bqpset		x1f4_post_bspset
#endif				/* ____XXRATE__ == __BPFSET__ */

#if ____XXRATE__ == __BPFSET__
# undef X1f4_BQFSET_SIZE_FRAME
#elif __XXRATE__ == __BQFSET__
#elif __XXRATE__ == __BSFSET__
# undef X1f4_BQFSET_SIZE_FRAME
#endif				/* ____XXRATE__ == __BPFSET__ */

#if ____XXRATE__ == __BPFSET__
# define X1f4_BQFSET_SIZE_FRAME		0
#elif __XXRATE__ == __BQFSET__
#elif __XXRATE__ == __BSFSET__
# define X1f4_BQFSET_SIZE_FRAME		0
#endif				/* ____XXRATE__ == __BPFSET__ */

#if ____XXRATE__ == __BPFSET__
# define __RULE_SIZE__			0
#elif __XXRATE__ == __BSFSET__
# define __RULE_SIZE__			0
#else
# define __RULE_SIZE__			1
#endif				/* ____XXRATE__ == __BPFSET__ */

#endif				/* __LIBx1f4l2_BQFX_H__ */
