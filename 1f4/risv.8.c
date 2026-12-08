//hmm.  J_EVER not used at all?  disable!
// J_MIND J_SLIP subcounts not chcked.
/*
 * risv.8.c
 * Copyright (C) 2009-2011, 2018-2022, 2024, 2025, Ciprian Niculescu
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

#include <riss-config.h>

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include <bcount.h>
#include <kfs.h>
#include <riss-cards.h>
#include <riss-defs.h>
#include <riss-inter.h>
#include <riss-names.h>
#include <riss-patch.h>
#include <riss-types.h>
#include <xfs.h>

#define G_LINE				128

#define __SPELL_CHECK__			0

#define risset(risset)			((struct risset_type *) (risset))

#if __SPELL_CHECK__
# define MISS_TYPE			__LINE__
#endif				/* __SPELL_CHECK__ */

#if __K_ON__
static int back_dash(byte *, unsigned, unsigned);
#endif				/* __K_ON__ */
#if __C_ON__
static int back_kind(struct fpnode_type *, byte *, unsigned);
#endif				/* __C_ON__ */
#if __G_ON__
static int back_line(byte *, unsigned, unsigned);
#endif				/* __G_ON__ */
#if __K_ON__
static int back_link(struct fpnode_type *, byte *, unsigned, unsigned);
#endif				/* __K_ON__ */
#if __J_ON__
static int back_look(struct fpnode_type *, integral_q *, struct fpnode_type *,
		     unsigned);
#endif				/* __J_ON__ */
static int back_node(struct fpnode_type *, unsigned);
static int back_port(struct fpnode_type *, struct fpnode_type *, unsigned);
static int back_seek(struct fpnode_type *, unsigned);
#if __X_ON__
static int back_spin(struct fpnode_type *, unsigned *, struct fpnode_type *,
		     unsigned);
#endif				/* __X_ON__ */

#if __SPELL_CHECK__
static void type_miss(int, const char *, ...);
#endif				/* __SPELL_CHECK__ */

#if __K_ON__
static int
back_dash(byte *base, unsigned copy, unsigned norm)
{
    int status = 0;

    do {
	byte *slip;
	int c, e = -1;
	unsigned k, r, skip;

	slip = base;

	r = *slip++;
	if (r & 1) {
	    skip = *slip++;
	    norm -= skip;
	    slip += skip;
	    if ((int) norm < 1) {
# if __SPELL_CHECK__
		type_miss(MISS_TYPE, "bad norm: %d (after %d)", norm, skip);
# endif				/* __SPELL_CHECK__ */
		status = 322;
		break;
	    }
	}

	norm--;
	if ((int) norm < 0) {
	    status = 323;
	    break;
	}

	k = r & 2;

	if (k) {
	} else {
	    if (norm) {
	    } else {
# if __SPELL_CHECK__
		type_miss(MISS_TYPE, "bad K type (%d)", r >> LEFT);
# endif				/* __SPELL_CHECK__ */
		status = 332;
		break;
	    }
	}

	r >>= LEFT;
	for (; r; r--) {
	    c = *slip++;
	    if (e < c) {
	    } else {
# if __SPELL_CHECK__
		type_miss
		    (MISS_TYPE, "bad K sort (%d): %02x %02x", r, e, c);
# endif				/* __SPELL_CHECK__ */
		status = 321;
		break;
	    }

	    e = c;

	    if (k) {
		slip += norm;
	    } else {
		skip = *slip++;

		if (skip != norm) {
		    status = back_dash(slip, skip, norm);
		    if (status) {
			break;
		    }
		}

		slip += skip;
	    }
	}
	if (status) {
	    break;
	}

	if (slip - base != copy) {
# if __SPELL_CHECK__
	    type_miss(MISS_TYPE, "bad tune: %d %d", slip - base, copy);
# endif				/* __SPELL_CHECK__ */
	    status = 320;
	}
    } while (0);

    return status;
}
#endif				/* __K_ON__ */


