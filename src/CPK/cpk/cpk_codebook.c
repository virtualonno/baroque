#include "saturn/cpk.h"

/* One vector consists of four luma bytes and a shared signed U,V pair.
 * The middle clamp table has saturated entries on both sides. */
#define WRITE_PIXEL() { \
    y = *src++; \
    *out++ = 0x80000000UL | (table[y + u] << 16) | \
             (table[y - green] << 8) | table[y + v]; \
}

#define EXPAND_VECTOR() { \
    Sint32 y; \
    v = (Sint8)src[5]; \
    u = (Sint8)src[4]; \
    v *= 2; \
    green = u; \
    u = u + u; \
    green = (green + v) >> 1; \
    WRITE_PIXEL(); \
    WRITE_PIXEL(); \
    WRITE_PIXEL(); \
    WRITE_PIXEL(); \
    src += 2; \
}

void cpk_expand_codebook(Uint8 *src, Uint32 *out, Uint32 **limit)
{
    Uint16 *h = (Uint16 *)src;
    Uint8 *last = src + ((((Uint32)h[0] << 16) | h[1]) & 0xffffff) - 6;
    Uint32 *table = g_cpk_clamp8_mid;
    Uint32 flags, bits;
    Sint32 v, u, green;

    if (*src == 0x20 || *src == 0x22) {
        src += 4;
        while (src <= last) {
            EXPAND_VECTOR();
        }
    } else {
        /* Partial codebooks carry a bit per entry, including unchanged ones. */
        last += 6;
        src += 4;
        bits = 0;
        while (src <= last) {
            if (!bits) {
                CPK_READ_FLAGS();
            }
            if ((Sint32)flags < 0) {
                EXPAND_VECTOR();
            } else {
                out += 4;
            }
            flags <<= 1;
            bits--;
        }
    }
    *limit = out;
}
