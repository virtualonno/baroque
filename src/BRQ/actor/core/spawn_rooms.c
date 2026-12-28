#include "baroque/brq_internal.h"
#include "baroque/brq_render.h"
#include "baroque/brq_items.h"
#include "baroque/brq_dungeon.h"

Uint16 g_brq_spawn_room_cursor __attribute__((section(".b0"))) = 0;
Uint16 g_brq_spawn_timer __attribute__((section(".b0"))) = 0;
Uint16 g_brq_spawn_interval_index __attribute__((section(".b0"))) = 0;

/* 0605ee54 */
Uint16 brq_try_spawn_rooms(BrqObject *object, Uint16 flags)
{
    Uint16 room, tries = 10;

    do {
        room = brq_pick_spawn_room(object, flags);
        if (room == 0xffff) {
            return 0;
        }
        if (brq_place_in_room(object, room)) {
            return 1;
        }
        flags |= 0x4000;
    } while (--tries);
    return 0;
}

/* 0605eec0 */
Uint16 brq_pick_spawn_room(BrqObject *object, Uint16 flags)
{
    Uint16 index, count, remaining, fallback, found;
    BrqRoom *room;

    remaining = g_brq_stage_key & 0xff00;
    if (!remaining || remaining == 0x300)
        return 0xffff;
    fallback = flags & 255;
    count = remaining = brq_room_count();
    if (flags & 0x4000)
        index = g_brq_spawn_room_cursor + 1;
    else
        index = brq_random_range(0, count - 1);
    found = 0;
    do {
        if (index >= count) {
            index = 0;
            g_brq_spawn_room_cursor = 0;
        }
        room = brq_room(index);
        if (room->flags & BRQ_ROOM_PLACED) {
            if (brq_room_allowed(object, flags, room)) {
                g_brq_spawn_room_cursor = index;
                return index;
            }
            /* The original never increments the fallback counter. */
        }
        index++;
    } while (--remaining);
    if (found == 1)
        return fallback;
    return 0xffff;
}

/* 0605efb4 */
Uint16 brq_place_in_room(BrqObject *object, Uint16 number)
{
    Vec3Fx position;
    BrqRoom *room;
    Uint8 *tiles;
    Uint16 left, top, width, height, count, x, z, skip, cx, cz;
    Fixed32 heading;
    Uint8 *sectors;

    position.x = object->x;
    position.y = object->y;
    position.z = object->z;

    room = brq_room(number);
    tiles = room->tiles;
    sectors = room->sectors;
    left = tiles[0];
    top = tiles[1];
    width = tiles[2];
    height = tiles[3];
    tiles += 4;

    count = width * height;
    x = brq_random_range(0, width - 1);
    z = brq_random_range(0, height - 1);
    skip = brq_random_range(4, 16);
    count *= 2;
    heading = brq_rng_next() & 0xc00000;
    if (object == g_brq_objects)
        object->angles.y = heading;
    else
        object->heading = heading;

    /* Scan from a random cell for up to two passes, skipping valid cells. */
    do {
        Uint8 sector = *sectors;

        cx = (sector & 7) * 8 + (left + x);
        cz = (sector & 0xf8) + (top + z);
        brq_center_on_tile(object, cx + cz * BRQ_GRID_WIDTH);
        if (brq_can_place_on_tile(object, z * width + x, tiles)) {
            if (!skip)
                return 1;
            skip--;
        }
        if (++x >= width) {
            x = 0;
            if (++z >= height)
                z = 0;
        }
    } while (--count);

    object->x = position.x;
    object->y = position.y;
    object->z = position.z;
    return 0;
}