#if __C_ON__
static int
back_kind(struct fpnode_type *fpnode_data, byte *base, unsigned plan)
{
    byte *u, *v;
    int d, dice = -1, hold = 0, spin = 0, status = 0;
    unsigned foil;
# if __C_MAP__
    unsigned make = GAUGE;
# endif				/* __C_MAP__ */
    unsigned roll;
# if __C_MAP__
    unsigned long cmap;
# endif				/* __C_MAP__ */

    foil = *(unsigned *) base;

    __definite_roll(roll);

    v = base + GAUGE;

    u = base + roll;

    do {
	if ((foil >> 16 & 16383) < u - base + DRAFT) {
# if __SPELL_CHECK__
	    type_miss
		(MISS_TYPE, "unmatching C sizes: %d %d", foil >> 16 & 16383,
		 u - base - GAUGE + DRAFT);
# endif				/* __SPELL_CHECK__ */
	    status = 449;
	    break;
	}

# if __C_MAP__
	cmap = (integral_q) fpnode_data->e.base;
	if (cmap & ~0ul << 32) {
	    if ((cmap >> 32 & 255) < (cmap >> 48 & 255)
		| (cmap >> 16 & 255) < (cmap >> 32 & 255)) {
# if __SPELL_CHECK__
		type_miss
		    (MISS_TYPE, "unordered C map: %02x %02x %02x",
		     cmap >> 48 & 255, cmap >> 32 & 255, cmap >> 16 & 255);
# endif				/* __SPELL_CHECK__ */
		status = 450;
		break;
	    }

	    if (cmap >> 56) {
	    } else {
# if __SPELL_CHECK__
		type_miss(MISS_TYPE, "zero C map first entry");
# endif				/* __SPELL_CHECK__ */
		status = 465;
		break;
	    }

	    cmap &= ~0ul << 16;
	} else {
	    cmap = 0; 
	}
# endif				/* __C_MAP__ */
    } while (0);
    if (status) {
	goto done;
    }

    for (; v != u;) {
# if __C_MAP__
	byte *g;
# endif				/* __C_MAP__ */
	int trap;
	unsigned fuse;

	if (u < v + 3) {
	    status = 452;
	    break;
	}

# if __C_MAP__
	g = v;
# endif				/* __C_MAP__ */

	trap = d = *v++;

	fuse = *v;
	if ((fuse & 143) == 143) {
	    int mind = 1;

	    switch (fuse /* & 239 */) {
	    case 143:
		spin++;
		v += 2;

		break;

	    case 175:
		if (*(v + 1) < *(v + 2)) {
		    spin++;
		    v += 3;
		} else {
# if __SPELL_CHECK__
		    type_miss
			(MISS_TYPE, "bad C 1:2 sort: %02x %02x", *(v + 1),
			 *(v + 2));
# endif				/* __SPELL_CHECK__ */
		    status = 459;
		}

		break;

	    case 207:
		if (*(v + 2) < d) {
		    spin += 2;
		    trap = v[2];
		    v += 4;
		} else {
# if __SPELL_CHECK__
		    type_miss
			(MISS_TYPE, "bad C 2:2 sort: %02x %02x", *(v + 1), d);
# endif				/* __SPELL_CHECK__ */
		    status = 460;
		}

		break;

	    case 239:
		mind = 0;
		spin++;
		v += 33;

		break;

	    default:
# if __SPELL_CHECK__
		type_miss(MISS_TYPE, "bad block marker: %d", fuse);
# endif				/* __SPELL_CHECK__ */
		status = 463;
	    }
	    if (status) {
		break;
	    }

	    if (u < v) {
# if __SPELL_CHECK__
		type_miss(MISS_TYPE, "too large flat (type %d) block",
			  fuse & 239);
# endif				/* __SPELL_CHECK__ */
		status = 458;
		break;
	    }

	    if (hold & mind) {
# if __SPELL_CHECK__
		type_miss(MISS_TYPE, "successive strays");
# endif				/* __SPELL_CHECK__ */
		status = 457;
		break;
	    }

	    hold = mind;
	} else {
	    byte *y;
	    int last, read, this;
	    unsigned fail, hail, over, rail, trip;
	    unsigned long rout;

	    last = this = d << 8 | *(v + 1);

	    v += 2;

	    rout = *(unsigned long *) v;

	    over = fuse >> 4 | ((unsigned) rout & 1) << 4;
	    over += 2;

	    /* over 33 is not something.  or is it? */

	    l2_2_bitcount(hail, rout & ~1);
	    if (hail < over) {
# if __SPELL_CHECK__
		type_miss(MISS_TYPE, "too small bit count: %d %d", hail, over);
# endif				/* __SPELL_CHECK__ */
		status = 454;
		break;
	    }

	    hail = over;
	    l2_2_jfs(trip, rout | 1, hail);

	    rail = fuse & 15;

	    y = v;

	    v += 7 + 1 + trip + rail * over >> 3;

	    if (u < v) {
# if __SPELL_CHECK__
		type_miss(MISS_TYPE, "too large block (size %d, by %d bytes)",
			  v - y + 3, v - u);
# endif				/* __SPELL_CHECK__ */
		status = 453;
		break;
	    }

	    spin++;

	    rout >>= 1;
	    rout &= (1ul << trip) - 1;

	    fail = (1 << rail) - 1;

	    trip += 9;
	    y--;

	    for (; rout; rout >>= 1) {
		if (rout & 1) {
		    read = *(unsigned *) (y + (trip >> 3)) >> (trip & 7);
		    read = this - (read & fail);
		    trip += rail;
		    if ((last ^ read) & ~255) {
			spin++;
		    }
		    if (read < last) {
			last = read;
		    } else {
# if __SPELL_CHECK__
			type_miss
			    (MISS_TYPE, "bad C sort: %04x %04x (%d)", last,
			     read, trip - 9 - rail);
# endif				/* __SPELL_CHECK__ */
			status = 455;
			if (1) {
			    break;
			}
		    }
		} else {
		    this -= 1 << rail;
		}
	    }
	    if (status) {
		goto done;
	    }

	    hold = 0;

	    trap = last >> 8;
	}

# if __C_MAP__
	if (cmap) {
	    int clad;

	    clad = cmap >> 48 & 255;
	    if (clad == trap || dice < clad && clad < trap) {
		make += cmap >> 56;
		if (make != g - base) {
#  if __SPELL_CHECK__
		    type_miss(MISS_TYPE, "bad C %02x map offset: %d %d, %016"
			      "lx", clad, make, g - base,
			      (integral_q) fpnode_data->e.base);
#  endif			/* __SPELL_CHECK__ */
		    status = 461;
		    break;
		}

		/*
		 * arrays can be first-in-span...
		 */
		if ((fuse & 143) == 143) {
		    if (fuse != 239) {
# if __SPELL_CHECK__
			type_miss(MISS_TYPE, "bad type for first-in-span blo"
				  "ck: %d (%2x)", fuse, trap);
# endif				/* __SPELL_CHECK__ */
			status = 464;
			break;
		    }
		}

		cmap <<= 16;
		while (cmap && !(cmap >> 56)) {
		    cmap <<= 16;
		}
	    }
	}
# endif				/* __C_MAP__ */

	if (dice < trap) {
	    dice = d;
	} else {
# if __SPELL_CHECK__
	    type_miss(MISS_TYPE, "bad C block sort: %02x %02x", dice, trap);
# endif				/* __SPELL_CHECK__ */
	    status = 456;
	    if (1) {
		break;
	    }
	}
    }
    if (status) {
	goto done;
    }

    do {
#if 0
	if (spin != (foil >> 8 & 255) + 1 || spin < 2) {
# if __SPELL_CHECK__
	    type_miss
		(MISS_TYPE, "bad unique (C): %d %d", spin,
		 (foil >> 8 & 255) + 1);
# endif				/* __SPELL_CHECK__ */
	    status = 451;
	}
#endif

# if __C_MAP__
	if (cmap) {
#  if __SPELL_CHECK__
	    type_miss(MISS_TYPE, "unmatched C map entry: %2x",
		      (int) (cmap >> 48) & 255);
#  endif			/* __SPELL_CHECK__ */
	    status = 462;
	    break;
	}
# endif				/* __C_MAP__ */
    } while (0);

done:
    return status;
}
#endif				/* __C_ON__ */


