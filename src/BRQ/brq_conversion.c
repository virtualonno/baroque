#include "baroque/brq_items.h"

void brq_convert_room_to_class_5(BrqObject *item, BrqObject *target)
{
    Uint16 room;
    BrqObject *other;
    BrqObjectStats *stats;

    aaa_play_sfx(0xaa0f, 0, NULL);
    room = brq_object_room(target);
    if (room == 0xffff) {
        other = &g_brq_objects[1];
        do {
            if (other->shape && brq_object_type(other) <= 26 &&
                brq_ground_distance(target, other) < 640 * FIXED_ONE) {
                stats = brq_object_stats(other);
                if (!stats->timer) {
                    if (brq_object_type(other) == 9) {
                        if (stats->hp)
                            brq_convert_to_floor_item(other, 0x501, 0);
                    } else if (!(other->flags & 0x1000)) {
                        brq_convert_to_floor_item(other, 0x501, 0);
                    }
                } else {
                    brq_show_status_guard(other);
                }
            }
            other++;
        } while (other < &g_brq_objects[15]);
    } else {
        target = &g_brq_objects[1];
        do {
            if (target->shape && brq_object_type(target) <= 26 &&
                room == brq_object_room(target)) {
                stats = brq_object_stats(target);
                if (!stats->timer) {
                    if (brq_object_type(target) == 9) {
                        if (stats->hp)
                            brq_convert_to_floor_item(target, 0x501, 0);
                    } else if (!(target->flags & 0x1000)) {
                        brq_convert_to_floor_item(target, 0x501, 0);
                    }
                } else {
                    brq_show_status_guard(target);
                }
            }
            target++;
        } while (target < &g_brq_objects[15]);
    }
    brq_release_object(item);
}
