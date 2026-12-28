#include "baroque/brq_dungeon.h"

/* 06070044 */
Uint16 brq_room_fits(BrqRoom *room, Uint16 x, Uint16 z, Uint16 max_x, Uint16 max_z)
{
    Uint8 *sector = room->sectors;
    Uint16 n = room->sector_count;
    Uint16 sx, sz;

    do {
        sx = x + (*sector & 7);
        sz = z + ((*sector & 0xf8) >> 3);
        if (sx > max_x || sz > max_z) {
            return 0;
        }
        if (g_brq_sector_rooms[sz * BRQ_SECTORS + sx] != 255) {
            return 0;
        }
        sector++;
    } while (--n);
    return 1;
}
