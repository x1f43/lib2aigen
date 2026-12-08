#include <riss-config.h>

#include <config.h>

#include <stddef.h>
#include <string.h>

#include <kfs.h>
#include <riss-cards.h>
#include <riss-defs.h>
#include <riss-names.h>
#include <riss-patch.h>
#include <riss-types.h>

#define risset(risset)			((struct risset_type *) (risset))

/*
 * Helper: find the smallest byte strictly greater than `c` in an A_ZERO node.
 * Layout of A_ZERO keys at `slip` (with `size = Effect(plan)`):
 *   - Small insertion buffer: `size & 3` sorted bytes ending right before `slip + 3`
 *     (specifically at `slip + 3 - (size & 3)` .. `slip + 2`, scanned backward in Progress_node)
 *   - Main sorted array: `size & ~3` sorted bytes at `slip + 3` .. `slip + 3 + (size & ~3) - 1`
 *     (Note: wait â Progress_node scans `size & ~3` items starting at `slip + 3`, and `size & 3`
 *      items stepping backward from `slip + 3`, i.e. `slip[2]`, `slip[1]`, `slip[0]`!)
 *
 * Returns 1 and sets `*out_byte` and `*out_idx` (offset from `slip`) if found, 0 otherwise.
 */
static inline int
a_zero_next_byte(const byte *slip, unsigned size, int c,
                 byte *out_byte, unsigned *out_idx)
{
issue();
//(And good catch on our earlier x1f4_next_risset helper a_zero_next_byte: the main sorted array has (size & ~3) + 1 elements, so its loop bound should be i <= 3 + bulk rather than i < 3 + bulk!)
    unsigned rem = size & 3;
    unsigned bulk = size & ~3;
    unsigned best_idx = 0;
    int best_val = 256;
    unsigned i;

    /* 1. Check small sorted buffer: slots (3 - rem) .. 2 */
    for (i = 3 - rem; i < 3; i++) {
        if ((int) slip[i] > c) {
            best_val = slip[i];
            best_idx = i;
            break; /* buffer is sorted ascending */
        }
    }

    /* 2. Check main sorted array: slots 3 .. (3 + bulk - 1) */
    for (i = 3; i < 3 + bulk; i++) {
        if ((int) slip[i] > c) {
            if ((int) slip[i] < best_val) {
                best_val = slip[i];
                best_idx = i;
            }
            break; /* main array is sorted ascending */
        }
    }

    if (best_val < 256) {
        *out_byte = (byte) best_val;
        *out_idx = best_idx;
        return 1;
    }
    return 0;
}

/*
 * Helper: find the overall minimum byte in an A_ZERO node (used during minimum descent).
 */
static inline void
a_zero_min_byte(const byte *slip, unsigned size,
                byte *out_byte, unsigned *out_idx)
{
    unsigned rem = size & 3;
    unsigned bulk = size & ~3;
    unsigned best_idx = 0;
    int best_val = 256;

    if (rem > 0) {
        best_idx = 3 - rem;
        best_val = slip[best_idx];
    }
    if (bulk > 0 && (int) slip[3] < best_val) {
        best_idx = 3;
        best_val = slip[3];
    }

    *out_byte = (byte) best_val;
    *out_idx = best_idx;
}

/*
 * Helper: step into the child of an A_ZERO node at slot `idx`.
 */
static inline struct fpnode_type *
a_zero_child(const byte *slip, unsigned size, unsigned idx)
{
    struct fpnode_type *base = (struct fpnode_type *)
        (slip + ((size + 1 + INTEGRAL_Q_M) & ~INTEGRAL_Q_M));
    return base + idx;
}

/*
 * Helper: decode the minimum 16-bit key in a single C_ZERO chunk starting at `chunk_e`
 * (where `chunk_e` points to the `e` byte at the start of the chunk).
 */
static uint16_t
c_zero_chunk_min(const byte *chunk_e)
{
    unsigned e = chunk_e[0];
    unsigned fuse = chunk_e[1];
    const byte *p = chunk_e + 2;

    if ((fuse & 143) == 143) {
        switch (fuse) {
        case 143: /* Singleton: (e, p[0]) */
            return (uint16_t) ((e << 8) | p[0]);

        case 175: { /* Same-high doubleton: (e, p[0]) and (e, p[1]) */
            unsigned lo = p[0] < p[1] ? p[0] : p[1];
            return (uint16_t) ((e << 8) | lo);
        }

        case 207: { /* Arbitrary doubleton: (e, p[0]) and (p[1], p[2]) */
            uint16_t k0 = (uint16_t) ((e << 8) | p[0]);
            uint16_t k1 = (uint16_t) ((p[1] << 8) | p[2]);
            return k0 < k1 ? k0 : k1;
        }

        case 239: { /* 256-bit bitmap for high byte `e` at `p` */
            const unsigned *words = (const unsigned *) p;
            unsigned w;
            for (w = 0; w < 8; w++) {
                if (words[w] != 0) {
                    unsigned bit = 0;
                    unsigned mask = words[w];
                    while ((mask & 1u) == 0) {
                        mask >>= 1;
                        bit++;
                    }
                    return (uint16_t) ((e << 8) | (w << 5) | bit);
                }
            }
            return (uint16_t) (e << 8);
        }
        }
    }

    /* Reverse-delta Elias-Fano chunk: minimum key corresponds to the LAST (largest) delta */
    {
        unsigned max_key = (e << 8) | p[0];
        unsigned long rout = *(const unsigned long *) (p + 1);
        unsigned over = (fuse >> 4) | (((unsigned) rout & 1u) << 4);
        unsigned rail = fuse & 15;
        unsigned fail = (1u << rail) - 1u;
        unsigned trip, high_delta, bit_pos, low_bits, delta;

        over += 2;
        l2_2_jfs(trip, rout | 1ul, over);

        /* Last 1-bit is at bit index `trip` in `rout`, preceded by `trip - over` 0-bits */
        high_delta = trip - over;
        bit_pos = 9u + (over - 2u) * rail;
        low_bits = (*(const unsigned *) (p + (bit_pos >> 3)) >> (bit_pos & 7u)) & fail;
        delta = (high_delta << rail) | low_bits;
        return (uint16_t) (max_key - delta);
    }
}

