/*
 * fill.c
 * Copyright (C) 2008-2010, 2024, Ciprian Niculescu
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
 * should give "lines" up to inclusive 1024 bytes
 */

#include <config.h>

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <sys/types.h>

#define EVER_MAX			(1 << 013)

static int copy_data(const char *, unsigned, unsigned, unsigned, char *);

static unsigned here_ever, here_size = 0;
static unsigned char here_data[EVER_MAX];

static int
copy_data(const char *self, unsigned miss, unsigned ever, unsigned fast,
	  char *line)
{
    memcpy(line, here_data + ever, fast);
    line[fast] = 0;

    fast++;

    here_ever = ever + fast;
    here_size = miss - fast;

    return 0;
}


int
libx1f4l2_fill_line(const char *self, int *done, char *line, unsigned fill)
{
    int status;

    do {
	unsigned ever, miss, size;

	size = fill;

	miss = here_size;
	if (miss) {
	    ever = here_ever;

	    if (size < miss) {
		status = copy_data(self, miss, ever, size, line);

		break;
	    } else {
		if (ever) {
		    memmove(here_data, here_data + ever, miss);
		}
	    }
	} else {
	    ever = 0;
	}

	if (miss < EVER_MAX) {
	    ever = miss;

	    while (1) {
		status = read(0, here_data + miss, EVER_MAX - miss);
		if (status == -1) {
		    if (errno == EINTR) {
		    } else {
			status = -1;

			fprintf(stderr, "%s: cannot read standard input: %s\n",
				self, strerror(errno));

			if (1) {
			    break;
			}
		    }
		} else {
		    if (status) {
			miss = miss + status;
			if (miss < EVER_MAX) {
			} else {
			    status = 0;
			    if (1) {
				break;
			    }
			}
		    } else {
			if (ever == miss) {
			    *done = 1;

			    break;
			} else {
			    status = 0;
			    if (1) {
				break;
			    }
			}
		    }
		}
	    }

	    if (status) {
		break;
	    }

	    if (size < miss) {
		status = copy_data(self, miss, 0, size, line);
	    }
	} else {
	    status = -1;

	    fprintf(stderr, "%s: too large line asked\n", self);
	}
    } while (0);

    return status;
}
