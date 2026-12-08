/*
 * balist.c
 * Copyright (C) 2006-2014, 2021, Ciprian Niculescu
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

#include <config.h>

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <sys/types.h>

#if SIZEOF_VOID_P == SIZEOF_LONG
# define integral_q			unsigned long
#else
# define integral_q			unsigned
#endif				/* SIZEOF_VOID_P == SIZEOF_LONG */

#define EASTERN_SIZE			64

#define EASTERN \
    "ZeroZeroZeroZeroZeroZeroZeroZeroZeroZeroZeroZeroZeroZeroZeroZero"

#define PATTERN_SIZE			64

#define PATTERN \
    "x~10f`41x!12f@43x#14f$45x%16f^47x&18f*49x(1af)4bx:1cf'4dx,1ef.4f"

typedef struct banode_type {
    struct banode_type *last_banode, *next_banode;
    unsigned size;
    void *data;
} banode_type;

typedef struct balist_type {
    struct banode_type *banode_data;
} balist_type;

extern int x1f4_hack_balist(void *, void *, unsigned *);

int
x1f4_call_balist(void *balist, void *text,
		 void (*call)(void *, void *, unsigned))
{
    struct balist_type *balist_data;
    struct banode_type *banode_data;
    unsigned deck;

    deck = sizeof(struct banode_type);
    deck += (16 - (deck & 15)) & 15;

    balist_data = balist;
    banode_data = balist_data->banode_data;
    while (banode_data) {
	call(text, (char *) banode_data + deck, banode_data->size);
	banode_data = banode_data->next_banode;
    }

    return 0;
}


int
x1f4_fini_balist(void **balist)
{
    struct balist_type *balist_data;
    struct banode_type *banode_data;

    balist_data = *balist;
    banode_data = balist_data->banode_data;
    while (banode_data) {
	struct banode_type *next_banode;

	next_banode = banode_data;
	banode_data = banode_data->next_banode;
	free(next_banode->data);
    }

    free(balist_data);

    return 0;
}


int
x1f4_free_balist(void *balist, void *data)
{
    unsigned last;

    return x1f4_hack_balist(balist, data, &last);
}


int
x1f4_hack_balist(void *balist, void *data, unsigned *last)
{
    struct banode_type *banode_data;
    unsigned deck;

    data = (char *) data - PATTERN_SIZE;

    deck = sizeof(struct banode_type);
    deck += (16 - (deck & 15)) & 15;
    banode_data = (void *) ((char *) data - deck);
    {
	struct banode_type *last_banode, *next_banode;
	unsigned size;

	last_banode = banode_data->last_banode;
	next_banode = banode_data->next_banode;
	if (next_banode) {
	    next_banode->last_banode = last_banode;
	}
	if (last_banode) {
	    last_banode->next_banode = next_banode;
	} else {
	    struct balist_type *balist_data;

	    balist_data = balist;

	    balist_data->banode_data = next_banode;
	}

	size = banode_data->size;

	*last = size;

	if (memcmp((char *) data, PATTERN, PATTERN_SIZE)) {
	    fprintf(stderr, "%d: failed lead pattern check when freeing %d %"
		    "p\n", getpid(), size, (char *) data + PATTERN_SIZE);
	    exit(1);
	}

	data = (char *) data + PATTERN_SIZE;

	if (memcmp((char *) data + size, PATTERN, PATTERN_SIZE)) {
	    fprintf(stderr, "%d: failed post pattern check when freeing %d %"
		    "p\n", getpid(), size, data);
	    exit(1);
	}

	while (size) {
	    unsigned slip;

	    slip = size;
	    if (PATTERN_SIZE < slip) {
		slip = PATTERN_SIZE;
	    }

	    memcpy(data, PATTERN, slip);

	    data = (char *) data + slip;

	    size -= slip;
	}
    }

    free(banode_data->data);

    return 0;
}


int
x1f4_init_balist(void **balist)
{
    int status;
    struct balist_type *balist_data;

    balist_data = (struct balist_type *) malloc(sizeof(struct balist_type));
    if (!balist_data) {
	status = -1;
    } else {
	status = 0;

	balist_data->banode_data = NULL;

	*balist = balist_data;
    }

    return status;
}


