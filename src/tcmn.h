/*
 * tcmn.h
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

#ifndef __LIBx1f4l2_TCMN_H__
#define __LIBx1f4l2_TCMN_H__

/*
 * AVL
 */
#define __TCMINI__			1

#define __XXMINI__			__TCMINI__

#define ____XXMINI__			__XXMINI__

#if ____XXMINI__ == __TCMINI__
# define tcname				"tc"
#endif				/* ____XXMINI__ == __TCMINI__ */

#if ____XXMINI__ == __TCMINI__
#endif				/* ____XXMINI__ == __TCMINI__ */

#endif				/* __LIBx1f4l2_TCMN_H__ */
