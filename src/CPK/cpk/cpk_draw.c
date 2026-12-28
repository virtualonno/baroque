#include "saturn/cpk.h"

#define DETAIL_PAIR(top, bottom) { \
    v = detail + *src++ * 4; \
    *top++ = *v++; \
    *top++ = *v++; \
    *bottom++ = *v++; \
    *bottom++ = *v++; \
}

#define SMOOTH_PAIR(top, bottom) { \
    p = *v++; \
    *top++ = p; \
    *top++ = p; \
    *bottom++ = p; \
    *bottom++ = p; \
}

void cpk_draw_intra(Uint8 *dst, Sint32 stride, Uint32 width, Uint32 height,
                   Uint8 *src, Uint32 *detail, Uint32 *smooth, Bool mixed)
{
    Uint32 *a = (Uint32 *)dst;
    Uint32 *b = (Uint32 *)((Uint8 *)a + stride);
    Uint32 *c = (Uint32 *)((Uint8 *)b + stride);
    Uint32 *d = (Uint32 *)((Uint8 *)c + stride);
    Uint32 skip = stride - width;
    Uint32 x, flags, bits, *v, p;

    height >>= 2;
    width >>= 2;
    if (mixed) {
        bits = 0;
    } else {
        bits = 0x7fffffff;
        flags = 0;
    }
    while (height) {
        x = width;
        while (x) {
            if (!bits) {
                CPK_READ_FLAGS();
            }
            if ((Sint32)flags < 0) {
                DETAIL_PAIR(a, b);
                DETAIL_PAIR(a, b);
                DETAIL_PAIR(c, d);
                DETAIL_PAIR(c, d);
            } else {
                v = smooth + *src++ * 4;
                SMOOTH_PAIR(a, b);
                SMOOTH_PAIR(a, b);
                SMOOTH_PAIR(c, d);
                SMOOTH_PAIR(c, d);
            }
            flags <<= 1;
            bits--;
            x--;
        }
        height--;
        a += skip;
        b += skip;
        c += skip;
        d += skip;
    }
}

void cpk_draw_inter(Uint8 *dst, Sint32 stride, Uint32 width, Uint32 height,
                   Uint8 *src, Uint32 *detail, Uint32 *smooth, Bool mixed)
{
    Uint32 *a = (Uint32 *)dst;
    Uint32 *b = (Uint32 *)((Uint8 *)a + stride);
    Uint32 *c = (Uint32 *)((Uint8 *)b + stride);
    Uint32 *d = (Uint32 *)((Uint8 *)c + stride);
    Uint32 skip = stride - width;
    Uint32 x, flags, bits, *v, p;

    height >>= 2;
    width >>= 2;
    bits = 0;
    while (height) {
        x = width;
        while (x) {
            if (!bits) {
                CPK_READ_FLAGS();
            }
            if ((Sint32)flags < 0) {
                flags <<= 1;
                if (!--bits) {
                    CPK_READ_FLAGS();
                }
                if ((Sint32)flags < 0) {
                    DETAIL_PAIR(a, b);
                    DETAIL_PAIR(a, b);
                    DETAIL_PAIR(c, d);
                    DETAIL_PAIR(c, d);
                } else {
                    v = smooth + *src++ * 4;
                    SMOOTH_PAIR(a, b);
                    SMOOTH_PAIR(a, b);
                    SMOOTH_PAIR(c, d);
                    SMOOTH_PAIR(c, d);
                }
            } else {
                a += 4;
                b += 4;
                c += 4;
                d += 4;
            }
            flags <<= 1;
            bits--;
            x--;
        }
        height--;
        a += skip;
        b += skip;
        c += skip;
        d += skip;
    }
}
