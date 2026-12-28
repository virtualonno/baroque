#include "saturn/cpk.h"

void cpk_fill_u32(Uint32 *dst, Uint32 val, Sint32 cnt)
{
    dst += cnt;
    while (--cnt >= 0) {
        *--dst = val;
    }
}
