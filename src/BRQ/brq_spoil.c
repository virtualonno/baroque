#include "baroque/brq_actors.h"
#include "baroque/brq_items.h"

#define SPOIL_ITEM(object, stats, group) do { \
    if ((group) == 0x600)                     \
        (stats)->item = 0x604;                \
    else                                      \
        (stats)->item = 0x503;                \
    (stats)->flags &= ~0x1000;                \
    brq_attach_record((object), brq_update_lift_columns); \
} while (0)

void brq_spoil_nearby_items(BrqObject *target, Fixed32 radius)
{
    BrqObject *other;
    BrqObjectStats *stats;
    Uint16 room, group;

    other = &g_brq_objects[1];
    room = brq_object_room(target);
    do {
        if (other->shape && brq_object_type(other) <= 26) {
            if (room == 0xffff) {
                if (brq_ground_distance(target, other) < 640 * FIXED_ONE) {
                    if (other >= &g_brq_objects[15]) {
                        stats = brq_object_stats(other);
                        group = stats->item & 0xff00;
                        if (group == 0x600 || group == 0x500) {
                            SPOIL_ITEM(other, stats, group);
                        }
                    } else {
                        stats = brq_object_stats(other);
                        group = stats->item & 0xff00;
                        if (other->shape && !stats->type && (group == 0x600 || group == 0x500)) {
                            SPOIL_ITEM(other, stats, group);
                        }
                    }
                }
            } else if ((!radius || brq_ground_distance(target, other) <= radius) &&
                       room == brq_object_room(other)) {
                if (other >= &g_brq_objects[15]) {
                    stats = brq_object_stats(other);
                    group = stats->item & 0xff00;
                    if (group == 0x600 || group == 0x500) {
                        SPOIL_ITEM(other, stats, group);
                    }
                } else {
                    stats = brq_object_stats(other);
                    group = stats->item & 0xff00;
                    if (other->shape && !stats->type && (group == 0x600 || group == 0x500)) {
                        SPOIL_ITEM(other, stats, group);
                    }
                }
            }
        }
        other++;
    } while (other < &g_brq_objects[65]);
}
