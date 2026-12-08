/*
 * rx38.c
 * Copyright (C) 2002-2012, 2018, 2021, 2024, 2025, Ciprian Niculescu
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

#if defined HAVE_FEATURES_H
# include <features.h>
#endif				/* HAVE_FEATURES_H */

#include <getopt.h>
#if defined HAVE_LIBLEWD
# include <lewd.h>
#endif				/* HAVE_LIBLEWD */
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#if !defined HAVE_LIBLEWD
# include <cardinal-wx.h>
#endif				/* !HAVE_LIBLEWD */
#include <count2.h>
#include <integral_q.h>
#include <inter.h>
#include <libx1f4l2.h>
#include <rixx.h>

#define __ROLL_VALIST__			0

#define __COPY_TEST__			0
#define __TEXT_TEST__			0

#if __BINARY_DECK__
#else
# undef __BINARY_FRINGE__
# define __BINARY_FRINGE__		0
#endif				/* __BINARY_DECK__ */

#define POST				((void *) (integral_q) 0x4321)

typedef struct context_type {
    char **argv;
    const char *self;
    int argc, do_profile, ignore_duplicates, regular;
#if __ROLL_VALIST__
    struct x1f4_trans_type trans;
#endif				/* __ROLL_VALIST__ */
    unsigned size;
} context_type;

typedef struct nail_type {
    struct context_type *context_data;
    void *list;
} nail_type;

static int case_away(struct context_type *);
#if __COPY_TEST__
static int copy_list(struct context_type *, void **);
#endif				/* __COPY_TEST__ */
#if __TEXT_TEST__
static int copy_node(void *, const void **, const void *);
#endif				/* __TEXT_TEST__ */
#if __ROLL_VALIST__
static int fast_away(void *);
#endif				/* __ROLL_VALIST__ */
static int fast_line(struct context_type *, void *, void *, unsigned, char *,
		     unsigned);
static int fill_list(struct context_type *, void *, void *);
static int fini_list(struct context_type *, void **);
static int fini_rate(struct context_type *, void **);
#if __TEXT_TEST__
static int free_node(void *, const void *);
#endif				/* __TEXT_TEST__ */
static int init_list(struct context_type *, void **);
static int init_rate(struct context_type *, void **);
static int land_list(struct context_type *, void *, void *);
static int nail_args(struct context_type *, void *);
static int nail_node(void *, void *);
static int over_list(struct context_type *, void *, void *);
static int read_list(struct context_type *, void *, void *);
static int seek_list(struct context_type *, void *, void *);
#if __TEXT_TEST__
static int text_list(struct context_type *, void **);
#endif				/* __TEXT_TEST__ */

static void usage(void);

static int
case_away(struct context_type *context_data)
{
    int status;
    void *list;

    status = init_list(context_data, &list);
    if (status) {
    } else {
	int excess;
	void *rate;

	status = init_rate(context_data, &rate);
	if (status) {
	} else {
	    status = land_list(context_data, list, rate);
	    if (status) {
	    } else {
#if __COPY_TEST__
		status = copy_list(context_data, &list);
		if (status) {
		} else {
#endif				/* __COPY_TEST__ */
#if __TEXT_TEST__
		    status = text_list(context_data, &list);
		    if (status) {
		    } else {
#endif				/* __TEXT_TEST__ */
			if (context_data->argc) {
			    status = nail_args(context_data, list);
			} else {
			    status = over_list(context_data, list, rate);
			}
#if __TEXT_TEST__
		    }
#endif				/* __TEXT_TEST__ */
#if __COPY_TEST__
		}
#endif				/* __COPY_TEST__ */
	    }

	    excess = fini_rate(context_data, &rate);
	    if (excess) {
		if (status) {
		} else {
		    status = excess;
		}
	    }
	}

	excess = fini_list(context_data, &list);
	if (excess) {
	    if (status) {
	    } else {
		status = excess;
	    }
	}
    }

    return status;
}


