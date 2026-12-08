/*
 * xalist.h
 * Copyright (C) 2006-2007, Ciprian Niculescu
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 */

#ifndef __LIBx1f4_XALIST_H__
#define __LIBx1f4_XALIST_H__

extern int x1f4_fini_xalist(void **);
extern int x1f4_free_xalist(void *, void *);
extern int x1f4_init_xalist(void **);
extern int x1f4_link_xalist(void *, void **, unsigned);
extern int x1f4_mode_xalist(void *, void **, unsigned);
extern int x1f4_post_xalist(void *, unsigned *);
extern int x1f4_size_xalist(void *, unsigned *);

#endif				/* __LIBx1f4_XALIST_H__ */
