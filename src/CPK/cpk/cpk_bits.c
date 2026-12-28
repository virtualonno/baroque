#include "saturn/cpk.h"

/* Single-bit masks for longword and byte bitstreams. */
const Uint32 g_cpk_bit_tbl[32] = {
    1UL << 0, 1UL << 1, 1UL << 2, 1UL << 3,
    1UL << 4, 1UL << 5, 1UL << 6, 1UL << 7,
    1UL << 8, 1UL << 9, 1UL << 10, 1UL << 11,
    1UL << 12, 1UL << 13, 1UL << 14, 1UL << 15,
    1UL << 16, 1UL << 17, 1UL << 18, 1UL << 19,
    1UL << 20, 1UL << 21, 1UL << 22, 1UL << 23,
    1UL << 24, 1UL << 25, 1UL << 26, 1UL << 27,
    1UL << 28, 1UL << 29, 1UL << 30, 1UL << 31
};

const Uint8 g_cpk_byte_masks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };

void cpk_fill_u16(Uint8 *dst, Sint32 val, Sint32 cnt)
{
    Uint16 *end = (Uint16 *)dst + cnt;

    while (--cnt >= 0) {
        *--end = val;
    }
}