#if __COPY_TEST__
static int
copy_list(struct context_type *context_data, void **fare)
{
    int status;
    void *copy, *list;

    list = *fare;

    status = x1f4_copy_rideck(&copy, list);
    if (status) {
	fprintf(stderr, "%s: cannot copy tree\n", context_data->self);
    } else {
	*fare = copy;

	status = fini_list(context_data, &list);
    }

    return status;
}
#endif				/* __COPY_TEST__ */


#if __TEXT_TEST__
static int
copy_node(void *none, const void **link, const void *data)
{
    *link = data;

    return 0;
}
#endif				/* __TEXT_TEST__ */


#if __ROLL_VALIST__
static int
fast_away(void *context)
{
    return case_away(context);
}
#endif				/* __ROLL_VALIST__ */


static int
fast_line(struct context_type *context_data, void *list, void *rate,
	  unsigned index, char *data, unsigned size)
{
    int status;

    do {
	void *pick;

	status = x1f4_post_rideck(list, data, POST);
	if (status == X1f4_RIDECK_EVER_MATCH) {
	    if (context_data->ignore_duplicates) {
	    } else {
		fprintf(stderr, "%s: duplicate `%s' line\n",
			context_data->self, data);
		break;
	    }
	} else {
	    if (status) {
		fprintf(stderr, "%s: cannot insert item (%d)\n",
			context_data->self, status);
		break;
	    }
	}

	status = x1f4_tail_dllist(rate, &pick);
	if (status) {
	    fprintf(stderr, "%s: cannot insert item\n", context_data->self);
	} else {
	    memcpy(pick, data, size);
	}
    } while (0);

    return status;
}


static int
fill_list(struct context_type *context_data, void *list, void *rate)
{
    char *data;
    int done = 0, status;
    unsigned i = 0, size;

    size = context_data->size;

    data = malloc(size + 1);
    if (data) {
	while (1) {
	    status = libx1f4l2_fill_line
		(context_data->self, &done, data, size);
	    if (status) {
		break;
	    } else {
		if (done) {
		    break;
		} else {
		    status = fast_line
			(context_data, list, rate, i, data, size);
		    if (status) {
			break;
		    }
		}

		i++;
	    }
	}

	if (1) {
	    free(data);
	}
    } else {
	perror(context_data->self);

	status = -1;
    }

    return status;
}


static int
fini_rate(struct context_type *context_data, void **rate)
{
    int status;

    status = x1f4_fini_dllist(rate);
    if (status) {
	fprintf(stderr, "%s: cannot destroy list\n", context_data->self);
    }

    return status;
}


static int
fini_list(struct context_type *context_data, void **list)
{
    int status;

    status = x1f4_fini_rideck(list);
    if (status) {
	fprintf(stderr, "%s: cannot destroy tree\n", context_data->self);
    }

    return status;
}


#if __TEXT_TEST__
static int
free_node(void *none, const void *data)
{
    return 0;
}
#endif				/* __TEXT_TEST__ */


static int
init_list(struct context_type *context_data, void **list)
{
    int status;
    struct x1f4_rideck_type rideck;
    unsigned bits = 0;

#if __ROLL_VALIST__
    bits |= X1f4_RIDECK_TRANS_MASK;
#endif				/* __ROLL_VALIST__ */

    rideck.size = context_data->size;

#if __ROLL_VALIST__
    rideck.trans = &context_data->trans;
#endif				/* __ROLL_VALIST__ */

    status = x1f4_init_rideck(list, bits, &rideck);
    if (status) {
	fprintf(stderr, "%s: cannot create tree\n", context_data->self);
    } else {
    }

    return status;
}


static int
init_rate(struct context_type *context_data, void **rate)
{
    int status;
    struct x1f4_dllist_type dllist;

    dllist.item = context_data->size;
    dllist.node = dllist.item < 4000 ? 4096 : dllist.item + sizeof(void *) * 4;

    status = x1f4_init_dllist(rate, 0, &dllist);
    if (status) {
	fprintf(stderr, "%s: cannot create list\n", context_data->self);
    } else {
    }

    return status;
}


