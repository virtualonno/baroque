#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

void brq_scatter_actors(BrqObject *item, BrqObject *target)
{
    BrqObject *other;
    Uint16 room, i;

    aaa_play_sfx(0xaa1c, 0, NULL);
    other = g_brq_objects;
    i = 0;
    do {
        if (other->shape && other != target && !(other->flags & 0x1000) &&
            brq_object_type(other) <= 26) {
            room = brq_object_room(other);
            if (other != g_brq_objects)
                brq_spawn_effect(other, brq_start_large_flash);
            brq_try_spawn_rooms(other, room);
            if (other == g_brq_objects)
                brq_spawn_effect(other, brq_start_large_flash);
        }
        other++;
    } while (++i < 15);
    brq_release_object(item);
}
