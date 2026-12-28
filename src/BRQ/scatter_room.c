#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

void brq_scatter_room(BrqObject *item, BrqObject *target)
{
    BrqObject *other;
    BrqObjectStats *stats;
    Uint16 room;

    aaa_play_sfx(0xaaa6, 0, NULL);
    other = g_brq_objects;
    room = brq_object_room(target);
    do {
        other = brq_find_warp_candidate(target, other, room, 1);
        if (!other)
            break;
        if (target != other) {
            if (room == 0xffff) {
                if (brq_ground_distance(target, other) < 640 * FIXED_ONE) {
                    if (other != g_brq_objects)
                        brq_spawn_effect(other, brq_start_large_flash);
                    brq_try_spawn_rooms(other, 255);
                    if (other == g_brq_objects)
                        brq_spawn_effect(other, brq_start_large_flash);
                    if (other >= &g_brq_objects[15]) {
                        other->y = 0;
                    } else if (other != g_brq_objects) {
                        stats = brq_object_stats(other);
                        if (other->shape && !stats->type && stats->item)
                            other->y = 0;
                    }
                }
            } else {
                if (other != g_brq_objects)
                    brq_spawn_effect(other, brq_start_large_flash);
                brq_try_spawn_rooms(other, room);
                if (other == g_brq_objects)
                    brq_spawn_effect(other, brq_start_large_flash);
                if (other >= &g_brq_objects[15]) {
                    other->y = 0;
                } else if (other != g_brq_objects) {
                    stats = brq_object_stats(other);
                    if (other->shape && !stats->type && stats->item)
                        other->y = 0;
                }
            }
        }
        other++;
    } while (other < &g_brq_objects[65]);
    brq_release_object(item);
}