#if __G_ON__
static int
back_line(byte *base, unsigned plan, unsigned norm)
{
    byte line[128], *slip;
    int status = 0;
    unsigned copy;

    slip = base;

    copy = norm;

    memcpy(line, base, norm < G_LINE ? norm : G_LINE);

    slip += copy;

# if 1
    /*
     * got Gs.  no test at this time.
     */
    if (norm == 1) {
	/*
	 * allowable, but undesirable
	 */
	status = 193;
    }
# endif

    while (1) {
	if (*slip) {
	    unsigned size;

	    Hold_note(size, slip);

	    if (norm - size < G_LINE) {
		int c, d;

		c = line[norm - size];
		d = *slip;
		if (c < d) {
		} else {
# if __SPELL_CHECK__
		    type_miss(MISS_TYPE, "bad line: %d (%c) %d (%c), norm %d"
			      ", size %d", c, c, d, d, norm, size);
			      
# endif				/* __SPELL_CHECK__ */
		    status = 194;
		}
	    }

	    memcpy(line + norm - size, slip,
		   norm < G_LINE ? size : G_LINE + size - norm);

	    slip += size;
	} else {
	    break;
	}
    }

    if (status) {
    } else {
	copy = (plan & SCOPE_MASK) >> SCOPE_SIGN;
	if (slip - base + 1 != copy) {
# if __SPELL_CHECK__
	    type_miss(MISS_TYPE, "bad tune: %d %d", slip - base, copy);
# endif				/* __SPELL_CHECK__ */
	    status = 192;
	}
    }

    return status;
}
#endif				/* __G_ON__ */