/*
 * Helper: find the smallest 16-bit key strictly greater than `target` in a single
 * C_ZERO chunk starting at `chunk_e`. Returns 1 and sets `*out_key` if found, 0 otherwise.
 */
static int
c_zero_chunk_next(const byte *chunk_e, uint16_t target, uint16_t *out_key)
{
    unsigned e = chunk_e[0];
    unsigned fuse = chunk_e[1];
    const byte *p = chunk_e + 2;

    if ((fuse & 143) == 143) {
        switch (fuse) {
        case 143: {
            uint16_t k = (uint16_t) ((e << 8) | p[0]);
            if (k > target) {
                *out_key = k;
                return 1;
            }
            return 0;
        }

        case 175: {
            uint16_t k0 = (uint16_t) ((e << 8) | p[0]);
            uint16_t k1 = (uint16_t) ((e << 8) | p[1]);
            uint16_t best = 0xFFFFu;
            int found = 0;
            if (k0 > target) {
                best = k0;
                found = 1;
            }
            if (k1 > target && (!found || k1 < best)) {
                best = k1;
                found = 1;
            }
            if (found) {
                *out_key = best;
            }
            return found;
        }

        case 207: {
            uint16_t k0 = (uint16_t) ((e << 8) | p[0]);
            uint16_t k1 = (uint16_t) ((p[1] << 8) | p[2]);
            uint16_t best = 0xFFFFu;
            int found = 0;
            if (k0 > target) {
                best = k0;
                found = 1;
            }
            if (k1 > target && (!found || k1 < best)) {
                best = k1;
                found = 1;
            }
            if (found) {
                *out_key = best;
            }
            return found;
        }

        case 239: {
            const unsigned *words = (const unsigned *) p;
            unsigned hi = target >> 8;
            unsigned start_lo, w, start_word, mask;

            if (e < hi) {
                return 0;
            }
            start_lo = (e > hi) ? 0u : ((target & 0xFFu) + 1u);
            if (start_lo >= 256u) {
                return 0;
            }

            start_word = start_lo >> 5;
            mask = words[start_word] & (~0u << (start_lo & 31u));
            for (w = start_word; w < 8u; w++) {
                if (w > start_word) {
                    mask = words[w];
                }
                if (mask != 0) {
                    unsigned bit = 0;
                    while ((mask & 1u) == 0) {
                        mask >>= 1;
                        bit++;
                    }
                    *out_key = (uint16_t) ((e << 8) | (w << 5) | bit);
                    return 1;
                }
            }
            return 0;
        }
        }
    }

    /* Reverse-delta Elias-Fano chunk: keys are in descending order from max_key */
    {
        unsigned max_key = (e << 8) | p[0];
        unsigned long rout;
        unsigned over, rail, fail, trip, bit_pos, high_delta, idx;
        uint16_t best = 0;
        int found = 0;

        if (max_key <= (unsigned) target) {
            return 0;
        }

        /* Element 0 is max_key itself */
        best = (uint16_t) max_key;
        found = 1;

        rout = *(const unsigned long *) (p + 1);
        over = (fuse >> 4) | (((unsigned) rout & 1u) << 4);
        over += 2;
        rail = fuse & 15;
        fail = (1u << rail) - 1u;

        l2_2_jfs(trip, rout | 1ul, over);
        rout >>= 1;
        high_delta = 0;
        bit_pos = 9u;

        /* Walk the remaining `over - 1` elements in descending key order */
        for (idx = 0; idx < over - 1u; ) {
            if (rout & 1ul) {
                unsigned low_bits = (*(const unsigned *) (p + (bit_pos >> 3)) >> (bit_pos & 7u)) & fail;
                unsigned delta = (high_delta << rail) | low_bits;
                uint16_t k = (uint16_t) (max_key - delta);
                if (k > target) {
                    best = k;
                } else {
                    /* Keys strictly decrease, so no subsequent element can be > target */
                    break;
                }
                bit_pos += rail;
                idx++;
            } else {
                high_delta++;
            }
            rout >>= 1;
        }

        if (found) {
            *out_key = best;
        }
        return found;
    }
}

