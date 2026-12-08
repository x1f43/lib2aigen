/*
 * line.c
 * Copyright (C) 2015, Ciprian Niculescu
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

#include <config.h>

#if defined HAVE_LIBx1f4l0
# include <libx1f4l0.h>
#endif				/* HAVE_LIBx1f4l0 */
#include <stdio.h>

#include <libx1f4l2.h>
# if !defined HAVE_LIBx1f4l0
# include <balist.h>
#endif				/* !HAVE_LIBx1f4l0 */

static int ever_side(const char *, void *);

static int
ever_side(const char *self, void *xa11)
{
    int status;
    unsigned post, size;

    x1f4_post_balist(xa11, &post);
    x1f4_size_balist(xa11, &size);

    if (post | size) {
	status = 1;
	fprintf(stderr, "%s: losing memory (%u node%s, %u byte%s)\n", self,
		post, post ^ 1 ? "s" : "", size, size ^ 1 ? "s" : "");
    } else {
	status = 0;
    }

    return status;
}


int
libx1f4l2_fast_away(const char *self, void *trans, void *away,
		    int (*fast)(void *))
{
    int status;
    void *xa11;

    status = x1f4_init_balist(&xa11);
    if (status) {
    } else {
	int excess;
	struct x1f4_trans_type *trans_data;

	trans_data = trans;

	trans_data->free = x1f4_free_balist;
	trans_data->link = x1f4_link_balist;
	trans_data->mode = x1f4_mode_balist;

	trans_data->data = xa11;

	status = fast(away);

	excess = ever_side(self, xa11);
	if (excess) {
	    if (status) {
	    } else {
		status = excess;
	    }
	}

	excess = x1f4_fini_balist(&xa11);
	if (excess) {
	    if (status) {
	    } else {
		status = excess;
	    }
	}
    }

    return status;
}
