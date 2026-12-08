/*
 * balist.h
 * Copyright (C) 2006-2012, 2014, Ciprian Niculescu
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

#ifndef __LIBx1f4_BALIST_H__
#define __LIBx1f4_BALIST_H__

extern int x1f4_call_balist
    (void *, void *, void (*)(void *, void *, unsigned));
extern int x1f4_fini_balist(void **);
extern int x1f4_free_balist(void *, void *);
extern int x1f4_init_balist(void **);
extern int x1f4_link_balist(void *, void **, unsigned);
extern int x1f4_mode_balist(void *, void **, unsigned);
extern int x1f4_post_balist(void *, unsigned *);
extern int x1f4_size_balist(void *, unsigned *);

#endif				/* __LIBx1f4_BALIST_H__ */