/*
 * Advance pointer `v` (initially pointing at `fuse` of a chunk) to the start of the next chunk.
 */
static inline const byte *
c_zero_skip_chunk(const byte *v_fuse)
{
    unsigned fuse = *v_fuse;
    if ((fuse & 143) == 143) {
        return v_fuse + (0x21040302u >> (fuse >> 2 & 24) & 255u);
    } else {
        const byte *p = v_fuse + 1; /* points to low byte of max_key */
        unsigned long rout = *(const unsigned long *) (p + 1);
        unsigned over = (fuse >> 4) | (((unsigned) rout & 1u) << 4);
        unsigned rail = fuse & 15;
        unsigned trip;

        over += 2;
        l2_2_jfs(trip, rout | 1ul, over);
        return p + ((8u + 7u + 1u + trip + rail * over) >> 3);
    }
}

/*
 * Phase 2 helper for C_ZERO: write the minimum 2-byte key in `u` to `out[0..1]`.
 */
static void
c_zero_min_descend(const byte *u, byte *out)
{
    const byte *v = u + GAUGE;
    uint16_t k = c_zero_chunk_min(v);
    out[0] = (byte) (k >> 8);
    out[1] = (byte) (k & 0xFFu);
}

/*
 * Find the smallest 2-byte key in C_ZERO `u` strictly greater than `r[0..1]`.
 * Returns 1 and writes the 2 bytes to `out[0..1]` if found, 0 otherwise.
 */
static int
c_zero_next(const byte *u, const byte *r, unsigned plan, byte *out)
{
    const byte *v = u + GAUGE;
    const byte *u_end = v + ((plan & SCOPE_MASK) >> SCOPE_SIGN);
    unsigned c = r[0];
    uint16_t target = (uint16_t) ((c << 8) | r[1]);

    while (v != u_end) {
        const byte *chunk_start = v;
        unsigned e = *v++;

        if (e < c) {
            v = c_zero_skip_chunk(v);
            continue;
        }

        /* Because chunks are sorted ascending by max high-byte `e`, the first chunk
         * with `e >= c` is guaranteed to hold the successor if one exists in `C_ZERO`! */
        {
            uint16_t found_key;
            if (c_zero_chunk_next(chunk_start, target, &found_key)) {
                out[0] = (byte) (found_key >> 8);
                out[1] = (byte) (found_key & 0xFFu);
                return 1;
            }
            /* Edge case: `e == c`, all keys in this chunk were <= target, check next chunk */
            v = c_zero_skip_chunk(v);
            if (v != u_end) {
                uint16_t next_min = c_zero_chunk_min(v);
                out[0] = (byte) (next_min >> 8);
                out[1] = (byte) (next_min & 0xFFu);
                return 1;
            }
            return 0;
        }
    }

    return 0;
}

/*
 * Helper: returns 1 if slot `k` (with `i = size - k` remaining entries after it)
 * in an R_ZERO node points to a range-consuming child (K_NODE or C_ZERO) that
 * includes the current byte as part of its own key, or 0 if slot `k` only
 * matches the single byte `fare[0]` (`e`).
 */
static inline int
r_zero_range_consumes_byte(const byte *fare, unsigned i,
                           const struct fpnode_type *child)
{
    int e = *fare;
    if (fare[1 & ~(i - 1 >> 12)] - e == (e + 1 >> 8 ^ 1)) {
        return 0;
    }
    unsigned cplan = fpplan(child);
    return (((cplan & 2) << (cplan >> TYPE_BITS & 31)) & SUB_ZERO) == 0;
}

/*
 * Phase 2 helper for K_NODE:
 * Starting at serialized subnode stream `r` with `l` bytes remaining to fill in `out`,
 * greedily pick the lexicographically smallest path to the end of the key.
 */
static void
k_node_min_descend(const byte *r, unsigned l, byte *out)
{
    unsigned c = *r++;

    while (1) {
        if (c & 1) {
            unsigned i = *r++;
            memcpy(out, r, i);
            r += i;
            out += i;
            l -= i;
        }
        if (c & 2) {
            /* Sorted terminal bucket: first entry of width `l` is the minimum */
            memcpy(out, r, l);
            return;
        }
        /* Internal branching subnode: first branch is the minimum */
        *out++ = *r++;
        l--;
        c = *r++;
        if (c == l) {
            /* Direct singleton leaf suffix */
            memcpy(out, r, l);
            return;
        }
        c = *r++;
    }
}

/*
 * Find the lexicographically smallest suffix in a K_NODE strictly greater than `v`
 * (of length `l`), writing it to `out`.
 * Returns 1 if found, 0 if all keys in this K_NODE are <= `v`.
 */
static int
k_node_next(const byte *r, const byte *v, unsigned l,
            struct fpnode_type *fpnode_data, byte *out)
{
    unsigned c, e, i;
    unsigned total_l = l;

