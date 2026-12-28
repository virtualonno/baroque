#include "saturn/cpk.h"

/* Copy from the end so a higher destination may overlap the source. */
void cpk_copy_ring_words(Uint8 *dest, const Uint8 *source, Sint32 count)
{
    Uint32 *dst = (Uint32 *)dest;
    const Uint32 *src = (const Uint32 *)source;

    dst += count;
    src += count;
    while (--count >= 0) {
        *--dst = *--src;
    }
}

void cpk_move_bytes(Uint8 *dst, const Uint8 *src, Sint32 count)
{
    if (dst < src) {
        while (--count >= 0) {
            *dst++ = *src++;
        }
    } else if (dst > src) {
        dst += count;
        src += count;
        while (--count >= 0) {
            *--dst = *--src;
        }
    }
}