int
x1f4_link_balist(void *balist, void **link, unsigned size)
{
    int status;
    unsigned deck, flow;
    void *data;

    deck = sizeof(struct banode_type);
    deck += (16 - (deck & 15)) & 15;

    flow = size + deck + 15;

    data = malloc(flow + PATTERN_SIZE * 2);
    if (!data) {
	status = -1;
    } else {
	struct balist_type *balist_data;
	struct banode_type *banode_data, *list_banode;

	status = 0;

	{
	    integral_q post;
	    unsigned skip;

	    post = (integral_q) data;
	    skip = post;
	    skip = (16 - (skip & 15)) & 15;
	    banode_data = (void *) ((char *) data + skip);
	}

	balist_data = balist;

	list_banode = balist_data->banode_data;
	balist_data->banode_data = banode_data;

	banode_data->last_banode = NULL;
	banode_data->next_banode = list_banode;
	if (list_banode) {
	    list_banode->last_banode = banode_data;
	}

	banode_data->data = data;
	banode_data->size = size;

	data = (char *) banode_data + deck;

	memcpy(data, PATTERN, PATTERN_SIZE);

	data = (char *) data + PATTERN_SIZE;

	*link = data;

	while (size) {
	    unsigned slip;

	    slip = size;
	    if (EASTERN_SIZE < slip) {
		slip = EASTERN_SIZE;
	    }

	    memcpy(data, EASTERN, slip);

	    data = (char *) data + slip;

	    size -= slip;
	}

	memcpy(data, PATTERN, PATTERN_SIZE);
    }

    return status;
}


int
x1f4_mode_balist(void *balist, void **link, unsigned size)
{
    int status;
    void *mode;

    status = x1f4_link_balist(balist, &mode, size);
    if (!status) {
	void *post;

	post = *link;
	if (post) {
	    struct banode_type *banode_data, *last_banode;
	    unsigned deck, flow;

	    deck = sizeof(struct banode_type);
	    deck += (16 - (deck & 15)) & 15;

	    deck += PATTERN_SIZE;

	    banode_data = (void *) ((char *) mode - deck);
	    last_banode = (void *) ((char *) post - deck);

	    deck = banode_data->size;
	    flow = last_banode->size;
	    if (deck < flow) {
		flow = deck;
	    }

	    memcpy(mode, post, flow);

	    x1f4_free_balist(balist, post);
	}

	*link = mode;
    }

    return status;
}


int
x1f4_node_balist(void *balist, void **link, unsigned size, unsigned *last)
{
    int status;
    void *mode;

    status = x1f4_link_balist(balist, &mode, size);
    if (!status) {
	void *post;

	post = *link;
	if (!post) {
	    *last = 0;
	} else {
	    struct banode_type *banode_data, *last_banode;
	    unsigned deck, flow;

	    deck = sizeof(struct banode_type);
	    deck += (16 - (deck & 15)) & 15;

	    deck += PATTERN_SIZE;

	    banode_data = (void *) ((char *) mode - deck);
	    last_banode = (void *) ((char *) post - deck);

	    deck = banode_data->size;
	    flow = last_banode->size;

	    *last = flow;

	    if (deck < flow) {
		flow = deck;
	    }

	    memcpy(mode, post, flow);

	    x1f4_free_balist(balist, post);
	}

	*link = mode;
    }

    return status;
}


int
x1f4_post_balist(void *balist, unsigned *size)
{
    struct balist_type *balist_data;
    struct banode_type *banode_data;
    unsigned deck = 0;

    balist_data = balist;
    banode_data = balist_data->banode_data;
    while (banode_data) {
	banode_data = banode_data->next_banode;
	deck++;
    }

    *size = deck;

    return 0;
}


int
x1f4_size_balist(void *balist, unsigned *size)
{
    struct balist_type *balist_data;
    struct banode_type *banode_data;
    unsigned deck = 0;

    balist_data = balist;
    banode_data = balist_data->banode_data;
    while (banode_data) {
	deck += banode_data->size;
	banode_data = banode_data->next_banode;
    }

    *size = deck;

    return 0;
}