    /* Checkpoint for the deepest branch strictly greater than `v` inside K_NODE */
    const byte *fork_r = NULL;
    unsigned fork_l = 0;
    unsigned fork_offset = 0;
    byte fork_byte = 0;
    int fork_is_leaf = 0;

#if __K_MAP__
    if (1) {
        unsigned kmap = fpxmap(fpnode_data);
        if ((~(int) (*v - (kmap & 255))) >> 8 & kmap) {
            c = (kmap & 65280) >> 8;
            r += kmap >> 16;
        } else {
            c = *r++;
        }
    }
#else
    (void) fpnode_data;
    c = *r++;
#endif /* __K_MAP__ */

    while (1) {
        if (c & 1) {
            i = *r++;
            for (; i; i--, l--, r++, v++) {
                if (*r != *v) {
                    if (*r > *v) {
                        /* Entire subnode under this prefix is > v */
                        unsigned off = total_l - l;
                        memcpy(out + off, r, i);
                        r += i;
                        l -= i;
                        if (l == 0) {
                            return 1;
                        }
                        if (c & 2) {
                            memcpy(out + (total_l - l), r, l);
                        } else {
                            /* Enter branching subnode minimum descent */
                            *out = 0; /* overwritten below */
                            byte *dst = out + (total_l - l);
                            *dst++ = *r++;
                            l--;
                            c = *r++;
                            if (c == l) {
                                memcpy(dst, r, l);
                            } else {
                                k_node_min_descend(r, l, dst);
                            }
                        }
                        return 1;
                    }
                    goto k_backtrack;
                }
                out[total_l - l] = *r;
            }
        }

        if (c & 2) {
            /* Sorted bucket of (c >> 2) suffixes of length `l` */
            unsigned count = c >> 2;
            for (; count; count--, r += l) {
                const byte *s = r;
                const byte *n = v;
                unsigned rem = l;
                int diff = 0;

                for (; rem && !(diff = (int) *s - (int) *n);
                     rem--, s++, n++);
                if (rem && diff > 0) {
                    memcpy(out + (total_l - l), r, l);
                    return 1;
                }
            }
            goto k_backtrack;
        }

        /* Internal branching subnode: (c >> 2) sorted branches */
        {
            unsigned count = c >> 2;
            e = *v++;
            l--;

            for (; count; count--) {
                byte b = *r;
                unsigned span = r[1];

                if (b < e) {
                    r += 2 + span;
                    continue;
                }
                if (b > e) {
                    /* First branch strictly > e is our deepest fork here */
                    fork_r = r + 2;
                    fork_l = l;
                    fork_offset = total_l - l - 1;
                    fork_byte = b;
                    fork_is_leaf = (span == l);
                    goto k_backtrack;
                }

                /* b == e: record next sibling (if any) as fork before descending */
                if (count > 1) {
                    const byte *next_sibling = r + 2 + span;
                    unsigned next_span = next_sibling[1];
                    fork_r = next_sibling + 2;
                    fork_l = l;
                    fork_offset = total_l - l - 1;
                    fork_byte = next_sibling[0];
                    fork_is_leaf = (next_span == l);
                }

                out[total_l - l - 1] = b;
                r += 2;
                if (span == l) {
                    /* Exact match check against singleton leaf suffix */
                    const byte *s = r;
                    const byte *n = v;
                    unsigned rem = l;
                    int diff = 0;

                    for (; rem && !(diff = (int) *s - (int) *n);
                         rem--, s++, n++);
                    if (rem && diff > 0) {
                        memcpy(out + (total_l - l), r, l);
                        return 1;
                    }
                    goto k_backtrack;
                }

                /* Descend into child serialized subnode */
                c = *r++;
                break;
            }

            if (count == 0) {
                goto k_backtrack;
            }
        }
    }

  k_backtrack:
    if (fork_r == NULL) {
        return 0;
    }

    out[fork_offset] = fork_byte;
    if (fork_l == 0) {
        return 1;
    }
    if (fork_is_leaf) {
        memcpy(out + fork_offset + 1, fork_r, fork_l);
    } else {
        k_node_min_descend(fork_r, fork_l, out + fork_offset + 1);
    }
    return 1;
}

/*
 * Helper: given a set bit `b` (0..255) in a J_ZERO bitmap at `bmap` (`slip + J_LEAD`),
 * compute its child index in `fpnode_data` (`bmap + 32`) using Assemble_node.
 */
static inline unsigned
j_zero_bitmap_child_idx(const byte *bmap, unsigned plan, int c)
{
    const integral_q *words = (const integral_q *) bmap;
    integral_q jack;
    unsigned muse;

    J_TYPE_X(words, c, jack);
    Assemble_node(bmap, (Effect(plan) & ~3) + 2, muse);
    return 2 + muse;
}

/*
 * Helper: find the smallest byte strictly greater than `c` in a J_ZERO node.
 * `slip` points to the start of the J_ZERO payload (before `+ J_LEAD`).
 */
