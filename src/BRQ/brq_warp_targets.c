#include "baroque/brq_items.h"

BrqObject *brq_find_warp_candidate(BrqObject *target, BrqObject *other, Uint16 room, Uint16 mode)
{
    Uint16 eligible;
    BrqObjectStats *stats;

    do {
        if (other->shape && brq_object_type(other) <= 26) {
            eligible = 0;
            switch (mode) {
            case 0:
                if (room != brq_object_room(other))
                    eligible = 1;
                break;
            case 1:
                if (room == 0xffff) {
                    if (brq_ground_distance(target, other) < 640 * FIXED_ONE)
                        eligible = 1;
                } else if (room == brq_object_room(other)) {
                    eligible = 1;
                }
                break;
            }
            if (eligible) {
                if (other >= &g_brq_objects[15]) {
                    stats = brq_object_stats(other);
                    if ((stats->item & 0xff00) != 0xe00)
                        return other;
                } else {
                    if (other == g_brq_objects)
                        return other;
                    stats = brq_object_stats(other);
                    if (other->shape && !stats->type && stats->item)
                        return other;
                    if (!(other->flags & 0x1000) || brq_object_type(other) == 9)
                        return other;
                }
            }
        }
        other++;
    } while (other < &g_brq_objects[65]);
    return NULL;
}
