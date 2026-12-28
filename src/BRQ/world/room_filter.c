#include "baroque/brq_internal.h"
#include "baroque/brq_dungeon.h"

/* 0605eb80 */
Uint16 brq_room_allowed(BrqObject *object, Uint16 flags, BrqRoom *room)
{
    Uint16 index = brq_room_index(room);

    if ((flags & 255) == index)
        return 0;
    if ((flags >> 15) && (room->flags & 0x4000))
        return 0;
    if (object == g_brq_objects && (room->flags & 0x10))
        return 0;
    if (object >= &g_brq_objects[1] && object < &g_brq_objects[15] && (room->flags & 0x20))
        return 0;
    if (object >= &g_brq_objects[15] && object < &g_brq_objects[65] && (room->flags & 0x40))
        return 0;
    return 1;
}