static inline int
j_zero_next_byte(const byte *slip, unsigned plan, int c,
                 byte *out_byte, unsigned *out_idx)
{
    const byte *bmap = slip + J_LEAD;
    const integral_q *words = (const integral_q *) bmap;
    unsigned rem = Effect(plan) & 3;
    int best_val = 256;
    unsigned best_idx = 0;
    unsigned i;

    /* 1. Scan 256-bit bitmap for smallest bit > c */
    if (c + 1 < 256) {
        unsigned target = (unsigned) (c + 1);
#if INTEGRAL_Q == 8
        unsigned w = target >> 6;
        integral_q mask = words[w] & (~(integral_q) 0 << (target & 63));
        for (; w < 4; w++) {
            if (w > (target >> 6)) {
                mask = words[w];
            }
            if (mask != 0) {
                unsigned bit = 0;
                while ((mask & 1u) == 0) {
                    mask >>= 1;
                    bit++;
                }
                best_val = (int) ((w << 6) | bit);
                best_idx = j_zero_bitmap_child_idx(bmap, plan, best_val);
                break;
            }
        }
#else
        unsigned w = target >> 5;
        integral_q mask = words[w] & (~(integral_q) 0 << (target & 31));
        for (; w < 8; w++) {
            if (w > (target >> 5)) {
                mask = words[w];
            }
            if (mask != 0) {
                unsigned bit = 0;
                while ((mask & 1u) == 0) {
                    mask >>= 1;
                    bit++;
                }
                best_val = (int) ((w << 5) | bit);
                best_idx = j_zero_bitmap_child_idx(bmap, plan, best_val);
                break;
            }
        }
#endif
    }

    /* 2. Check the `rem` unindexed buffer slots at bmap[-rem .. -1] -> child indices (3 - rem) .. 2 */
    for (i = 0; i < rem; i++) {
        byte b = bmap[-(int) (i + 1)];
        if ((int) b > c && (int) b < best_val) {
            best_val = b;
            best_idx = 2 - i;
        }
    }

    if (best_val < 256) {
        *out_byte = (byte) best_val;
        *out_idx = best_idx;
        return 1;
    }
    return 0;
}

/*
 * Helper: find the overall minimum byte in a J_ZERO node.
 */
static inline void
j_zero_min_byte(const byte *slip, unsigned plan,
                byte *out_byte, unsigned *out_idx)
{
    j_zero_next_byte(slip, plan, -1, out_byte, out_idx);
}

/*
 * Phase 2: From `fpnode_data` (with `norm` bytes remaining to fill at `out`),
 * greedily descend along the lexicographically smallest path to complete `next`.
 */
static void
risset_min_descend(struct fpnode_type *fpnode_data, unsigned norm, byte *out)
{
    while (1) {
        byte *slip = fpnode_data->f.node;
        unsigned plan = fpplan(fpnode_data);
        unsigned length, size;

        switch (plan & NODE_MASK) {
        case A_NODE:
            hold_note(length, slip);
            slip += *slip;
            memcpy(out, slip, length);
            out += length;
            norm -= length;
            /* fall through */

        case A_ZERO: {
            byte min_b;
            unsigned min_idx;

            size = Effect(plan);
            a_zero_min_byte(slip, size, &min_b, &min_idx);
            *out++ = min_b;
            norm--;
            fpnode_data = a_zero_child(slip, size, min_idx);
            break;
        }

        /* Inside risset_min_descend: */
#if __C_ON__
        case C_ZERO:
            c_zero_min_descend(slip, out);
            return;
#endif /* __C_ON__ */

        case J_NODE:
            hold_note(length, slip);
            slip += *slip;
            memcpy(out, slip, length);
            out += length;
            norm -= length;
            /* fall through */

        case J_ZERO: {
            byte min_b;
            unsigned min_idx;

            j_zero_min_byte(slip, plan, &min_b, &min_idx);
            *out++ = min_b;
            norm--;
            fpnode_data = (struct fpnode_type *) (slip + J_LEAD + 32) + min_idx;
            break;
        }

        /* Inside risset_min_descend: */
        case K_NODE:
            k_node_min_descend(slip, norm, out);
            return;

        case L_NODE:
            hold_note(length, slip);
            slip += *slip;
            memcpy(out, slip, length);
            out += length;
            norm -= length;
            /* fall through */

        case L_ZERO: {
            unsigned lower = plan >> LOWER_HIGH & (255 & ~BLOCK_MASK);
            unsigned upper = plan >> UPPER_HIGH & ~BLOCK_MASK;
            struct fpnode_type *children = (struct fpnode_type *) slip;
            unsigned span = upper - lower;
            unsigned i;

            for (i = 0; i < span; i++) {
                if (children[i].e.base != NULL) {
                    *out++ = (byte) (lower + i);
                    norm--;
                    fpnode_data = &children[i];
                    break;
                }
            }
            break;
        }

#if __F_ON__
        case F_NODE:
            hold_note(length, slip);
            slip += *slip;
            memcpy(out, slip, length);
            out += length;
            norm -= length;
            /* fall through */

        case F_ZERO: {
            const unsigned *words = (const unsigned *) slip;
            unsigned w;

            for (w = 0; w < 8; w++) {
                if (words[w] != 0) {
                    unsigned bit = 0;
                    unsigned mask = words[w];
                    while ((mask & 1u) == 0) {
                        mask >>= 1;
                        bit++;
                    }
                    *out = (byte) ((w << 5) | bit);
                    return;
                }
            }
            return;
        }
#endif /* __F_ON__ */

        case R_NODE:
            hold_note(length, slip);
            slip += *slip;
            memcpy(out, slip, length);
            out += length;
            norm -= length;
            /* fall through */

        case R_ZERO: {
            struct fpnode_type *children;
            size = Effect(plan);
            children = (struct fpnode_type *)
                (slip + ((size + 1 + INTEGRAL_Q_M) & ~INTEGRAL_Q_M));

            if (!r_zero_range_consumes_byte(slip, size, &children[0])) {
                *out++ = slip[0];
                norm--;
            }
            fpnode_data = &children[0];
            break;
        }

        case S_NODE:
fatal("prolly broken");
            slip = S_LINE(fpnode_data);
            *out = *slip;
            return;

        default:
            if (plan & 1) {
                /* First entry in the sorted bucket of `j` suffixes */
                slip = fpnode_data->e.x.make;
                memcpy(out, slip, norm);
            } else {
                slip = fpnode_data->e.base;
                if (slip) {
                    memcpy(out, slip, norm);
                }
            }
            return;
        }
    }
}

