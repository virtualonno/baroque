#include "saturn/cpk.h"

void cpk_move_words(Uint32 *dst, const Uint32 *src, Sint32 count)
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
