/*
 * fcis.c
 * Copyright (C) 2024, 2025, Ciprian Niculescu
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

/*
 * integer set as a compact stream loaded in a B-tree.
 * integers are coded varint, bitmaps and ranges could be added.
 */

#include <config.h>

#include <stdlib.h>
#include <string.h>

#include <integral_q.h>
#include <inter.h>
#include <libx1f4l2.h>

#define BLOCK_SIZE			128

#if 0
static int
cast_card(unsigned *lead, unsigned long card)
{
    int status = 0;
    unsigned long call = 0, last = 0, post;
    unsigned slip;
    unsigned char *w, *y, *z;

    slip = *lead;
    y = (void *) (lead + 1);
    z = (unsigned char *) lead + slip;
    w = y;
    post = *(unsigned long *) y;
    y += sizeof(unsigned long);

    /* search for the card */
    for (;;) {
        if (post == card)
            break;
        if (post > card)
            return 2; /* not found */

        last = post;
        w = y;

        int c = *y++;
        if (c & 128) {
            call = c & 127;
            c = *y++;
            while (c & 128) {
                call = (call << 7) + (c & 127);
                c = *y++;
            }
            call = (call << 7) + c;
        } else {
            call = c;
        }
        call++;
        post += call;

        if (y >= z)
            break;
    }

    if (post != card)
        return 2; /* not found */

    if (y == z) {
        /* last element: just truncate */
        slip -= (y - w);
        *lead = slip;
        return 0;
    } else {
        /* decode next diff */
        unsigned long next_call = 0;
        unsigned char *p = y;
        int c = *p++;
        if (c & 128) {
            next_call = c & 127;
            while ((c = *p++) & 128) {
                next_call = (next_call << 7) + (c & 127);
            }
            next_call = (next_call << 7) + c;
        } else {
            next_call = c;
        }
        next_call++;

        /* merged diff */
        unsigned long merged = (post + next_call) - last - 1;

        /* compute lengths */
        unsigned old_len = p - w; /* length of [removed diff | next diff] */
        unsigned new_len = (70 - __builtin_clzll(merged | 1)) * 586 >> 12;

        /* adjust slip */
        slip += new_len;
        slip -= old_len;

        if (slip >= BLOCK_SIZE) {
            status = 1; /* overflow */
        } else {
            /* shift tail and encode merged */
            memmove(w + new_len, p, z - p);
            *lead = slip;

            /* backfill merged varint */
            unsigned long val = merged;
            unsigned char *q = w + new_len;
            do {
                *--q = val & 127;
                val >>= 7;
                if (val) *q |= 128;
            } while (val);
        }
    }

    return status;
}
#endif


static int
find_card(unsigned *lead, integral_q card)
{
    integral_q call = 0, post;
    unsigned slip;
    unsigned char *y, *z;

    slip = *lead;
    y = (void *) (lead + 1);
    z = (unsigned char *) lead + slip;
    post = *(integral_q *) y;
    y += sizeof(integral_q);
    for (; y != z;) {
	int c;

	if (post < card) {
	} else {
	    break;
	}
	c = *y++;
	if (c & 128) {
	    call = c & 127;
	    c = *y++;
	    while (c & 128) {
		call <<= 7;
		call += c & 127;
		c = *y++;
	    }
	    {
		call <<= 7;
		call += c;
	    }
	} else {
	    call = c;
	}
	call++;
	post += call;
    }

    return card == post;
}


static int
push_card(unsigned *lead, integral_q card)
{
    int status = 0;
    integral_q call = 0, last = 0, post;
    unsigned slip;
    unsigned char *w, *y, *z;

    /*
     * not shown the case -card- less than -last-.  deletions will show it.
     * test early for it.
     */

    slip = *lead;
    y = (void *) (lead + 1);
    z = (unsigned char *) lead + slip;
    w = y;
    post = *(integral_q *) y;
    y += sizeof(integral_q);
    for (; y != z;) {
	int c;

	if (post < card) {
	    last = post;
	    w = y;
	} else {
	    break;
	}
	c = *y++;
	if (c & 128) {
	    call = c & 127;
	    c = *y++;
	    while (c & 128) {
		call <<= 7;
		call += c & 127;
		c = *y++;
	    }
	    {
		call <<= 7;
		call += c;
	    }
	} else {
	    call = c;
	}
	call++;
	post += call;
    }
    if (card == post) {
    } else {
	unsigned hole;

	if (post < card) {
	    hole = (70 - __builtin_clzll(card - post - 1 | 1)) * 586 >> 12;
	    slip += hole;
	    if (slip < BLOCK_SIZE) {
		*lead = slip;
		y += hole;
		post = card - post - 1;
		*--y = post & 127;
		post >>= 7;
		while (post) {
		    *--y = post | 128;
		    post >>= 7;
		}
	    } else {
		status = 1;
	    }
	} else {
	    if (call < 129) {
		/*
		 * this is for a -call- coded on one byte.
		 */

		slip++;
		if (slip < BLOCK_SIZE) {
		    memmove(w + 2, y, z - y);
		    *lead = slip;
		    *w = card - last - 1;
		    w++;
		    *w = post - card - 1;
		} else {
		    status = 1;
		}
	    } else {
		unsigned hole;

		hole = (70 - __builtin_clzll(card - last - 1 | 1)) * 586 >> 12;
		hole +=
		    (70 - __builtin_clzll(post - card - 1 | 1)) * 586 >> 12;
		slip += hole;
		slip -= y - w;
		if (slip < BLOCK_SIZE) {
		    memmove(w + hole, y, z - y);
		    *lead = slip;
		    w += hole;
		    post = post - card - 1;
		    *--w = post & 127;
		    post >>= 7;
		    while (post) {
			*--w = post | 128;
			post >>= 7;
		    }
		    post = card - last - 1;
		    *--w = post & 127;
		    post >>= 7;
		    while (post) {
			*--w = post | 128;
			post >>= 7;
		    }
		} else {
		    status = 1;
		}
	    }
	}
    }

    return status;
}


