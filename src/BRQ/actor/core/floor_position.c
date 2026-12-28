#include "baroque/brq_internal.h"
#include "baroque/brq_render.h"
#include "baroque/brq_items.h"

/* 0605e9c8 */
Uint16 brq_place_on_floor(BrqObject *object, Uint16 flags)
{
    Uint16 type, value, cell, skip, count;
    Fixed32 heading;

    value = g_brq_stage_key & 0xff00;
    if (!value)
        return 0;
    if (value == 0x300)
        return 0;

    type = brq_object_type(object);
    if (brq_random_range(0, 255) < 25 || type == 16 || type == 19) {
        value = 0xffff;
    } else {
        value = brq_pick_spawn_room(object, flags | 0x4000);
    }
    if (value != 0xffff) {
        if (brq_place_in_room(object, value))
            return 1;
    } else {
        heading = brq_rng_next() & 0xc00000;
        if (object == g_brq_objects)
            object->angles.y = heading;
        else
            object->heading = heading;
    }

    /* Fall back to a wrapping scan of the floor. Types 16 and 19
     * can only use the two special tile codes 236 and 237. */
    cell = brq_random_range(0x208, 0xdf8);
    skip = brq_random_range(4, 16);
    count = 0x2000;
    do {
        value = g_brq_floor_grid[cell] & 255;
        if (type == 16 || type == 19)
            value = value == 236 || value == 237;
        else
            value = value != 255 && value > 235;
        if (value) {
            brq_center_on_tile(object, cell);
            if (brq_can_place_on_tile(object, cell, g_brq_floor_grid)) {
                if (!skip)
                    return 1;
                skip--;
            }
        }
        cell++;
        cell &= 0xfff;
    } while (--count);
    return 0;
}

/* 0605eb4c */
void brq_center_on_tile(BrqObject *object, Uint16 cell)
{
    Uint16 x = cell & 63;
    Uint16 z = cell >> 6;

    object->x = ((x - 32) << 23) + 0x400000;
    object->z = ((31 - z) << 23) + 0x400000;
}