static int
land_list(struct context_type *context_data, void *list, void *rate)
{
    count2_decls;
    int status;

    if (context_data->do_profile) {
	start_count2();
    }

    if (context_data->regular) {
	status = fill_list(context_data, list, rate);
    } else {
	status = read_list(context_data, list, rate);
    }

    if (status) {
    } else {
	if (context_data->do_profile) {
	    finish_count2_l("read and organize data", 55);
	}
	if (1) {
	    status = x1f4_flow_rideck(list);
	    if (status) {
		fprintf(stderr, "%s: list not viable after build (%d)\n",
			context_data->self, status);
	    }
	}
    }

    return status;
}


static int
nail_args(struct context_type *context_data, void *list)
{
    char **args;
    int status;
    unsigned fine, i;

    args = context_data->argv;
    i = context_data->argc;

    fine = context_data->size;

    for (; i; i--) {
	char *this;
	unsigned size;
	__find_decls__

	this = *args;

	size = strlen(this);
	if (size ^ fine) {
	    status = -1;
	    fprintf(stderr, "%s: cannot search for strings of irregular size"
		    " such as `%s'\n", context_data->self, this);
	    break;
	}

	status = x1f4_find_rideck(list, this, __find_args__);
	if (status) {
	    status = 0;
	} else {
	    status = -1;
	    fprintf(stderr, "%s: cannot find `%s'\n", context_data->self,
		    *args);
	    break;
	}

	args++;
    }

    return status;
}


static int
nail_node(void *miss, void *node)
{
    int status;
    __find_decls__

    status = x1f4_find_rideck
	(((struct nail_type *) miss)->list, node, __find_args__);
    if (status) {
#if __find_none__
	status = 0;
#else
	if (data != POST) {
	    struct context_type *context_data;

	    status = -1;
	    context_data = ((struct nail_type *) miss)->context_data;
	    fprintf(stderr, "%s: can't find inserted data `%.*s'\n",
		    context_data->self, context_data->size, (char *) node);
	} else {
	    status = 0;
	}
#endif				/* __find_none__ */
    } else {
	struct context_type *context_data;

	status = -1;
	context_data = ((struct nail_type *) miss)->context_data;
	fprintf(stderr, "%s: cannot find `%.*s'\n", context_data->self,
		context_data->size, (char *) node);
    }

    return status;
}


static int
over_list(struct context_type *context_data, void *list, void *rate)
{
    count2_decls;
    int status;

    if (context_data->do_profile) {
	start_count2();
    }

    status = seek_list(context_data, list, rate);

    if (status) {
    } else {
	if (context_data->do_profile) {
	    finish_count2_l("searching data", 55);
	}
    }

    return status;
}


static int
read_list(struct context_type *context_data, void *list, void *rate)
{
    char *data, *line;
    int done = 0, status;
    unsigned fine, i = 0, size = 0;

    fine = context_data->size;

    line = malloc(fine + 1);
    if (line) {
	memset(line, 0, fine);

	while (1) {
	    status = libx1f4l2_read_line
		(context_data->self, &done, &data, &size);
	    if (status) {
		break;
	    } else {
		if (done) {
		} else {
#if __MISS_VOID_LINES__
		    if (size) {
#endif				/* __MISS_VOID_LINES__ */
			char *this;

			if (size < fine) {
			    this = line;
			    memcpy(line, data, size);
			} else {
			    this = data;
			}
			status = fast_line
			    (context_data, list, rate, i, this, fine);
#if __MISS_VOID_LINES__
		    }
#endif				/* __MISS_VOID_LINES__ */
		}

		if (1) {
		    free(data);
		}

		if (status) {
		    break;
		} else {
		    i++;
		}

		if (done) {
		    break;
		}
	    }
	}

	free(line);
    } else {
	perror(context_data->self);

	status = -1;
    }

    return status;
}