#if __K_ON__
static int
back_link(struct fpnode_type *fpnode_data, byte *base, unsigned plan,
	  unsigned norm)
{
    int status;

    do {
	unsigned copy, fold;
# if __K_MAP__
	unsigned kmap;
# endif				/* __K_MAP__ */

# if __F_ON__
	if (norm < 2) {
#  if __SPELL_CHECK__
	    type_miss(MISS_TYPE, "bad K norm: %d", norm);
#  endif			/* __SPELL_CHECK__ */
	    status = 324;
	    break;
	}
# endif				/* __F_ON__ */
# if __U_ON__ && 0
	if (norm < 3 && !(*base & 1)) {
#  if __SPELL_CHECK__
	    type_miss(MISS_TYPE, "bad K norm: %d", norm);
#  endif			/* __SPELL_CHECK__ */
	    status = 325;
	    break;
	}
# endif				/* __U_ON__ */

	if (norm == 1) {
# if __SPELL_CHECK__
	    type_miss(MISS_TYPE, "terminal K node");
# endif				/* __SPELL_CHECK__ */
	}

	copy = (plan & SCOPE_MASK) >> SCOPE_SIGN;
	status = back_dash(base, copy, norm);
	if (status) {
	    break;
	}

	fold = (plan & PHASE_MASK) >> PHASE_SIGN;
	if (fold < copy) {
# if __SPELL_CHECK__
	    type_miss(MISS_TYPE, "bad fold: %d %d", fold, copy);
# endif				/* __SPELL_CHECK__ */
	    status = 330;
	    break;
	}

# if __K_MAP__
	kmap = fpxmap(fpnode_data);
	if (kmap) {
	    byte *slip;
	    int c;

	    slip = base;

	    copy = *slip++;
	    if (copy & 1) {
#  if __SPELL_CHECK__
		type_miss(MISS_TYPE, "unexpected K map");
#  endif			/* __SPELL_CHECK__ */
		status = 326;
		break;
	    }

	    if ((kmap >> 8 ^ copy) & 2) {
#  if __SPELL_CHECK__
		type_miss(MISS_TYPE, "bad K map selector: %d %d",
			  kmap >> 8 & 2, copy & 2);
#  endif			/* __SPELL_CHECK__ */
		status = 331;
		break;
	    }

	    c = kmap & 255;
	    copy >>= LEFT;
	    if (kmap & 2 << 8) {
		for (; copy; copy--, slip += norm) {
		    if (*slip == c) {
			break;
		    }
		}
	    } else {
		for (; copy; copy--) {
		    if (*slip == c) {
			break;
		    } else {
			slip++;
			slip += 1 + *slip;
		    }
		}
	    }
	    if (copy) {
	    } else {
#  if __SPELL_CHECK__
		type_miss(MISS_TYPE, "broken K map");
#  endif			/* __SPELL_CHECK__ */
		status = 327;
		break;
	    }

	    if ((kmap >> 8 + LEFT & 255 >> LEFT) != copy) {
#  if __SPELL_CHECK__
		type_miss(MISS_TYPE, "bad K map count: %d %d",
			  kmap >> 8 + LEFT & 255 >> LEFT, copy);
#  endif			/* __SPELL_CHECK__ */
		status = 328;
		break;
	    }

	    if (kmap >> 16 != slip - base) {
#  if __SPELL_CHECK__
		type_miss(MISS_TYPE, "bad K map offset: %d %d", kmap >> 16,
			  slip - base);
#  endif			/* __SPELL_CHECK__ */
		status = 329;
		break;
	    }
	} else {
	    if (*base & 1) {
	    } else {
# if __SPELL_CHECK__
		type_miss(MISS_TYPE, "missing K map");
# endif				/* __SPELL_CHECK__ */
	    }
	}
# endif				/* __K_MAP__ */
    } while (0);

    return status;
}
#endif				/* __K_ON__ */


