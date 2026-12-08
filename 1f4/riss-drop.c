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

#define true(e)				1

#define risset(risset)			((struct risset_type *) (risset))

struct k_drop_step {
    byte *hdr;       /* Pointer to subnode header byte `c` */
    byte *span_ptr;  /* Pointer to parent branch's `span` byte (NULL at root) */
    unsigned rem_l;  /* Key bytes remaining upon entering this subnode */
};

/*
 * Stub: prepend `prefix[0 .. prefix_len - 1]` onto child node `child`.
 * Returns 0 if merged into `child`, non-zero if `child` cannot absorb a prefix.
 */
static int
prepend(void *risset, struct fpnode_type *child,
        const byte *prefix, unsigned prefix_len)
{
// can this child be a C, or a type admitting no prefix?
    (void) risset;
    (void) child;
    (void) prefix;
    (void) prefix_len;
    return -1;
}

/*
 * Helper: find the byte key corresponding to bitmap child slot `target_slot` (>= 3)
 * in a J_ZERO node (`bmap = slip + J_LEAD`).
 */
static byte
j_zero_byte_for_bitmap_slot(const byte *bmap, unsigned target_slot)
{
    const uint64_t *words = (const uint64_t *) bmap;
    unsigned seen = 0;
    unsigned w;

    for (w = 0; w < 4u; w++) {
        uint64_t mask = words[w];
        unsigned w_pop = (unsigned) __builtin_popcountll(mask);
        if (seen + w_pop > (target_slot - 3u)) {
            unsigned want = (target_slot - 3u) - seen;
            while (want--) {
                mask &= mask - 1ull;
            }
            return (byte) ((w << 6) | (unsigned) __builtin_ctzll(mask));
        }
        seen += w_pop;
    }
    return 0;
}

/*
 * Helper: update `bmap` and cached quadrant popcounts (`-J_MIND`, `-J_SLIP`)
 * when clearing (`delta = -1`) or setting (`delta = +1`) bit `b` in `J_ZERO`.
 */
static inline void
j_zero_bmap_bit(byte *bmap, byte b, int delta)
{
    uint64_t *words = (uint64_t *) bmap;
    if (delta > 0) {
        words[b >> 6] |= (1ull << (b & 63u));
    } else {
        words[b >> 6] &= ~(1ull << (b & 63u));
    }
    if (b < 64u) {
        bmap[-J_MIND] = (byte) ((int) bmap[-J_MIND] + delta);
    } else if (b >= 192u) {
        bmap[-J_SLIP] = (byte) ((int) bmap[-J_SLIP] + delta);
    }
}

/*
 * Helper: return the 0-based `children` slot (>= 3) for a set bit `b` in `bmap`.
 */
