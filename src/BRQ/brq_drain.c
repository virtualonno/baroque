#include "baroque/brq_actors.h"
#include "baroque/brq_items.h"
#include "baroque/brq_hud.h"

void brq_drain_room(BrqObject *item, BrqObject *target)
{
    Uint16 room;
    BrqObject *other;

    brq_spawn_effect(target, brq_update_drain_ring);
    aaa_play_sfx(0xaa19, 0, NULL);
    room = brq_object_room(target);
    if (room == 0xffff) {
        other = &g_brq_objects[1];
        do {
            if (other->shape && !(other->flags & 0x1000) && brq_object_type(other) <= 26 &&
                brq_ground_distance(target, other) < 640 * FIXED_ONE)
                brq_change_hp(other, -32767);
            other++;
        } while (other < &g_brq_objects[15]);
    } else {
        target = &g_brq_objects[1];
        do {
            if (target->shape && !(target->flags & 0x1000) && brq_object_type(target) <= 26 &&
                room == brq_object_room(target))
                brq_change_hp(target, -32767);
            target++;
        } while (target < &g_brq_objects[15]);
    }
    brq_change_hp(g_brq_objects, -32767);
    brq_change_vitality(-32767);
    brq_gain_hp(0);
    brq_gain_vitality(0);
    brq_release_object(item);
}