#if __J_ON__
static int
back_look(struct fpnode_type *fpnode_data, integral_q *view,
	  struct fpnode_type *fpnode_slip, unsigned norm)
{
    int status;

    do {
	unsigned copy, debt, i, plan, rise, size;

	plan = fpplan(fpnode_data);

	size = Effect(plan);

	if (norm) {
	} else {
# if __SPELL_CHECK__
	    type_miss(MISS_TYPE, "terminal J node");
# endif				/* __SPELL_CHECK__ */
	}

	fpnode_slip += 3;

	rise = size & 3;
	if (rise) {
	    byte *line;

	    line = (void *) view;

	    fpnode_slip -= rise;

	    i = rise;
	    for (; i; i--) {
		int c;

		c = *--line;
		if (I_TYPE_X(view, c)) {
		    status = 225;
		    break;
		}
	    }
	    if (i) {
		break;
	    }
	}

	size++;

	copy = rise;
	i = 256 / (SIZEOF_VOID_P << 3);
	for (; i; i--) {
	    l2_q_bitcount(debt, *view++);
	    copy += debt;
	}

	if (copy != size) {
# if __SPELL_CHECK__
	    type_miss(MISS_TYPE, "bad J size: %d %d", copy, size);
# endif				/* __SPELL_CHECK__ */
	    status = 224;
	    break;
	}

	for (; size; size--) {
	    status = back_node(fpnode_slip, norm);
	    if (status) {
		break;
	    }

	    fpnode_slip++;
	}
    } while (0);

    return status;
}
#endif				/* __J_ON__ */