static inline unsigned
j_zero_slot_for_byte(const byte *bmap, byte b)
{
    const uint64_t *words = (const uint64_t *) bmap;
    unsigned w = b >> 6;
    unsigned rank = 0;
    unsigned i;

    for (i = 0; i < w; i++) {
        rank += (unsigned) __builtin_popcountll(words[i]);
    }
    if ((b & 63u) > 0) {
        uint64_t mask = (1ull << (b & 63u)) - 1ull;
        rank += (unsigned) __builtin_popcountll(words[w] & mask);
    }
    return 3u + rank;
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

static int
pullup(void *risset, struct fpnode_type *fpnode_data,
       struct fpnode_type *fpnode_drop)
{
    int status = 0;
    byte *alloc_base = fpnode_data->f.node;
    byte *slip = alloc_base;
    unsigned plan = fpplan(fpnode_data);
    unsigned length = 0, size;
    const byte *prefix = NULL;

    switch (plan & NODE_MASK) {
    case A_NODE:
        hold_note(length, slip);
        slip += *slip;
        prefix = slip;
        slip += length;
        /* fall through */

    case A_ZERO: {
        unsigned old_count, new_count, new_size;
        unsigned old_keys_bytes, new_keys_bytes;
        struct fpnode_type *old_children, *new_children;
        unsigned drop_idx, rem, bulk_len;

        size = Effect(plan);
        rem = size & 3u;
        bulk_len = (size & ~3u) + 1u;
        old_count = rem + bulk_len; /* == size + 1 */
        old_keys_bytes = (old_count + INTEGRAL_Q_M) & ~INTEGRAL_Q_M;
        old_children = (struct fpnode_type *) (slip + old_keys_bytes);
        drop_idx = (unsigned) (fpnode_drop - old_children);

        if (old_count == 2u) {
            /* Only 1 child remains: merge [A_prefix | surv_byte] into survivor */
            unsigned surv_idx = (drop_idx == 2u) ? 3u : 2u;
            byte surv_byte = slip[surv_idx];
            byte merged_prefix[length + 1u];

            if (length) {
                memcpy(merged_prefix, prefix, length);
            }
            merged_prefix[length] = surv_byte;

            if (prepend(risset, &old_children[surv_idx],
                        merged_prefix, length + 1u) == 0) {
                struct fpnode_type survivor = old_children[surv_idx];
                if (risset(risset)->link_m.free(risset(risset)->link_m.data,
                                                 alloc_base)) {
                    return FREE_ERROR;
                }
                *fpnode_data = survivor;
                return 0;
            }
        }

        /* Fast path: deleted item is in the small buffer (`drop_idx < 3`) */
        if (drop_idx < 3u) {
            unsigned buf_start = 3u - rem;
            unsigned shift = drop_idx - buf_start;

            if (shift > 0) {
                memmove(slip + buf_start + 1u, slip + buf_start, shift);
                memmove(old_children + buf_start + 1u,
                        old_children + buf_start,
                        shift * sizeof(struct fpnode_type));
            }
            fpplan(fpnode_data) = plan - (1u << SIZE_SIGN);
            return 0;
        }

        /* Slow path (`drop_idx >= 3`, item deleted from `bulk`):
         * 2-way sorted merge of `buff` (`rem` items) and `bulk \ {drop_idx}` (`bulk_len - 1` items) */
        /* Compact remaining `new_count = old_count - 1` keys and children in place */
        new_count = old_count - 1u;
        new_size = new_count - 1u;
        new_keys_bytes = (new_count + INTEGRAL_Q_M) & ~INTEGRAL_Q_M;
        new_children = (struct fpnode_type *) (slip + new_keys_bytes);

        {
            unsigned b_i = 3u - rem;
            unsigned b_end = 3u;
            unsigned m_i = 3u;
            unsigned m_end = 3u + bulk_len;
            unsigned new_start = 3u - (new_size & 3u);
            byte merged_keys[256];
            struct fpnode_type merged_kids[256];
            unsigned out_k = 0;

            while (b_i < b_end && m_i < m_end) {
                if (m_i == drop_idx) {
                    m_i++;
                    continue;
                }
                if (slip[b_i] < slip[m_i]) {
                    merged_keys[out_k] = slip[b_i];
                    merged_kids[out_k] = old_children[b_i];
                    b_i++;
                } else {
                    merged_keys[out_k] = slip[m_i];
                    merged_kids[out_k] = old_children[m_i];
                    m_i++;
                }
                out_k++;
            }
            while (b_i < b_end) {
                merged_keys[out_k] = slip[b_i];
                merged_kids[out_k] = old_children[b_i];
                b_i++;
                out_k++;
            }
            while (m_i < m_end) {
                if (m_i != drop_idx) {
                    merged_keys[out_k] = slip[m_i];
                    merged_kids[out_k] = old_children[m_i];
                    out_k++;
                }
                m_i++;
            }

            memcpy(slip + new_start, merged_keys, new_count);
            memmove(new_children + new_start, merged_kids,
                    new_count * sizeof(struct fpnode_type));
        }

        fpplan(fpnode_data) = plan - (1u << SIZE_SIGN);

        /* Shrink allocation if key-table alignment boundary stepped down */
        if (new_keys_bytes < old_keys_bytes) {
            unsigned header_bytes = (unsigned) (slip - alloc_base);
            unsigned total_alloc = header_bytes + new_keys_bytes +
                ((3u - (new_size & 3u)) + new_count) *
                sizeof(struct fpnode_type);
            void *ptr = alloc_base;

            if (risset(risset)->link_m.mode(risset(risset)->link_m.data,
                                             &ptr, total_alloc) == 0) {
                fpnode_data->f.node = ptr;
            }
        }
        break;
    }

/*
 * Inside `pullup` switch (plan & NODE_MASK):
 */
#if __J_ON__
    case J_NODE:
        hold_note(length, slip);
        slip += *slip;
        prefix = slip;
        slip += length;
        /* fall through */

    case J_ZERO: {
        byte *bmap = slip + J_LEAD;
        uint64_t *words = (uint64_t *) bmap;
        struct fpnode_type *children = (struct fpnode_type *) (bmap + 32);
        unsigned rem, bulk_count, old_count, drop_idx;

        size = Effect(plan);
        rem = size & 3u;
        /* Total elements = size + 1; bulk_count = (size + 1) - rem */
        bulk_count = (size + 1u) - rem;
        old_count = size + 1u;
        drop_idx = (unsigned) (fpnode_drop - children);

        if (old_count == 2u) {
            /* Dropped from 2 children to 1: find sole survivor and prepend */
            unsigned surv_idx = 0;
            byte surv_byte = 0;
            byte merged_prefix[length + 1u];

            if (rem == 2u) {
                /* Both keys were in buffer slots 1 and 2 */
                surv_idx = (drop_idx == 1u) ? 2u : 1u;
                surv_byte = bmap[-(int) (3u - surv_idx)];
            } else if (rem == 1u) {
                /* One key in buffer slot 2, one key in bitmap slot 3 */
                if (drop_idx == 2u) {
                    surv_idx = 3u;
                    surv_byte = j_zero_byte_for_bitmap_slot(bmap, 3u);
                } else {
                    surv_idx = 2u;
                    surv_byte = bmap[-1];
                }
            } else {
                /* Both keys were in bitmap slots 3 and 4 */
                surv_idx = (drop_idx == 3u) ? 4u : 3u;
                surv_byte = j_zero_byte_for_bitmap_slot(bmap, surv_idx);
            }

            if (length) {
                memcpy(merged_prefix, prefix, length);
            }
            merged_prefix[length] = surv_byte;

            if (prepend(risset, &children[surv_idx],
                        merged_prefix, length + 1u) == 0) {
                struct fpnode_type survivor = children[surv_idx];
                if (risset(risset)->link_m.free(risset(risset)->link_m.data,
                                                 alloc_base)) {
                    return FREE_ERROR;
                }
                *fpnode_data = survivor;
                return 0;
            }
        }

        if (drop_idx < 3u) {
            /* Deleted item is in the 3-slot buffer (`bmap[-rem .. -1]`) */
            unsigned buf_start = 3u - rem;
            unsigned shift = drop_idx - buf_start;

            if (shift > 0) {
                memmove(bmap - (int) rem + 1, bmap - (int) rem, shift);
                memmove(children + buf_start + 1u,
                        children + buf_start,
                        shift * sizeof(struct fpnode_type));
            }

            fpplan(fpnode_data) = plan - (1u << SIZE_SIGN);
        } else {
            /* Deleted item is in the 4n+1 bitmap-indexed bulk (`drop_idx >= 3`) */
            byte c = j_zero_byte_for_bitmap_slot(bmap, drop_idx);
            j_zero_bmap_bit(bmap, c, -1);

            if (rem > 0) {
                /* Case A: pull last item from `buff` (`bmap[-1]`, `children[2]`) into `bulk` */
                byte pull_b = bmap[-1];
                struct fpnode_type pull_child = children[2];
                unsigned new_rem = rem - 1u;
                unsigned ins_idx;

                if (new_rem > 0) {
                    memmove(bmap - (int) rem + 1, bmap - (int) rem, new_rem);
                    memmove(children + 3u - new_rem,
                            children + 3u - rem,
                            new_rem * sizeof(struct fpnode_type));
                }

                j_zero_bmap_bit(bmap, pull_b, +1);
                ins_idx = j_zero_slot_for_byte(bmap, pull_b);

                if (ins_idx < drop_idx) {
                    memmove(children + ins_idx + 1u,
                            children + ins_idx,
                            (drop_idx - ins_idx) * sizeof(struct fpnode_type));
                } else if (ins_idx > drop_idx) {
                    memmove(children + drop_idx,
                            children + drop_idx + 1u,
                            (ins_idx - drop_idx) * sizeof(struct fpnode_type));
                }
                children[ins_idx] = pull_child;

                fpplan(fpnode_data) = plan - (1u << SIZE_SIGN);
            } else {
                /* Case B (`rem == 0`): compact `bulk` to 4n, eject last 3 items to `buff` */
                unsigned new_bulk = bulk_count - 4u; /* 4(n - 1) + 1 */
                unsigned tail = (3u + bulk_count) - (drop_idx + 1u);
                int k;

                if (tail > 0) {
                    memmove(children + drop_idx,
                            children + drop_idx + 1u,
                            tail * sizeof(struct fpnode_type));
                }

                /* Eject the 3 largest remaining bits in `bmap` into `bmap[-3 .. -1]` */
                for (k = -1; k >= -3; k--) {
                    int w;
                    for (w = 3; w >= 0; w--) {
                        if (words[w] != 0) {
                            unsigned bit = 63u - (unsigned) __builtin_clzll(words[w]);
                            byte eb = (byte) ((w << 6) | bit);
                            bmap[k] = eb;
                            j_zero_bmap_bit(bmap, eb, -1);
                            break;
                        }
                    }
                }

                memmove(children,
                        children + 3u + new_bulk,
                        3u * sizeof(struct fpnode_type));

                fpplan(fpnode_data) = plan - (1u << SIZE_SIGN);

                {
                    unsigned header_bytes = (unsigned) ((byte *) children - alloc_base);
                    unsigned total_alloc = header_bytes +
                        (3u + new_bulk) * sizeof(struct fpnode_type);
                    void *ptr = alloc_base;

                    if (risset(risset)->link_m.mode(risset(risset)->link_m.data,
                                                     &ptr, total_alloc) == 0) {
                        fpnode_data->f.node = ptr;
                    }
                }
            }
        }
        break;
    }
#endif /* __J_ON__ */

    case L_NODE:
        hold_note(length, slip);
        slip += *slip;
        prefix = slip;
        slip += length;
        /* fall through */

    case L_ZERO: {
        unsigned lower = plan >> LOWER_HIGH & (255u & ~BLOCK_MASK);
        unsigned upper = plan >> UPPER_HIGH & ~BLOCK_MASK;
        struct fpnode_type *children = (struct fpnode_type *) slip;
        unsigned span = upper - lower;

        size = Effect(plan);
        fpnode_drop->e.base = NULL;

        if (size == 1u) {
            /* Dropped from 2 children down to 1: find sole survivor and prepend */
            unsigned i;
            for (i = 0; i < span; i++) {
                if (children[i].e.base != NULL) {
                    byte merged_prefix[length + 1u];
                    if (length) {
                        memcpy(merged_prefix, prefix, length);
                    }
                    merged_prefix[length] = (byte) (lower + i);

                    if (prepend(risset, &children[i],
                                merged_prefix, length + 1u) == 0) {
                        struct fpnode_type survivor = children[i];
                        if (risset(risset)->link_m.free(risset(risset)->link_m.data,
                                                         alloc_base)) {
                            return FREE_ERROR;
                        }
                        *fpnode_data = survivor;
                        return 0;
                    }
                    break;
                }
            }
        }

        fpplan(fpnode_data) = plan - (1u << SIZE_SIGN);
        break;
    }

#if __R_ON__
    case R_NODE:
        hold_note(length, slip);
        slip += *slip;
        prefix = slip;
        slip += length;
        /* fall through */

    case R_ZERO: {
        unsigned old_count, new_count;
        unsigned old_keys_bytes, new_keys_bytes;
        struct fpnode_type *old_children, *new_children;
        unsigned drop_idx;

        size = Effect(plan);
        old_count = size + 1u;
        old_keys_bytes = (old_count + INTEGRAL_Q_M) & ~INTEGRAL_Q_M;
        old_children = (struct fpnode_type *) (slip + old_keys_bytes);
        drop_idx = (unsigned) (fpnode_drop - old_children);

        if (old_count == 2u) {
            /* Dropped from 2 ranges to 1 survivor */
            unsigned surv_idx = 1u - drop_idx;
            int is_single = !r_zero_range_consumes_byte(&slip[surv_idx],
                                                        size - surv_idx,
                                                        &old_children[surv_idx]);
            unsigned prep_len = length + (is_single ? 1u : 0u);
            byte merged_prefix[length + 1u];

            if (length) {
                memcpy(merged_prefix, prefix, length);
            }
            if (is_single) {
                merged_prefix[length] = slip[surv_idx];
            }

            if (prep_len == 0u ||
                prepend(risset, &old_children[surv_idx],
                        merged_prefix, prep_len) == 0) {
                struct fpnode_type survivor = old_children[surv_idx];
                if (risset(risset)->link_m.free(risset(risset)->link_m.data,
                                                 alloc_base)) {
                    return FREE_ERROR;
                }
                *fpnode_data = survivor;
                return 0;
            }
        } else if (drop_idx > 0u) {
            /* Check if slot (drop_idx - 1) transitions from single-byte to multi-byte */
            unsigned prev = drop_idx - 1u;
            int was_single = !r_zero_range_consumes_byte(&slip[prev],
                                                         size - prev,
                                                         &old_children[prev]);
            if (was_single) {
                unsigned cplan = fpplan(&old_children[prev]);
                int child_is_range_type =
                    (((cplan & 2u) << (cplan >> TYPE_BITS & 31u)) & SUB_ZERO) == 0;
                if (child_is_range_type) {
//this should have been prepend1, not prepend.  and what if this child is a C?
issue();
                    status = prepend(risset, &old_children[prev],
                                     &slip[prev], 1u);
                    if (status) {
                        return status;
                    }
                }
            }
        }

        /* Compact `slip` and `old_children` by removing `drop_idx` */
        new_count = old_count - 1u;
        new_keys_bytes = (new_count + INTEGRAL_Q_M) & ~INTEGRAL_Q_M;
        new_children = (struct fpnode_type *) (slip + new_keys_bytes);

        {
            unsigned tail = old_count - 1u - drop_idx;
            if (tail > 0u) {
                memmove(slip + drop_idx, slip + drop_idx + 1u, tail);
                memmove(old_children + drop_idx,
                        old_children + drop_idx + 1u,
                        tail * sizeof(struct fpnode_type));
            }
            if (new_children != old_children) {
                memmove(new_children, old_children,
                        new_count * sizeof(struct fpnode_type));
            }
        }

        fpplan(fpnode_data) = plan - (1u << SIZE_SIGN);

        if (new_keys_bytes < old_keys_bytes) {
            unsigned header_bytes = (unsigned) (slip - alloc_base);
            unsigned total_alloc = header_bytes + new_keys_bytes +
                new_count * sizeof(struct fpnode_type);
            void *ptr = alloc_base;

            if (risset(risset)->link_m.mode(risset(risset)->link_m.data,
                                             &ptr, total_alloc) == 0) {
                fpnode_data->f.node = ptr;
            }
        }
        break;
    }
#endif /* __R_ON__ */

    default:
        break;
    }

    return status;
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
 * Helper: encode `count` (>= 3, <= 32) strictly descending 16-bit keys `keys[0..count-1]`
 * into a reverse-delta Elias-Fano chunk starting at `dst` (`[e, fuse, max_lo, rout(8B), low_bits...]`).
 * Returns the exact number of bytes written.
 */
static unsigned
c_zero_encode_ef_chunk(byte *dst, const uint16_t *keys, unsigned count)
{
    uint16_t max_k = keys[0];
    uint16_t min_k = keys[count - 1];
    unsigned span = (unsigned) (max_k - min_k);
    unsigned rail = 0;
    unsigned over = count; /* `over` stored as `(over - 2)` across 5 bits */
    unsigned over_enc = over - 2u;
    unsigned long rout = 0;
    unsigned bit_pos = 9u;
    unsigned trip, total_bits, byte_len, i;
    byte *p = dst + 2;

    /* Choose smallest `rail` (0..15) so high_delta = (max_k - k) >> rail stays compact */
    while (rail < 15u && (span >> rail) >= over) {
        rail++;
    }

    dst[0] = (byte) (max_k >> 8);
    dst[1] = (byte) (((over_enc & 15u) << 4) | (rail & 15u));
    p[0] = (byte) (max_k & 0xFFu);

    /* Bit 0 of `rout` holds bit 4 of `over_enc` */
    if (over_enc & 16u) {
        rout |= 1ul;
    }

    /* Zero-initialize `rout` (8 bytes at p+1) and low-bits area */
    trip = (span >> rail) + over;
    total_bits = 8u + 7u + 1u + trip + rail * over;
    byte_len = 2u + (total_bits >> 3);
    memset(p + 1, 0, byte_len - 2u);

    /* Encode `over - 1` deltas (`keys[1 .. count - 1]`) */
    {
        unsigned prev_high = 0;
        unsigned r_bit = 1u;
        unsigned fail = (1u << rail) - 1u;

        for (i = 1; i < count; i++) {
            unsigned delta = (unsigned) (max_k - keys[i]);
            unsigned high = delta >> rail;
            unsigned low = delta & fail;

            /* Advance `high - prev_high` zero bits in `rout`, then set a `1` bit */
            r_bit += (high - prev_high);
            rout |= (1ul << r_bit);
            r_bit++;
            prev_high = high;

            /* Pack `rail` low bits starting at `bit_pos` relative to `p` */
            if (rail > 0) {
                unsigned byte_off = bit_pos >> 3;
                unsigned bit_off = bit_pos & 7u;
                unsigned cur;
                memcpy(&cur, p + byte_off, sizeof(unsigned));
                cur |= (low << bit_off);
                memcpy(p + byte_off, &cur, sizeof(unsigned));
                bit_pos += rail;
            }
        }
    }

    memcpy(p + 1, &rout, sizeof(unsigned long));
    return byte_len;
}

/*
 * Delete 2-byte key `r` from C_ZERO `fpnode_data`.
 * Sets `*did_pullup = 1` if the node emptied and triggered `pullup`.
 */
static int
c_zero_drop(void *risset, struct fpnode_type *fpnode_data,
            struct fpnode_type *parent, const byte *r, int *did_pullup)
{
    byte *base = fpnode_data->f.node;
    unsigned plan = fpplan(fpnode_data);
    unsigned stream_size = (plan & SCOPE_MASK) >> SCOPE_SIGN;
    unsigned alloc_size = (*(unsigned *) base >> 16) & 16383u;
    byte *stream_start = base + GAUGE;
    byte *stream_end = stream_start + stream_size;
    byte *v = stream_start;
    unsigned c = r[0];
    uint16_t target = (uint16_t) ((c << 8) | r[1]);

    *did_pullup = 0;

    while (v != stream_end) {
        byte *chunk_start = v;
        unsigned e = *v++;
        unsigned fuse = *v;
        byte *p = v + 1;

        if (e < c) {
            v = (byte *) c_zero_skip_chunk(v);
            continue;
        }

        if ((fuse & 143u) == 143u) {
            switch (fuse) {
            case 143: { /* 3-byte singleton: [e, 143, lo] */
                uint16_t k = (uint16_t) ((e << 8) | p[0]);
                byte *after = chunk_start + 3;
                size_t tail = (size_t) (stream_end - after);

                if (k != target) {
                    return MISS_CLASS;
                }
                if (tail) {
                    memmove(chunk_start, after, tail);
                }
                stream_size -= 3u;
                goto finalize_c_zero;
            }

            case 175: { /* 4-byte same-high doubleton: [e, 175, lo0, lo1] */
                uint16_t k0 = (uint16_t) ((e << 8) | p[0]);
                uint16_t k1 = (uint16_t) ((e << 8) | p[1]);
                byte surv_lo;
                byte *after = chunk_start + 4;
                size_t tail = (size_t) (stream_end - after);

                if (k0 == target) {
                    surv_lo = p[1];
                } else if (k1 == target) {
                    surv_lo = p[0];
                } else {
                    return MISS_CLASS;
                }

                chunk_start[0] = (byte) e;
                chunk_start[1] = 143u;
                chunk_start[2] = surv_lo;
                if (tail) {
                    memmove(chunk_start + 3, after, tail);
                }
                stream_size -= 1u;
                goto finalize_c_zero;
            }

            case 207: { /* 5-byte arbitrary doubleton: [e, 207, lo0, hi1, lo1] */
                uint16_t k0 = (uint16_t) ((e << 8) | p[0]);
                uint16_t k1 = (uint16_t) ((p[1] << 8) | p[2]);
                byte surv_hi, surv_lo;
                byte *after = chunk_start + 5;
                size_t tail = (size_t) (stream_end - after);

                if (k0 == target) {
                    surv_hi = p[1];
                    surv_lo = p[2];
                } else if (k1 == target) {
                    surv_hi = (byte) e;
                    surv_lo = p[0];
                } else {
                    return MISS_CLASS;
                }

                chunk_start[0] = surv_hi;
                chunk_start[1] = 143u;
                chunk_start[2] = surv_lo;
                if (tail) {
                    memmove(chunk_start + 3, after, tail);
                }
                stream_size -= 2u;
                goto finalize_c_zero;
            }

            case 239: { /* 34-byte bitmap chunk: [e, 239, 32B bitmap] */
                unsigned *words = (unsigned *) p;
                unsigned lo = r[1];
                unsigned w = lo >> 5;
                unsigned bit = 1u << (lo & 31u);
                unsigned pop = 0;
                unsigned i;

                if (e != c || (words[w] & bit) == 0) {
                    return MISS_CLASS;
                }

                words[w] &= ~bit;
                for (i = 0; i < 8u; i++) {
                    pop += (unsigned) __builtin_popcount(words[i]);
                }

                if (pop > 2u) {
                    /* Keep as 239 bitmap chunk; stream_size unchanged */
                    return 0;
                }

                /* Pop dropped to 2 -> demote 34-byte bitmap chunk to 4-byte 175 doubleton */
                {
                    byte los[2];
                    unsigned idx = 0;
                    byte *after = chunk_start + 34;
                    size_t tail = (size_t) (stream_end - after);

                    for (i = 0; i < 8u && idx < 2u; i++) {
                        unsigned mask = words[i];
                        while (mask && idx < 2u) {
                            los[idx++] = (byte) ((i << 5) | (unsigned) __builtin_ctz(mask));
                            mask &= mask - 1u;
                        }
                    }

                    chunk_start[0] = (byte) e;
                    chunk_start[1] = 175u;
                    chunk_start[2] = los[0];
                    chunk_start[3] = los[1];
                    if (tail) {
                        memmove(chunk_start + 4, after, tail);
                    }
                    stream_size -= 30u;
                    goto finalize_c_zero;
                }
            }
            }
        } else {
            /* Reverse-delta Elias-Fano chunk (`over` in 2..33) */
            byte *after = (byte *) c_zero_skip_chunk(v);
            unsigned old_chunk_len = (unsigned) (after - chunk_start);
            size_t tail = (size_t) (stream_end - after);
            unsigned max_key = (e << 8) | p[0];
            unsigned long rout = *(const unsigned long *) (p + 1);
            unsigned over = (fuse >> 4) | (((unsigned) rout & 1u) << 4);
            unsigned rail = fuse & 15u;
            unsigned fail = (1u << rail) - 1u;
            uint16_t keys[34];
            unsigned new_count = 0;
            int found = 0;

            over += 2u;

            /* Decode all `over` keys in descending order, filtering out `target` */
            if ((uint16_t) max_key == target) {
                found = 1;
            } else {
                keys[new_count++] = (uint16_t) max_key;
            }

            {
                unsigned trip, bit_pos = 9u, high_delta = 0, idx;
                l2_2_jfs(trip, rout | 1ul, over);
                (void) trip;
                rout >>= 1;

                for (idx = 0; idx < over - 1u; ) {
                    if (rout & 1ul) {
                        unsigned low_bits = (*(const unsigned *) (p + (bit_pos >> 3)) >> (bit_pos & 7u)) & fail;
                        unsigned delta = (high_delta << rail) | low_bits;
                        uint16_t k = (uint16_t) (max_key - delta);

                        if (k == target) {
                            found = 1;
                        } else {
                            keys[new_count++] = k;
                        }
                        bit_pos += rail;
                        idx++;
                    } else {
                        high_delta++;
                    }
                    rout >>= 1;
                }
            }

            if (!found) {
                return MISS_CLASS;
            }

            if (new_count == 2u) {
                /* Demote EF chunk to 5-byte 207 doubleton (`keys[0] > keys[1]`) */
                chunk_start[0] = (byte) (keys[0] >> 8);
                chunk_start[1] = 207u;
                chunk_start[2] = (byte) (keys[0] & 0xFFu);
                chunk_start[3] = (byte) (keys[1] >> 8);
                chunk_start[4] = (byte) (keys[1] & 0xFFu);
                if (tail) {
                    memmove(chunk_start + 5, after, tail);
                }
                stream_size -= (old_chunk_len - 5u);
            } else {
                /* Re-encode remaining `new_count >= 3` keys as a compact EF chunk */
                unsigned new_chunk_len = c_zero_encode_ef_chunk(chunk_start,
                                                                keys, new_count);
                if (tail && new_chunk_len != old_chunk_len) {
                    memmove(chunk_start + new_chunk_len, after, tail);
                }
                stream_size -= (old_chunk_len - new_chunk_len);
            }
            goto finalize_c_zero;
        }
    }

    return MISS_CLASS;

  finalize_c_zero:
    if (stream_size == 0) {
        if (risset(risset)->link_m.free(risset(risset)->link_m.data, base)) {
            return FREE_ERROR;
        }
        fpnode_data->e.base = NULL;
        if (parent != NULL) {
            *did_pullup = 1;
            return pullup(risset, parent, fpnode_data);
        }
        return 0;
    }

    /* Single singleton chunk left (1 key total) -> demote to inline `default:` leaf */
    if (stream_size == 3u && stream_start[1] == 143u) {
        byte hi = stream_start[0];
        byte lo = stream_start[2];

        if (risset(risset)->link_m.free(risset(risset)->link_m.data, base)) {
            return FREE_ERROR;
        }

        fpnode_data->e.x.make[0] = hi;
        fpnode_data->e.x.make[1] = lo;
        fpplan(fpnode_data) = (1u << 2) | 1u;
        return 0;
    }

    /* Update recorded coded stream size (`SCOPE_MASK`) */
    plan = (plan & ~SCOPE_MASK) | (stream_size << SCOPE_SIGN);
    fpplan(fpnode_data) = plan;

    /* Shrink allocation if needed size dropped below half of recorded allocated size */
    {
        unsigned needed_alloc = GAUGE + stream_size + DRAFT;
        if (needed_alloc < alloc_size / 2u) {// see about this " / 2"
            void *ptr = fpnode_data->f.node;
            if (risset(risset)->link_m.mode(risset(risset)->link_m.data,
                                             &ptr, needed_alloc) == 0) {
                unsigned hdr_word = *(unsigned *) ptr;
                hdr_word = (hdr_word & ~(16383u << 16)) | (needed_alloc << 16);
                *(unsigned *) ptr = hdr_word;
                fpnode_data->f.node = ptr;
            }
        }
    }

// need to do smth about the C_MAP.
issue();
    return 0;
}

/*
 * Helper: demote a K_NODE that has dropped to a single remaining key `sole_key`
 * of length `total_l` into an inline or heap `default:` leaf, freeing `base`.
 */
static int
k_node_demote_to_leaf(void *risset, struct fpnode_type *fpnode_data,
                      byte *base, const byte *sole_key, unsigned total_l)
{
    if (total_l < PACKED_HATCH_P1) {
        byte buf[sizeof(struct fpnode_type)];
        memcpy(buf, sole_key, total_l);

        if (risset(risset)->link_m.free(risset(risset)->link_m.data, base)) {
            return FREE_ERROR;
        }

        memcpy(fpnode_data->e.x.make, buf, total_l);
        fpplan(fpnode_data) = (1u << 2) | 1u;
#if __K_MAP__
        fpxmap(fpnode_data) = 0;
#endif
        return 0;
    } else {
        void *leaf_ptr = NULL;

        if (risset(risset)->link_m.link(risset(risset)->link_m.data,
                                         &leaf_ptr, total_l)) {
            return LINK_ERROR;
        }

        memcpy(leaf_ptr, sole_key, total_l);

        if (risset(risset)->link_m.free(risset(risset)->link_m.data, base)) {
            risset(risset)->link_m.free(risset(risset)->link_m.data, leaf_ptr);
            return FREE_ERROR;
        }

        fpnode_data->e.base = (byte *) leaf_ptr;
#if __K_MAP__
        fpxmap(fpnode_data) = 0;
#endif
        return 0;
    }
}

/*
 * Delete key `v` (of length `total_l` > 1) from K_NODE `fpnode_data`.
 */
static int
k_node_drop(void *risset, struct fpnode_type *fpnode_data,
            const byte *v, unsigned total_l)
{
    byte *base = fpnode_data->f.node;
    unsigned plan = fpplan(fpnode_data);
    unsigned stream_size = (plan & SCOPE_MASK) >> SCOPE_SIGN;
    unsigned alloc_size = (plan & PHASE_MASK) >> PHASE_SIGN;
    byte *stream_end = base + stream_size;
    byte *r = base;
    unsigned l = total_l;
//some dynamic array here:
    struct k_drop_step path[total_l];
    unsigned depth = 0;
    byte *parent_span = NULL;

    /* 1. Locate `v` while recording ancestor subnodes */
    while (1) {
        byte *hdr = r++;
        unsigned c = *hdr;

        path[depth].hdr = hdr;
        path[depth].span_ptr = parent_span;
        path[depth].rem_l = l;

        if (c & 1) {
            unsigned i = *r++;
            l -= i;
            for (; i && *r == *v; i--, r++, v++);
            if (i) {
                return MISS_CLASS;
            }
        }

        if (c & 2) {
            /* Terminal bucket: `count` sorted suffixes of width `l` */
            unsigned count = c >> LEFT;
            unsigned idx;
            byte *entry = r;

            for (idx = 0; idx < count; idx++, entry += l) {
//look at 1st byte only:
                int diff = memcmp(v, entry, l);
                if (diff == 0) {
                    break;
                }
                if (diff < 0) {
                    return MISS_CLASS;
                }
            }
            if (idx == count) {
                return MISS_CLASS;
            }

//don't think is '> 2' -- check
            if (count > 2) {
                /* Remove `entry` of width `l` in place */
                byte *after = entry + l;
                size_t tail = (size_t) (stream_end - after);
                if (tail) {
                    memmove(entry, after, tail);
                }
                *hdr -= (byte) (1u << LEFT);
                stream_size -= l;
                for (unsigned d = 0; d <= depth; d++) {
                    if (path[d].span_ptr) {
                        *path[d].span_ptr -= (byte) l;
                    }
                }
                goto finalize_k_stream;
            }

            /* `count == 2`: 1 surviving entry in this terminal bucket */
            {
                const byte *surv = (idx == 0) ? (r + l) : r;
                unsigned rem_l = path[depth].rem_l;
                unsigned pref_len = (c & 1) ? hdr[1] : 0;

                if (depth == 0) {
                    /* Entire K_NODE drops to 1 key -> demote to `default:` leaf */
                    byte sole_key[total_l];
                    if (pref_len) {
                        memcpy(sole_key, hdr + 2, pref_len);
                    }
                    memcpy(sole_key + pref_len, surv, l);
                    return k_node_demote_to_leaf(risset, fpnode_data, base,
                                                 sole_key, total_l);
                } else {
                    /* Collapse subnode into raw `rem_l`-byte singleton leaf inside parent branch */
                    byte *after = r + 2 * l;
                    size_t tail = (size_t) (stream_end - after);
                    unsigned old_sub_bytes = (unsigned) (after - hdr);
                    unsigned saved = old_sub_bytes - rem_l;
                    byte leaf_buf[rem_l];

                    if (pref_len) {
                        memcpy(leaf_buf, hdr + 2, pref_len);
                    }
                    memcpy(leaf_buf + pref_len, surv, l);

                    memcpy(hdr, leaf_buf, rem_l);
                    if (tail) {
                        memmove(hdr + rem_l, after, tail);
                    }

                    *path[depth].span_ptr = (byte) rem_l;
                    stream_size -= saved;
                    for (unsigned d = 0; d < depth; d++) {
                        if (path[d].span_ptr) {
                            *path[d].span_ptr -= (byte) saved;
                        }
                    }
                    goto finalize_k_stream;
                }
            }
        }

        /* Internal branching subnode: `count` sorted branches */
        {
            unsigned count = c >> LEFT;
            unsigned e = *v++;
            unsigned idx;

            l--;
            for (idx = 0; idx < count; idx++) {
                byte b = r[0];
                unsigned span = r[1];

                if (b < e) {
                    r += 2 + span;
                    continue;
                }
                if (b > e) {
                    return MISS_CLASS;
                }

                /* Found matching branch `b == e` */
                if (span == l) {
                    /* Branch points directly to a singleton leaf of length `l` */
                    if (memcmp(v, r + 2, l) != 0) {
                        return MISS_CLASS;
                    }

                    if (count > 2) {
                        /* Remove this branch (`2 + l` bytes) in place */
                        unsigned removed = 2u + l;
                        byte *after = r + removed;
                        size_t tail = (size_t) (stream_end - after);
                        if (tail) {
                            memmove(r, after, tail);
                        }
                        *hdr -= (byte) (1u << LEFT);
                        stream_size -= removed;
                        for (unsigned d = 0; d <= depth; d++) {
                            if (path[d].span_ptr) {
                                *path[d].span_ptr -= (byte) removed;
                            }
                        }
                        goto finalize_k_stream;
                    }

                    /* `count == 2`: 1 surviving branch in this internal subnode */
                    {
                        byte *first_br = hdr + ((c & 1) ? (2u + hdr[1]) : 1u);
                        byte *surv_br = (idx == 0) ? (r + 2u + l) : first_br;
                        byte surv_byte = surv_br[0];
                        unsigned surv_span = surv_br[1];
                        byte *surv_payload = surv_br + 2;
                        byte *sub_end = (idx == 0) ? (surv_payload + surv_span)
                                                   : (r + 2u + l);
                        size_t tail = (size_t) (stream_end - sub_end);
                        unsigned old_sub_bytes = (unsigned) (sub_end - hdr);
                        unsigned rem_l = path[depth].rem_l;
                        unsigned pref_len = (c & 1) ? hdr[1] : 0;

                        if (surv_span == l) {
                            /* Surviving branch is also a singleton leaf -> whole subnode becomes 1 key */
                            byte sole_buf[rem_l];
                            if (pref_len) {
                                memcpy(sole_buf, hdr + 2, pref_len);
                            }
                            sole_buf[pref_len] = surv_byte;
                            memcpy(sole_buf + pref_len + 1u, surv_payload, l);

                            if (depth == 0) {
                                return k_node_demote_to_leaf(risset, fpnode_data,
                                                             base, sole_buf, total_l);
                            }

                            memcpy(hdr, sole_buf, rem_l);
                            if (tail) {
                                memmove(hdr + rem_l, sub_end, tail);
                            }
                            *path[depth].span_ptr = (byte) rem_l;
                            unsigned saved = old_sub_bytes - rem_l;
                            stream_size -= saved;
                            for (unsigned d = 0; d < depth; d++) {
                                if (path[d].span_ptr) {
                                    *path[d].span_ptr -= (byte) saved;
                                }
                            }
                            goto finalize_k_stream;
                        } else {
                            /* Surviving branch is a child subnode: merge `(pref + surv_byte)` into its prefix */
                            byte child_c = surv_payload[0];
                            unsigned child_pref_len = (child_c & 1) ? surv_payload[1] : 0;
                            const byte *child_pref = (child_c & 1) ? (surv_payload + 2) : NULL;
                            const byte *child_body = surv_payload + ((child_c & 1) ? (2u + child_pref_len) : 1u);
                            unsigned child_body_len = surv_span - ((child_c & 1) ? (2u + child_pref_len) : 1u);
                            unsigned merged_pref_len = pref_len + 1u + child_pref_len;
                            unsigned new_sub_bytes = 2u + merged_pref_len + child_body_len;
                            byte merged_buf[new_sub_bytes];
                            byte *dst = merged_buf;

                            *dst++ = (byte) (child_c | 1u);
                            *dst++ = (byte) merged_pref_len;
                            if (pref_len) {
                                memcpy(dst, hdr + 2, pref_len);
                                dst += pref_len;
                            }
                            *dst++ = surv_byte;
                            if (child_pref_len) {
                                memcpy(dst, child_pref, child_pref_len);
                                dst += child_pref_len;
                            }
                            memcpy(dst, child_body, child_body_len);

                            memcpy(hdr, merged_buf, new_sub_bytes);
                            if (tail) {
                                memmove(hdr + new_sub_bytes, sub_end, tail);
                            }

                            unsigned saved = old_sub_bytes - new_sub_bytes;
                            stream_size -= saved;
                            for (unsigned d = 0; d <= depth; d++) {
                                if (path[d].span_ptr) {
                                    *path[d].span_ptr -= (byte) saved;
                                }
                            }
                            goto finalize_k_stream;
                        }
                    }
                }

                /* Descend into child serialized subnode */
                parent_span = &r[1];
                r += 2;
                depth++;
                break;
            }

            if (idx == count) {
                return MISS_CLASS;
            }
        }
    }

  finalize_k_stream:
#if __K_MAP__
//look at this, see if we can save the map:
    fpxmap(fpnode_data) = 0;
#endif
    /* Update recorded stream size (`SCOPE_MASK`) */
    plan = (plan & ~SCOPE_MASK) | (stream_size << SCOPE_SIGN);

    /* Shrink allocation if stream size dropped below half of allocated size */
    if (stream_size < alloc_size / 2u) {// something here, smth better than "/ 2"
        void *ptr = fpnode_data->f.node;
        if (risset(risset)->link_m.mode(risset(risset)->link_m.data,
                                         &ptr, stream_size) == 0) {
            fpnode_data->f.node = ptr;
            plan = (plan & ~PHASE_MASK) | (stream_size << PHASE_SIGN);
        }
    }

//need to consider more demotions: anything that fits inside an fpnode.

    fpplan(fpnode_data) = plan;
    return 0;
}

int
x1f4_drop_risset(void *risset, const byte *name)
{
    int status = 0;
    struct fpnode_type *fpnode_data, *parent = NULL;
    unsigned norm;

    norm = risset(risset)->link_a.fpdeck.link_v.size;

    fpnode_data = &risset(risset)->link_a.fpdeck.fpnode;
    while (1) {
	byte *slip;
	unsigned length, plan, size;

	slip = fpnode_data->f.node;

	plan = fpplan(fpnode_data);
	switch (plan & NODE_MASK) {
#if __C_ON__
        case C_ZERO: {
            int did_pullup = 0;
            status = c_zero_drop(risset, fpnode_data, parent, name, &did_pullup);
            (void) did_pullup;
            goto done;
        }
#endif /* __C_ON__ */

#if __F_ON__
        case F_NODE:
        case F_ZERO: {
            byte *alloc_base = slip;
            const byte *prefix = NULL;
            unsigned prefix_len = 0;
            unsigned *words;
            unsigned c, w, bit, pop, entry_len;

            if ((plan & NODE_MASK) == F_NODE) {
                hold_note(length, slip);//but yeah, indeed.  why is the prefix length recorded for F!?  it's norm - 1!
                slip += *slip;
                prefix = slip;
                prefix_len = length;

                norm -= length;//hmm
                for (; length && *name++ == *slip++; length--);
                if (length) {
                    status = MISS_CLASS;
                    goto done;
                }
            }

            c = (unsigned) *name;
            words = (unsigned *) slip;
            w = c >> 5;
            bit = 1u << (c & 31u);

            if ((words[w] & bit) == 0) {
                status = MISS_CLASS;
                goto done;
            }

            /* Clear bit `c`; `Effect(plan)` holds `old_pop - 1`, so `pop` is exact new popcount */
            words[w] &= ~bit;
//check here __F_SIZE__:
#if __F_SIZE__
#else
# error
#endif//
            pop = Effect(plan);
            entry_len = prefix_len + 1u;

            if (pop == 0) {
issue();//should not happen, remove branch.
                if (risset(risset)->link_m.free(risset(risset)->link_m.data,
                                                 alloc_base)) {
                    status = FREE_ERROR;
                    goto done;
                }
                fpnode_data->e.base = NULL;
                if (parent != NULL) {
                    status = pullup(risset, parent, fpnode_data);
                }
            } else if (entry_len * pop < PACKED_HATCH_P1) {
                /* Demote to inline `default:` leaf (`plan & 1 == 1`) */
                byte *dst = fpnode_data->e.x.make;
                unsigned i;

		if (prefix_len) {
		    for (i = 0; i < 8u; i++) {
			unsigned mask = words[i];
			while (mask) {
			    unsigned b = (unsigned) __builtin_ctz(mask);
                            memcpy(dst, prefix, prefix_len);
                            dst += prefix_len;
			    *dst++ = (byte) ((i << 5) | b);
			    mask &= mask - 1u;
			}
		    }
		} else {
		    for (i = 0; i < 8u; i++) {
			unsigned mask = words[i];
			while (mask) {
			    unsigned b = (unsigned) __builtin_ctz(mask);
			    *dst++ = (byte) ((i << 5) | b);
			    mask &= mask - 1u;
			}
		    }
		}

                if (risset(risset)->link_m.free(risset(risset)->link_m.data,
                                                 alloc_base)) {
                    status = FREE_ERROR;
                    goto done;
                }

                fpplan(fpnode_data) = (pop << 2) | 1u;
            } else if (pop == 1) {
                /* Singleton too long for inline leaf: allocate heap singleton (`plan & 1 == 0`) */
                void *leaf_ptr = NULL;
                byte *dst;
                unsigned i;

                if (risset(risset)->link_m.link(risset(risset)->link_m.data,
                                                 &leaf_ptr, entry_len)) {
                    /* Restore cleared bit so tree stays valid on allocation error */
                    words[w] |= bit;
                    status = LINK_ERROR;
                    goto done;
                }

                dst = (byte *) leaf_ptr;
                if (prefix_len) {
                    memcpy(dst, prefix, prefix_len);
                    dst += prefix_len;
                }

                for (i = 0; i < 8u; i++) {
                    if (words[i]) {
                        *dst = (byte) ((i << 5) | (unsigned) __builtin_ctz(words[i]));
                        break;
                    }
                }

                if (risset(risset)->link_m.free(risset(risset)->link_m.data,
                                                 alloc_base)) {
                    status = FREE_ERROR;
                    goto done;
                }

                fpnode_data->e.base = (byte *) leaf_ptr;
            } else {
                /* Remain F_NODE / F_ZERO and decrement `Effect(plan)` */
//not how it's done, used planfp:
                fpplan(fpnode_data) -= 1u << SIZE_SIGN;
            }

            goto done;
        }
#endif /* __F_ON__ */

        case S_NODE: {
            unsigned idx;
            int c = *name;

            slip = S_LINE(fpnode_data);
            length = Effect(plan);

            for (idx = 0; idx < length && (int) slip[idx] < c; idx++);
            if (idx < length && (int) slip[idx] == c) {
                /* `c` is already in the missing-bytes list -> key not present */
                status = MISS_CLASS;
                goto done;
            }

            if (length < MISSED_LINE) {
                /* Room inline: insert `c` into sorted missing-bytes array */
                unsigned tail = length - idx;
                if (tail) {
                    memmove(slip + idx + 1, slip + idx, tail);
                }
                slip[idx] = (byte) c;
                fpplan(fpnode_data) += 1u << SIZE_SIGN;
                goto done;
            }

#if __F_ON__
            /* Overflow (MISSED_LINE full): convert S_NODE -> F_ZERO 256-bit bitmap */
            {
                void *bmap_ptr;
                unsigned *words;
                unsigned i;

                if (risset(risset)->link_m.link(risset(risset)->link_m.data,
                                                 &bmap_ptr, 32)) {
                    status = LINK_ERROR;
                    goto done;
                }

                memset(bmap_ptr, 0xFF, 32);
                words = (unsigned *) bmap_ptr;

                for (i = 0; i < MISSED_LINE; i++) {
                    unsigned m = slip[i];
                    words[m >> 5] &= ~(1u << (m & 31u));
                }
                words[(unsigned) c >> 5] &= ~(1u << ((unsigned) c & 31u));

                fpnode_data->f.node = bmap_ptr;
                fpplan(fpnode_data) = F_ZERO;
            }
#endif /* __F_ON__ */
            goto done;
        }

#if __K_ON__
        case K_NODE:
            status = k_node_drop(risset, fpnode_data, name, norm);
            goto done;
#endif /* __K_ON__ */

	default:
	    if (plan & 1) {
                /* Inline sorted bucket of `j` suffixes at `e.x.make` */
                unsigned j = plan >> 2 & 31;
                unsigned idx;

                slip = fpnode_data->e.x.make;

                for (idx = 0; idx < j; idx++, slip += norm) {
                    int diff = memcmp(name, slip, norm);
                    if (diff == 0) {
                        break;
                    }
                    if (diff < 0) {
                        status = MISS_CLASS;
                        goto done;
                    }
                }
                if (idx == j) {
                    status = MISS_CLASS;
                    goto done;
                }

                if (j > 1) {
                    /* Compact remaining inline entries; no underflow */
                    unsigned tail = (j - 1 - idx) * norm;
                    if (tail) {
                        memmove(slip, slip + norm, tail);
                    }
                    fpnode_data->e.x.take -= 4;
                    goto done;
                }

                /* Last inline key removed: mark node empty */
                fpnode_data->e.base = NULL;
                if (parent != NULL) {
                    status = pullup(risset, parent, fpnode_data);
                }
	    } else {
                /* Heap-allocated `norm`-byte singleton at `e.base` (or empty root) */
                slip = fpnode_data->e.base;
                if (slip == NULL || memcmp(name, slip, norm) != 0) {
                    status = MISS_CLASS;
                    goto done;
                }

                if (risset(risset)->link_m.free(risset(risset)->link_m.data, slip)) {
                    status = FREE_ERROR;
                    goto done;
                }

                fpnode_data->e.base = NULL;
                if (parent != NULL) {
                    status = pullup(risset, parent, fpnode_data);
                }
	    }

	    goto done;
	}
    }

  done:
    return status;
}
