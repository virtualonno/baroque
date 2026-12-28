#include "baroque/brq_items.h"

void brq_hide_alternate_actors(BrqObject *item, BrqObject *target)
{
    BrqObject *actors[14];
    BrqObject *other;
    BrqObjectStats *stats;
    Uint16 i, count, room;

    for (i = 0; i < 14; i++)
        actors[i] = NULL;
    count = 0;
    room = brq_object_room(g_brq_objects);
    other = &g_brq_objects[1];
    i = 1;
    do {
        if (other->shape && !(other->flags & 0x1000) && brq_object_type(other) <= 26) {
            if (room == 0xffff) {
                if (brq_ground_distance(target, other) < 640 * FIXED_ONE) {
                    stats = brq_object_stats(other);
                    if (!(other->shape && !stats->type && stats->item)) {
                        actors[count] = other;
                        count++;
                    }
                }
            } else if (room == brq_object_room(other)) {
                stats = brq_object_stats(other);
                if (!(other->shape && !stats->type && stats->item)) {
                    actors[count] = other;
                    count++;
                }
            }
        }
        other++;
    } while (++i < 15);
    /* Reuse the room index as the first selection, rounding up for odd counts. */
    if (count & 1) {
        count = (count >> 1) + 1;
        room = 0;
    } else {
        count >>= 1;
        room = 1;
    }
    for (i = 0; i < count; i++) {
        other = actors[room];
        other->flags |= 0x1000;
        brq_start_lift_effect(other);
        room += 2;
    }
    brq_release_object(item);
}
