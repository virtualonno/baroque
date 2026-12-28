#include "baroque/sys.h"

/* 060625d8 */
void brq_write_bg_map(Uint16 *source, Uint32 position, Uint32 size)
{
    Uint16 *dest;
    Uint16 count, clear;
    Uint16 x, y, rows;

    clear = 0x4000;
    dest = VDP2_VRAM_B1_U16;
    do {
        *dest++ = 0;
    } while (--clear);
    x = position >> 16;
    y = position;
    rows = size;
    do {
        dest = VDP2_VRAM_B1_OFFSET_U16((y << 7) + x);
        count = size >> 16;
        do {
            *dest++ = *source++ + 0x8000;
        } while (--count);
        y++;
    } while (--rows);
}
