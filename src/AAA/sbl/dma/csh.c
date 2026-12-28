#include "saturn/csh.h"

/* Invalidate the 64 tags in each way with the cache disabled. */
void CSH_InitMode(Uint16 mode)
{
    Uint32 way, line;
    CshReg *tag;

    SH2_CCR &= ~CSH_ENABLE;
    for (way = 0; way < 4; way++) {
        SH2_CCR = (SH2_CCR & ~CSH_WAY_MASK) | (way << 6);
        tag = (CshReg *)CSH_ADDRESS_ARRAY;
        for (line = 0; line < 64; line++) {
            *tag = 0;
            tag += CSH_LINE_BYTES / sizeof(*tag);
        }
    }
    SH2_CCR = (SH2_CCR & ~8U) | mode;
    SH2_CCR &= ~2U;
    SH2_CCR &= ~4U;
    SH2_CCR = (SH2_CCR & ~CSH_ENABLE) | CSH_ENABLE;
}

void CSH_Init(void)
{
    Uint32 way, line;
    CshReg *tag;

    SH2_CCR &= ~CSH_ENABLE;
    for (way = 0; way < 4; way++) {
        SH2_CCR = (SH2_CCR & ~CSH_WAY_MASK) | (way << 6);
        tag = (CshReg *)CSH_ADDRESS_ARRAY;
        for (line = 0; line < 64; line++) {
            *tag = 0;
            tag += CSH_LINE_BYTES / sizeof(*tag);
        }
    }
    SH2_CCR = (SH2_CCR & ~CSH_ENABLE) | CSH_ENABLE;
}

#define CSH_PURGE_ADDR 0x40000000UL

/* The associative purge address ignores both the cache-through alias
 * and the byte position within the line. */
void CSH_Purge(void *data, Uint32 bytes)
{
    Uint32 zero = 0;
    CshReg *purge = (CshReg *)(((Uint32)data & 0x1FFFFFFFUL) | 0x40000000UL);
    Uint32 limit = (Uint32)purge + bytes - CSH_LINE_BYTES;
    Uint32 previous;

    purge = (CshReg *)((Uint32)purge & ~(CSH_LINE_BYTES - 1));
    do {
        *purge = zero;
        previous = (Uint32)purge;
        purge += CSH_LINE_BYTES / sizeof(*purge);
    } while (previous < limit);
}
