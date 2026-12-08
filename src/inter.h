/*
 * inter.h
 * Copyright (C) 2008-2010, 2015, 2018, 2021, 2024, 2025, Ciprian Niculescu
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

#ifndef __LIBx1f4l2_INTER_H__
#define __LIBx1f4l2_INTER_H__

extern int libx1f4l2_dash_look(void *, void *, unsigned *);
extern int libx1f4l2_dash_fare(void *, void *);
extern int libx1f4l2_dash_move(void *, void *, unsigned);
extern int libx1f4l2_dash_pick(void *, void *, unsigned *);
extern int libx1f4l2_fast_away(const char *, void *, void *, int (*)(void *));
extern int libx1f4l2_fill_line(const char *, int *, char *, unsigned);
extern int libx1f4l2_find_card(void *, void *);
extern int libx1f4l2_fine_fare(void *, void *);
extern int libx1f4l2_fine_look(void *, void *, unsigned *);
extern int libx1f4l2_fine_move(void *, void *, unsigned);
extern int libx1f4l2_fine_pick(void *, void *, unsigned *);
extern int libx1f4l2_init_card(void **, unsigned, void *);
extern int libx1f4l2_post_card(void *, void *);
extern int libx1f4l2_rate_line
    (const char *, const char *, int, int *, char **, unsigned *);
extern int libx1f4l2_read_line(const char *, int *, char **, unsigned *);

#endif				/* __LIBx1f4l2_INTER_H__ */
