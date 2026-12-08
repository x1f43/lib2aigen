/*
 * yirs.h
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

#ifndef __LIBx1f4l2_YIRS_H__
#define __LIBx1f4l2_YIRS_H__

#define __YSRATE__			1

/*
 * foreign ds
 */
#define __JALIEN__			128

#define __PIRATE__			__YSRATE__

#define ____PIRATE__			__PIRATE__

#if ____PIRATE__ == __YSRATE__
# define yyname				"ys"
#endif				/* ____PIRATE__ == __YSRATE__ */

#if ____PIRATE__ == __YSRATE__
#elif 0
# define x1f4_ysrate_type		x1f4_??rate_type
#endif				/* ____PIRATE__ == __YSRATE__ */

#if ____PIRATE__ == __YSRATE__
#elif 0
# define x1f4_fini_ysrate		x1f4_fini_??rate
# define x1f4_init_ysrate		x1f4_init_??rate
# define x1f4_land_ysrate		x1f4_land_??rate
# define x1f4_peek_ysrate		x1f4_peek_??rate
# define x1f4_seek_ysrate		x1f4_seek_??rate
# define x1f4_size_ysrate		x1f4_size_??rate
#endif				/* ____PIRATE__ == __YSRATE__ */

#if ____PIRATE__ == __YSRATE__
#elif __PIRATE__ == __JALIEN__
# include <yiji.h>
#endif				/* ____PIRATE__ == __YSRATE__ */

#endif				/* __LIBx1f4l2_YIRS_H__ */