static int
back_node(struct fpnode_type *fpnode_data, unsigned norm)
{
    byte *base;
    int status;
    unsigned copy, plan;

    plan = fpplan(fpnode_data);
    if (plan & 2) {
	unsigned rise, size;
	struct fpnode_type *fpnode_slip;

	base = fpnode_data->f.node;

	if (plan & 1) {
	} else {
	    hold_note(copy, base);
	    base += *base;
	    base += copy;
	    norm -= copy;
	}

	switch (plan & NODE_MASK) {
	case A_NODE:
	case A_ZERO:
	    size = Effect(plan);

	    fpnode_slip = (void *)
		((char *) base + ((size + 1 + INTEGRAL_Q_M) & ~INTEGRAL_Q_M));

	    rise = (4 - size - 1) & 3;

	    base += rise;
	    fpnode_slip += rise;

	    if (0) {
	    } else {
		if (size) {
		} else {
		    status = 160;
		    if (1) {
			break;
		    }
		}
	    }

	    norm--;

	    if (norm) {
	    } else {
#if __SPELL_CHECK__
		type_miss(MISS_TYPE, "terminal A node");
#endif				/* __SPELL_CHECK__ */
	    }

	    if (3 < size) {
		int c;
		unsigned p;

		rise = size & 3;

		p = size - rise;
		base += rise;
		c = *base++;
		for (; p; p--) {
		    if (c < *base) {
			c = *base++;
		    } else {
# if __SPELL_CHECK__
			type_miss
			    (MISS_TYPE, "bad A sort (%d): %02x %02x",
			     size - rise - p, c, *base);
# endif				/* __SPELL_CHECK__ */
			status = 164;
			if (1) {
			    break;
			}
		    }
		}
		if (p) {
		    break;
		}
	    }

	    while (1) {
		status = back_node(fpnode_slip, norm);
		if (status) {
		    break;
		} else {
		    if (size) {
			size--;
			fpnode_slip++;
		    } else {
			break;
		    }
		}
	    }

	    break;

#if __C_ON__
	case C_ZERO:
	    if (norm ^ 2) {
# if __SPELL_CHECK__
		type_miss(MISS_TYPE, "high C node (%d)", norm);
# endif				/* __SPELL_CHECK__ */
		status = 448;
		if (1) {
		    break;
		}
	    }

	    status = back_kind(fpnode_data, base, plan);

	    break;
#endif				/* __C_ON__ */

#if __F_ON__
	case F_NODE:
	case F_ZERO:
	    if (norm ^ 1) {
# if __SPELL_CHECK__
		type_miss(MISS_TYPE, "high F node (%d)", norm);
# endif				/* __SPELL_CHECK__ */
		status = 168;
		if (1) {
		    break;
		}
	    }

	    size = 0;
	    for (rise = 0; rise < 8; rise++) {
		unsigned debt;

		l2_1_bitcount(debt, ((unsigned *) base)[rise]);
		size += debt;
	    }
//also ask that size > 1!
	    if ((plan >> SIZE_SIGN & 255) + 1 != size) {
# if __SPELL_CHECK__
		type_miss(MISS_TYPE, "bad F count: %d %d",
			  (plan >> SIZE_SIGN & 255) + 1, size);
# endif				/* __SPELL_CHECK__ */
		status = 165;
	    } else {
		status = 0;
	    }

	    break;
#endif				/* __F_ON__ */

#if __G_ON__
	case G_NODE:
	    status = back_line(base, plan, norm);

	    break;
#endif				/* __G_ON__ */

#if __J_ON__
	case J_NODE:
	case J_ZERO:
	    size = Effect(plan);

	    base += J_LEAD;

	    fpnode_slip = (void *) (base + 32);

	    if (0) {
	    } else {
		if (size) {
		} else {
		    status = 161;
		    if (1) {
			break;
		    }
		}
	    }

	    status =
		back_look(fpnode_data, (void *) base, fpnode_slip, norm - 1);

	    break;
#endif				/* __J_ON__ */

#if __K_ON__
	case K_NODE:
	    status = back_link(fpnode_data, base, plan, norm);

	    break;
#endif				/* __K_ON__ */

	case L_NODE:
	case L_ZERO:
	    size = Effect(plan);

	    fpnode_slip = (void *) base; 

	    if (0) {
	    } else {
//can size be just this?  non-zero?  not asking for anything more?
		if (size) {
		} else {
		    status = 162;
		    if (status) {
			break;
		    }
		}
	    }

	    status = back_port(fpnode_data, fpnode_slip, norm - 1);

	    break;

#if __R_ON__
	case R_NODE:
	case R_ZERO:
	    size = Effect(plan);

	    fpnode_slip = (void *)
		((char *) base + ((size + 1 + INTEGRAL_Q_M) & ~INTEGRAL_Q_M));

	    if (0) {
	    } else {
		if (size) {
		} else {
		    status = 170;
		    if (1) {
			break;
		    }
		}
	    }

	    if (1 < norm) {
	    } else {
# if __SPELL_CHECK__
		type_miss(MISS_TYPE, "terminal R node");
# endif				/* __SPELL_CHECK__ */
		status = 171;
		if (1) {
		    break;
		}
	    }

	    copy = size;

	    while (1) {
		int c, fork;

		c = *base;
		fork = base[1 & ~(copy - 1 >> 12)] - c == (c + 1 >> 8 ^ 1);
		if (fork) {
		} else {
		    unsigned mode;

		    mode = fpplan(fpnode_slip);
		    mode &= NODE_MASK;
		    if ((mode & 2) << (mode >> TYPE_BITS & 31) & SUB_ZERO) {
			fork = 1;
		    } else {
			if (copy == size && *base) {

			    /*
			     * 0 needed to skip a test for K/U nodes.
			     */
# if __SPELL_CHECK__
			    type_miss(MISS_TYPE, "late first subrange (%d)",
				      *base);
# endif				/* __SPELL_CHECK__ */
			    status = 172;
			    if (1) {
				break;
			    }
			}
		    }
		}

		status = back_node(fpnode_slip, norm - (fork ? 1 : 0));
		if (status) {
		    break;
		} else {
		    if (copy) {
			copy--;
			base++;
			fpnode_slip++;
		    } else {
			break;
		    }
		}
	    }

	    break;
#endif				/* __R_ON__ */

#if __S_ON__
	case S_NODE:
	    if (norm ^ 1) {
# if __SPELL_CHECK__
		type_miss(MISS_TYPE, "high S node (%d)", norm);
# endif				/* __SPELL_CHECK__ */
		status = 167;
		if (1) {
		    break;
		}
	    }

	    size = Effect(plan);
	    if (MISSED_LINE < size) {
		status = 166;
	    } else {
		if (size) {
		    /*
		     * check bytes are ordered...
		     */
		}

		status = 0;
	    }

	    break;
#endif				/* __S_ON__ */

#if __U_ON__
	case U_ZERO:
	    if (norm ^ 2) {
# if __SPELL_CHECK__
		type_miss(MISS_TYPE, "high U node (%d)", norm);
# endif				/* __SPELL_CHECK__ */
		status = 355;
		if (1) {
		    break;
		}
	    }

	    size = Effect(plan);

	    if (size + 1 << 1 < PACKED_HATCH_P1) {
# if __SPELL_CHECK__
		type_miss(MISS_TYPE, "bad U size: %d", size + 1);
# endif				/* __SPELL_CHECK__ */
		status = 352;
		if (1) {
		    break;
		}
	    } else {
		unsigned i, spin = 1, v, y;
		unsigned short *u;

		status = 0;

		u = (void *) base;

		rise = (4 - size - 1) & 3;

		u += rise;

		rise = size & 3;
		if (rise) {
		    unsigned short *line;

		    line = u + rise;
		    if (*line < line[-1]) {
			_libx1f4l2_yard_risset((void *) u, size);
# if __U_MAP__
			if (NARROW_LAR < (size & ~3)) {
			    Absolute_node(fpnode_data, size & ~3,
					  line + 1 + (size & ~3));
			} else {
			    xmapfp(fpnode_data, 0);
			}
# endif				/* __U_MAP__ */
		    }
		}

		v = *u;
		i = size;
		for (; i; i--) {
		    u++;
		    y = *u;
		    if ((v ^ y) & ~255) {
			spin++;
		    }
		    if (v < y) {
			v = y;
		    } else {
# if __SPELL_CHECK__
			type_miss
			    (MISS_TYPE, "bad U sort (%d): %04x %04x", size - i,
			     v, y);
# endif				/* __SPELL_CHECK__ */
			status = 353;
			if (1) {
			    break;
			}
		    }
		}
		if (status) {
		    break;
		}

		if (spin != Clique(plan) + 1 || spin < 2) {
# if __SPELL_CHECK__
		    type_miss(MISS_TYPE, "bad unique (U): %d %d", spin,
			      Clique(plan) + 1);
# endif				/* __SPELL_CHECK__ */
		    status = 354;
		    break;
		}
	    }

	    break;
#endif				/* __U_ON__ */

#if __X_ON__
	case X_NODE:
	case X_ZERO:
	    size = Effect(plan);

	    if (0) {
	    } else {
		if (size) {
		} else {
		    status = 163;
		    if (status) {
			break;
		    }
		}
	    }

	    fpnode_slip = (void *)
		((char *) base + (size + 1 + 3 & ~3) * CARDINAL_X);

	    rise = (4 - size - 1) & 3;

	    base += rise * CARDINAL_X;
	    fpnode_slip += rise;

	    status = back_spin(fpnode_data, (void *) base, fpnode_slip, norm);

	    break;
#endif				/* __X_ON__ */

	default:
	    status = 169;
	}
    } else {
	status = back_seek(fpnode_data, norm);
    }

    return status;
}