/*
 * Find the lexicographically smallest key in `risset` strictly greater than `name`.
 * Returns 1 if found (storing the key at `next`), 0 otherwise.
 */
int
x1f4_next_risset(void *risset, const byte *name, byte *next)
{
    struct fpnode_type *fpnode_data;
    unsigned total_size, norm;

    /* Checkpoint for the deepest branch strictly greater than `name` */
    struct fpnode_type *fork_child = NULL;
    unsigned fork_offset = 0;
    byte fork_byte = 0;
    int fork_no_byte = 0;

    total_size = risset(risset)->link_a.fpdeck.link_v.size;
    norm = total_size;
    fpnode_data = &risset(risset)->link_a.fpdeck.fpnode;

    while (1) {
        byte *slip = fpnode_data->f.node;
        unsigned plan = fpplan(fpnode_data);
        unsigned length, size;
        int c;

	// set fork_no_byte = 0; on all non-R_ZERO fork assignments
	fork_no_byte = 0;

        switch (plan & NODE_MASK) {
        case A_NODE:
            hold_note(length, slip);
            slip += *slip;

            for (; length; length--, norm--, name++, slip++) {
                if (*name != *slip) {
                    if (*name < *slip) {
                        /* Entire subtree under this node is > name */
                        unsigned offset = total_size - norm;
                        memcpy(next + offset, slip, length);
                        norm -= length;
                        if (norm == 0) {
                            return 1;
                        }
                        /* Enter A_ZERO min-descent directly */
                        goto a_zero_min_entry;
                    }
                    goto backtrack;
                }
                next[total_size - norm] = *slip;
            }
            /* fall through */

        case A_ZERO: {
            byte *fare;
            byte next_b;
            unsigned next_idx;

            size = Effect(plan);
            c = *name;

            /* Record right-sibling branch if one exists at this node */
            if (a_zero_next_byte(slip, size, c, &next_b, &next_idx)) {
                fork_child = a_zero_child(slip, size, next_idx);
                fork_offset = total_size - norm;
                fork_byte = next_b;
            }

            fare = slip;
#define ___next_a_miss() goto backtrack;
            Progress_node_S(fare, size, ___next_a_miss);
#undef ___next_a_miss

            next[total_size - norm] = (byte) c;
            fpnode_data = a_zero_child(slip, size, (unsigned) (fare - slip));
            name++;
            norm--;
            break;

        a_zero_min_entry: {
            byte min_b;
            unsigned min_idx;
            size = Effect(plan);
            a_zero_min_byte(slip, size, &min_b, &min_idx);
            next[total_size - norm] = min_b;
            norm--;
            risset_min_descend(a_zero_child(slip, size, min_idx), norm,
                               next + (total_size - norm));
            return 1;
        }
        }

        /* Inside x1f4_next_risset: */
#if __C_ON__
        case C_ZERO:
            if (c_zero_next(slip, name, plan, next + (total_size - 2))) {
                return 1;
            }
            goto backtrack;
#endif /* __C_ON__ */

#if __F_ON__
        case F_NODE:
            hold_note(length, slip);
            slip += *slip;

            for (; length; length--, norm--, name++, slip++) {
                if (*name != *slip) {
                    if (*name < *slip) {
                        unsigned offset = total_size - norm;
                        memcpy(next + offset, slip, length);
                        norm -= length;
                        /* F_ZERO follows immediately for the final byte */
                        c = -1;
                        goto f_zero_search;
                    }
                    goto backtrack;
                }
                next[total_size - norm] = *slip;
            }
            /* fall through */

        case F_ZERO: {
            const unsigned *words;
            unsigned w, start_word, mask;

            c = *name;

        f_zero_search:
            words = (const unsigned *) slip;
            if (c < 0) {
                start_word = 0;
                mask = words[0];
            } else {
                unsigned target = (unsigned) c + 1;
                if (target >= 256) {
                    goto backtrack;
                }
                start_word = target >> 5;
                mask = words[start_word] & (~0u << (target & 31));
            }

            for (w = start_word; w < 8; w++) {
                if (w > start_word) {
                    mask = words[w];
                }
                if (mask != 0) {
                    unsigned bit = 0;
                    while ((mask & 1u) == 0) {
                        mask >>= 1;
                        bit++;
                    }
                    next[total_size - 1] = (byte) ((w << 5) | bit);
                    return 1;
                }
            }
            goto backtrack;
        }
#endif /* __F_ON__ */

#if __J_ON__
        case J_NODE:
            hold_note(length, slip);
            slip += *slip;

            for (; length; length--, norm--, name++, slip++) {
                if (*name != *slip) {
                    if (*name < *slip) {
                        unsigned offset = total_size - norm;
                        memcpy(next + offset, slip, length);
                        norm -= length;
                        if (norm == 0) {
                            return 1;
                        }
                        goto j_zero_min_entry;
                    }
                    goto backtrack;
                }
                next[total_size - norm] = *slip;
            }
            /* fall through */

        case J_ZERO: {
            byte *bmap = slip + J_LEAD;
            struct fpnode_type *children = (struct fpnode_type *) (bmap + 32);
            byte next_b;
            unsigned next_idx, rem, i;
            integral_q jack;

            c = *name;

            /* 1. Record smallest right-sibling branch > c if one exists */
            if (j_zero_next_byte(slip, plan, c, &next_b, &next_idx)) {
                fork_child = &children[next_idx];
                fork_offset = total_size - norm;
                fork_byte = next_b;
                fork_no_byte = 0;
            }

            /* 2. Follow exact match c if present (bitmap first, then 3-slot buffer) */
            if (J_TYPE_X((integral_q *) bmap, c, jack)) {
                unsigned muse;

                Assemble_node(bmap, (Effect(plan) & ~3) + 2, muse);
                fpnode_data = &children[2 + muse];
            } else {
                rem = Effect(plan) & 3;
                for (i = 0; i < rem; i++) {
                    if (c == bmap[-(int) (i + 1)]) {
                        fpnode_data = &children[2 - i];
                        break;
                    }
                }
                if (i == rem) {
                    goto backtrack;
                }
            }

            next[total_size - norm] = (byte) c;
            name++;
            norm--;
            break;

        j_zero_min_entry: {
            byte min_b;
            unsigned min_idx;
            struct fpnode_type *children = (struct fpnode_type *) (slip + J_LEAD + 32);

            j_zero_min_byte(slip, plan, &min_b, &min_idx);
            next[total_size - norm] = min_b;
            norm--;
            risset_min_descend(&children[min_idx], norm,
                               next + (total_size - norm));
            return 1;
        }
        }
#endif /* __J_ON__ */

        /* Inside x1f4_next_risset: */
        case K_NODE:
            if (k_node_next(slip, name, norm, fpnode_data,
                            next + (total_size - norm))) {
                return 1;
            }
            goto backtrack;

        case L_NODE:
            hold_note(length, slip);
            slip += *slip;

            for (; length; length--, norm--, name++, slip++) {
                if (*name != *slip) {
                    if (*name < *slip) {
                        unsigned offset = total_size - norm;
                        memcpy(next + offset, slip, length);
                        norm -= length;
                        if (norm == 0) {
                            return 1;
                        }
                        goto l_zero_min_entry;
                    }
                    goto backtrack;
                }
                next[total_size - norm] = *slip;
            }
            /* fall through */

        case L_ZERO: {
            unsigned lower = plan >> LOWER_HIGH & (255 & ~BLOCK_MASK);
            unsigned upper = plan >> UPPER_HIGH & ~BLOCK_MASK;
            struct fpnode_type *children = (struct fpnode_type *) slip;
            unsigned span = upper - lower;
            unsigned scan_start, i;

            c = *name;

            /* Record smallest branch > c in [lower, upper) if one exists */
            if ((unsigned) c < lower) {
                scan_start = 0;
            } else if ((unsigned) c + 1 < upper) {
                scan_start = ((unsigned) c - lower) + 1;
            } else {
                scan_start = span;
            }

            for (i = scan_start; i < span; i++) {
                if (children[i].e.base != NULL) {
                    fork_child = &children[i];
                    fork_offset = total_size - norm;
                    fork_byte = (byte) (lower + i);
                    break;
                }
            }

            /* Follow exact match if present */
            if ((unsigned) c < lower || (unsigned) c >= upper) {
                goto backtrack;
            }
            fpnode_data = &children[(unsigned) c - lower];
            if (fpnode_data->e.base == NULL) {
                goto backtrack;
            }

            next[total_size - norm] = (byte) c;
            name++;
            norm--;
            break;

        l_zero_min_entry: {
            unsigned lower = plan >> LOWER_HIGH & (255 & ~BLOCK_MASK);
            unsigned upper = plan >> UPPER_HIGH & ~BLOCK_MASK;
            struct fpnode_type *children = (struct fpnode_type *) slip;
            unsigned span = upper - lower;
            unsigned i;

            for (i = 0; i < span; i++) {
                if (children[i].e.base != NULL) {
                    next[total_size - norm] = (byte) (lower + i);
                    norm--;
                    risset_min_descend(&children[i], norm,
                                       next + (total_size - norm));
                    return 1;
                }
            }
            return 0;
        }
        }

        case R_NODE:
            hold_note(length, slip);
            slip += *slip;

            for (; length; length--, norm--, name++, slip++) {
                if (*name != *slip) {
                    if (*name < *slip) {
                        unsigned offset = total_size - norm;
                        memcpy(next + offset, slip, length);
                        norm -= length;
                        if (norm == 0) {
                            return 1;
                        }
                        goto r_zero_min_entry;
                    }
                    goto backtrack;
                }
                next[total_size - norm] = *slip;
            }
            /* fall through */

        case R_ZERO: {
            byte *fare;
            struct fpnode_type *children;
            unsigned i, k;
            int e;

            size = Effect(plan);
            children = (struct fpnode_type *)
                (slip + ((size + 1 + INTEGRAL_Q_M) & ~INTEGRAL_Q_M));
            c = *name;

            /* If c is strictly before the first range, range 0 is our successor */
            if ((byte) c < slip[0]) {
                goto r_zero_min_entry;
            }

            fare = slip;
            i = size;
            Outright_node(fare, i);
            k = (unsigned) (fare - slip);

            /* Record range k + 1 as right-sibling fork if one exists */
            if (k < size) {
                fork_child = &children[k + 1];
                fork_offset = total_size - norm;
                fork_byte = slip[k + 1];
                fork_no_byte = r_zero_range_consumes_byte(fare + 1, i - 1,
                                                          &children[k + 1]);
            }

            e = *fare;
            if (r_zero_range_consumes_byte(fare, i, &children[k])) {
                /* Child (K_NODE or C_ZERO) consumes the current byte itself */
                fpnode_data = &children[k];
            } else {
                /* Range k only matches the exact byte `e` */
                if (c != e) {
                    goto backtrack;
                }
                next[total_size - norm] = (byte) e;
                name++;
                norm--;
                fpnode_data = &children[k];
            }
            break;

        r_zero_min_entry:
            size = Effect(plan);
            children = (struct fpnode_type *)
                (slip + ((size + 1 + INTEGRAL_Q_M) & ~INTEGRAL_Q_M));
            if (!r_zero_range_consumes_byte(slip, size, &children[0])) {
                next[total_size - norm] = slip[0];
                norm--;
            }
            risset_min_descend(&children[0], norm, next + (total_size - norm));
            return 1;
        }

        case S_NODE:
fatal("prolly broken");
            slip = S_LINE(fpnode_data);
            length = Effect(plan);
            c = *name;

            for (; length && (int) *slip <= c; slip++, length--);
            if (length) {
                next[total_size - 1] = *slip;
                return 1;
            }
            goto backtrack;

        default:
            if (plan & 1) {
                const byte *n;
                unsigned i, j;

                slip = fpnode_data->e.x.make;
                j = plan >> 2 & 31;

                if (norm == 1) {
                    c = *name;
                    for (; j && (int) *slip <= c; j--, slip++);
                    if (j) {
                        next[total_size - 1] = *slip;
                        return 1;
                    }
                } else {
                    for (; j; j--) {
                        int diff = 0;
                        n = name;
                        for (i = norm; i && !(diff = (int) *n - (int) *slip);
                             i--, n++, slip++);
                        if (i && diff < 0) {
                            /* `slip` is at the mismatching byte; rewind to start of entry */
                            const byte *entry_start = slip - (norm - i);
                            memcpy(next + (total_size - norm), entry_start, norm);
                            return 1;
                        }
                        slip += i;
                    }
                }
            } else {
                slip = fpnode_data->e.base;
                if (slip) {
                    const byte *n = name;
                    const byte *s = slip;
                    unsigned rem = norm;
                    int diff = 0;

                    for (; rem && !(diff = (int) *n - (int) *s);
                         rem--, n++, s++);
                    if (rem && diff < 0) {
                        memcpy(next + (total_size - norm), slip, norm);
                        return 1;
                    }
                }
            }
            goto backtrack;
        }
    }

  backtrack:
    if (fork_child == NULL) {
        return 0;
    }

#if 0 //before R
    next[fork_offset] = fork_byte;
    norm = total_size - fork_offset - 1;
    if (norm == 0) {
        return 1;
    }

    risset_min_descend(fork_child, norm, next + fork_offset + 1);
#else
    if (fork_no_byte) {
        norm = total_size - fork_offset;
        risset_min_descend(fork_child, norm, next + fork_offset);
    } else {
        next[fork_offset] = fork_byte;
        norm = total_size - fork_offset - 1;
        if (norm > 0) {
            risset_min_descend(fork_child, norm, next + fork_offset + 1);
        }
    }
#endif

    return 1;
}
