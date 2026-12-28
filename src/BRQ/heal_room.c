#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/brq_hud.h"

void brq_heal_room(BrqObject *item, BrqObject *target)
{
    BrqObject *other;
    Uint16 room, i;

    aaa_play_sfx(0xaa2b, 0, NULL);
    other = g_brq_objects;
    room = brq_object_room(other);
    i = 0;
    do {
        if (other->shape && !(other->flags & 0x1000) && brq_object_type(other) <= 26) {
            if (room == 0xffff) {
                if (brq_ground_distance(target, other) >= 640 * FIXED_ONE)
                    goto next;
                brq_change_hp(other, g_brq_room_heal_amount);
            } else {
                if (room != brq_object_room(other))
                    goto next;
                brq_change_hp(other, g_brq_room_heal_amount);
            }
            brq_spawn_stat_sparks(other);
        }
next:
        other++;
    } while (++i < 15);
    brq_gain_hp(0);
    brq_release_object(item);
}