static int
back_port(struct fpnode_type *fpnode_data, struct fpnode_type *fpnode_slip,
	  unsigned norm)
{
    int status;

    do {
	unsigned part, plan, size;

	plan = fpplan(fpnode_data);

	size = Effect(plan);

	if (norm) {
	} else {
#if __SPELL_CHECK__
	    type_miss(MISS_TYPE, "terminal L node");
#endif				/* __SPELL_CHECK__ */
	}

	size++;

	part = (plan >> UPPER_HIGH & ~BLOCK_MASK)
	    - (plan >> LOWER_HIGH & (255 & ~BLOCK_MASK));
	for (; part; part--) {
	    if (fpnode_slip->e.base) {
		size--;
		status = back_node(fpnode_slip, norm);
		if (status) {
		    break;
		}
	    }

	    fpnode_slip++;
	}
	if (part) {
	    break;
	}

	if (size) {
#if __SPELL_CHECK__
	    type_miss(MISS_TYPE, "bad L size: %+d %d, range was %d .. %d",
		      size, Effect(plan) + 1,
		      plan >> LOWER_HIGH & (255 & ~BLOCK_MASK),
		      plan >> UPPER_HIGH & ~BLOCK_MASK);
#endif				/* __SPELL_CHECK__ */
	    status = 256;
	}
    } while (0);

    return status;
}


static int
back_seek(struct fpnode_type *fpnode_data, unsigned norm)
{
    int status;
    unsigned plan;

    plan = fpplan(fpnode_data);
    if (plan & 2) {
	status = 128;
    } else {
	status = 0;
	if (plan & 1) {
	    if (norm < sizeof(struct fpnode_type)) {
	    } else {
		status = 129;
	    }
	} else {
	    if (norm < sizeof(struct fpnode_type)) {
		status = 130;
	    }
	}
    }

    return status;
}


#if __X_ON__
static int
back_spin(struct fpnode_type *fpnode_data, unsigned *fare,
	  struct fpnode_type *fpnode_slip, unsigned norm)
{
    int status;