static int
tear_node(void *bqfx, unsigned **park, integral_q card)
{
    int status;
    integral_q last;
    unsigned copy, *lead, slip;
    unsigned char *w, *y;
    void *data;

    lead = *park;
    slip = *lead;
    w = (unsigned char *) lead;
    y = (void *) (lead + 1);
    last = *(integral_q *) y;
    y += sizeof(integral_q);
    for (;;) {
	int c;
	integral_q call = 0;

	c = *y++;
	while (c & 128) {
	    call += c & 127;
	    call <<= 7;
	    c = *y++;
	}
	{
	    call += c & 127;
	    call++;
	}
	last += call;
	if (y - (unsigned char *) lead < BLOCK_SIZE / 2) {
	    w = y;
	} else {
	    copy = w - (unsigned char *) lead;

	    break;
	}
    }

    status = x1f4_post_bqfset(bqfx, &last, &data);
    if (status) {
    } else {
	integral_q *sink;

	sink = data;
	*sink++ = last;
	data = malloc(BLOCK_SIZE);
	if (data) {
	    unsigned *lane;

	    *sink = (integral_q) data;
	    lane = data;
	    *lead = copy;
	    copy = y - (unsigned char *) lead;
	    *lane = sizeof(unsigned) + sizeof(integral_q) + slip - copy;
	    w = (void *) (lane + 1);
	    *(integral_q *) w = last;
	    w += sizeof(integral_q);
	    memcpy(w, y, slip - copy);
	    if (card < last) {
		push_card(lead, card);
	    } else {
		push_card(lane, card);
	    }
	} else {
	    status = 2;
	}
    }

    return status;
}


int
libx1f4l2_find_card(void *bqfx, void *line)
{
    int delete;
    integral_q card;
    void *data;

    card = *(integral_q *) line;
#if WORDS_BIGENDIAN
#else
# if HAVE___BUILTIN_BSWAP64
    card = __builtin_bswap64(card);
# else
#  error swap them
# endif				/* HAVE___BUILTIN_BSWAP64 */
#endif				/* WORDS_BIGENDIAN */

    delete = x1f4_lxxd_bqfset(bqfx, &card, &data);
    if (delete == 0) {
    } else {
	delete = find_card((void *) *((integral_q *) data + 1), card);
    }

    return delete;
}
 

int
libx1f4l2_init_card(void **list, unsigned none, void *last)
{
    struct x1f4_bqfset_type bqfset;

    bqfset.size = sizeof(integral_q) << 1;

    bqfset.fare = libx1f4l2_dash_fare;
    bqfset.look = libx1f4l2_dash_look;
    bqfset.move = libx1f4l2_dash_move;
    bqfset.pick = libx1f4l2_dash_pick;
 
    return x1f4_init_bqfset(list, X1f4_BQFSET_SIZE_FRAME, &bqfset);
}


int
libx1f4l2_post_card(void *bqfx, void *line)
{
    int status;
    integral_q card;
    void *data;

    card = *(integral_q *) line;
#if WORDS_BIGENDIAN
#else
# if HAVE___BUILTIN_BSWAP64
    card = __builtin_bswap64(card);
# else
#  error swap them
# endif				/* HAVE___BUILTIN_BSWAP64 */
#endif				/* WORDS_BIGENDIAN */

    status = x1f4_lxxd_bqfset(bqfx, &card, &data);
    if (status == 0) {
	status = x1f4_post_bqfset(bqfx, &card, &data);
	if (status) {
	} else {
	    integral_q *post;

	    post = data;
	    *post++ = card;
	    data = malloc(BLOCK_SIZE);
	    if (data) {
		unsigned *lead;

		*post = (integral_q) data;
		lead = data;
		*lead++ = sizeof(unsigned) + sizeof(integral_q);
		post = (void *) lead;
		*post++ = card;
	    } else {
		status = 2;
	    }
	}
    } else {
	unsigned *lead;

	lead = (void *) *((integral_q *) data + 1);

	status = push_card(lead, card);
	if (status) {
	    status = tear_node(bqfx, &lead, card);
	}
    }

    return status;
}
