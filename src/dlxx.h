/*
 * dlxx.h
 * Copyright (C) 2008-2010, Ciprian Niculescu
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

#ifndef __LIBx1f4l2_DLXX_H__
#define __LIBx1f4l2_DLXX_H__

/*
 * unrolled list
 */
#define __DLLIST__			1

#define __XXLIST__			__DLLIST__

#define ____XXLIST__			__XXLIST__

#if ____XXLIST__ == __DLLIST__
# define dlname				"dl"
#endif				/* ____XXLIST__ == __DLLIST__ */

#if ____XXLIST__ == __DLLIST__
# define __HEAD_NEXT_LIST__		0
#endif				/* ____XXLIST__ == __DLLIST__ */

#if ____XXLIST__ == __DLLIST__
# define __HEAD_REEL_LIST__		1
#endif				/* ____XXLIST__ == __DLLIST__ */

#if ____XXLIST__ == __DLLIST__
#endif				/* ____XXLIST__ == __DLLIST__ */

#endif				/* __LIBx1f4l2_DLXX_H__ */