    do {
	byte seal[32];
	unsigned e, f, i, plan, rise, size, spin = 0, xeon;

	plan = fpplan(fpnode_data);

	memset(seal, 0, 32);

	xeon = plan & 1 << POINT_SIGN ? 2 : 3;

	norm -= xeon;

	if (norm) {
	} else {
# if __SPELL_CHECK__ && 1
	    type_miss(MISS_TYPE, "terminal X node");
# endif				/* __SPELL_CHECK__ */
	}

	size = Effect(plan);

	rise = size & 3;

	i = rise + 1;
	for (; i; i--) {
	    e = *fare++;
	    f = e >> 030;
	    if (seal[f >> 3] & 1 << (f & 7)) {
	    } else {
		seal[f >> 3] |= 1 << (f & 7);
		spin++;
	    }
	    if (e & 255) {
# if __SPELL_CHECK__
		type_miss(MISS_TYPE, "bad x-entry: %08x (in X%d)", e, xeon);
# endif				/* __SPELL_CHECK__ */
		status = 291;
		break;
	    }

	    fpnode_slip++;
	}
	if (i) {
	    break;
	}
	i = size - rise;
	for (; i; i--) {
	    f = *fare++;
	    if (e < f) {
	    } else {
# if __SPELL_CHECK__
		type_miss
		    (MISS_TYPE, "bad X sort: %08x %08x", e, f);
# endif				/* __SPELL_CHECK__ */
		status = 289;
		break;
	    }

	    e = f;
	    f = e >> 030;
	    if (seal[f >> 3] & 1 << (f & 7)) {
	    } else {
		seal[f >> 3] |= 1 << (f & 7);
		spin++;
	    }
	    if (e & 255) {
# if __SPELL_CHECK__
		type_miss(MISS_TYPE, "bad x-entry: %08x (in X%d)", e, xeon);
# endif				/* __SPELL_CHECK__ */
		status = 292;
		break;
	    }

	    fpnode_slip++;
	}
	if (i) {
	    break;
	}

	if (spin != Unique(plan)) {
# if __SPELL_CHECK__
	    type_miss(MISS_TYPE, "bad unique: %d %d, norm %d", spin,
		      Unique(plan), norm);
# endif				/* __SPELL_CHECK__ */
	    status = 288;
	    break;
	}

	/*
	 * turns out, testing xmap is more difficult than desirable.
	 * for its value depends on such fields as the unique count, which
	 * are updated independently of xmap.  and likely in a safe manner,
	 * too.
	 */
# if __X_MAP__
	if ((NARROW_LAR | 0) < (size & ~3)) {
	    unsigned xmap;

	    xmap = fpxmap(fpnode_data);
	    if (xmap) {
#  if 0
		Positive_node(fpnode_data, size & ~3, fare);
		if (xmap != fpxmap(fpnode_data)) {
#  if __SPELL_CHECK__
		    type_miss
			(MISS_TYPE, "bad xmap: %08x %08x (%d)",
			 fpxmap(fpnode_data), xmap, size + 1);
#  endif			/* __SPELL_CHECK__ */
		    status = 290;
		    break;
		}
#  endif			/* 0 */
	    } else {
#  if __SPELL_CHECK__
		type_miss
		    (MISS_TYPE, "bad xmap: %08x (%d)", xmap, size + 1);
#  endif			/* __SPELL_CHECK__ */
		status = 293;
		break;
	    }
	}
# endif				/* __X_MAP__ */

	fpnode_slip -= size + 1;

	while (1) {
	    status = back_node(fpnode_slip, norm);
	    if (status) {
		break;
	    } else {
		if (size) {
		    size--;
		    fpnode_slip++;
		} else {
		    break;
		}
	    }
	}
    } while (0);

    return status;
}
#endif				/* __X_ON__ */


#if __SPELL_CHECK__
static void
type_miss(int line, const char *miss, ...)
{
    va_list ap;

    va_start(ap, miss);
    fprintf(stderr, "%d: ", line);
    vfprintf(stderr, miss, ap);
    fprintf(stderr, "\n");
    va_end(ap);
}
#endif				/* __SPELL_CHECK__ */


int
l2ai_flow_risset(void *risset)
{
    int status;
    struct fpnode_type *fpnode_data;

    fpnode_data = &risset(risset)->link_a.fpdeck.fpnode;
    if (fpnode_data->e.base) {
	status = back_node
	    (fpnode_data, risset(risset)->link_a.fpdeck.link_v.size);
    } else {
	status = 0;
    }

    return status;
}