static int
seek_list(struct context_type *context_data, void *list, void *rate)
{
    struct nail_type nail;

    nail.context_data = context_data;
    nail.list = list;

    return x1f4_lime_dllist(rate, &nail, nail_node);
}


#if __TEXT_TEST__
static int
text_list(struct context_type *context_data, void **fare)
{
    int status;
    void *copy, *list;

    list = *fare;

    status = x1f4_text_rideck(&copy, list, copy_node, free_node, NULL);
    if (status) {
	fprintf(stderr, "%s: cannot copy tree\n", context_data->self);
    } else {
	*fare = copy;

	status = fini_list(context_data, &list);
    }

    return status;
}
#endif				/* __TEXT_TEST__ */


static void
usage(void)
{
    puts("Usage: rx38 [OPTIONS]\n\
Test " rxname "_find(), look in input for STRINGs or input if none.\n\
\n\
Options:\n\
  -d, --ignore-duplicates	ignore duplicate input lines\n\
  -l, --length L		set line length\n\
  -p, --profile			time operations, suppress output\n\
  -r, --regular			assume fixed size input lines, do not check\n\
      --help			display this help and exit\n\
      --version			output version information and exit");
}


int
main(int argc, char **argv)
{
    int status = 0;
    struct context_type context;

    unsetenv("POSIXLY_CORRECT");

    context.size = 8;

    context.regular = 0;

    context.do_profile = 0;

    context.ignore_duplicates = 0;

    {
	const char *length_specs = NULL;
	int fast = ~0;

	while (1) {
	    char c;
	    static struct option long_options[] = {
/* *INDENT-OFF* */
		{   "ignore-duplicates",
				    0x00,   NULL,   0x64    },
		{   "length",	    0x01,   NULL,   0x6c    },
		{   "profile",	    0x00,   NULL,   0x70    },
		{   "regular",	    0x00,   NULL,   0x71    },
		{   "version",	    0x00,   NULL,   0x76    },
		{   "help",	    0x00,   NULL,   0x68    },
		{   NULL,	    0x00,   NULL,   0x00    }
/* *INDENT-ON* */
	    };

	    c = getopt_long(argc, argv, "dl:pr", long_options, NULL);

	    if (!~c) {
		break;
	    }

	    switch (c) {
	    case 'd':
		context.ignore_duplicates = 1;
		break;
	    case 'l':
		length_specs = optarg;
		break;
	    case 'h':
	    case 'v':
		if (!~fast) {
		    fast = c;
		}
		break;
	    case 'p':
		context.do_profile = 1;
		break;
	    case 'r':
		context.regular = 1;
		break;
	    case '?':
		return 1;
	    }
	}

	if (~fast) {
	    switch (fast) {
	    case 'h':
		usage();
		break;
	    case 'v':
		printf("%s (%s) %s\n", argv[0], PACKAGE, VERSION);
	    }

	    return 0;
	}

	if (length_specs) {
	    if (x1f4_parse_wxcardinal(&context.size, length_specs, NULL, 0)) {
		fprintf(stderr, "%s: cannot parse line length specification:"
			" `%s'\n", argv[0], length_specs);

		return 1;
	    }
	}
    }

#if __POINTER_DECK__
    fprintf(stderr, "%s: cannot work for data structures not storing the"
	    " string keys such as " sxname "\n", argv[0]);

    status = 1;
#else
    context.self = argv[0];

    context.argc = argc - optind;
    context.argv = argv + optind;

    if (1024 < context.size) {
	context.regular = 0;
    }

# if __ROLL_VALIST__
    status = libx1f4l2_fast_away(argv[0], &context.trans, &context, fast_away);
# else
    status = case_away(&context);
# endif				/* __ROLL_VALIST__ */
#endif				/* __POINTER_DECK__ */

    return status;
}
