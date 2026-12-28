#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/brq_hud.h"

/* 06079408 */
void brq_update_launched_item(BrqObject *item)
{
    BrqObject *other;
    Uint16 room, damage;

    if (item->effect_flags == 0x70b && item->sub_state > 2) {
        brq_spawn_effect_pair(item);
        brq_set_object_effect(item, 80, 1);
        other = &g_brq_objects[1];
        if (item->sub_state <= 7) {
            do {
                if (other->shape && !(other->flags & 0x1000) &&
                    brq_ground_distance(item, other) < 130 * FIXED_ONE)
                    brq_apply_hit(item, other, 0, 0xff000000, 0);
                other++;
            } while (other < &g_brq_objects[15]);
        } else {
            brq_spawn_effect(item, brq_emit_particle_ring);
            aaa_play_sfx(0x126, 0, NULL);
            room = brq_object_sector_room(g_brq_objects);
            if (room != 255) {
                do {
                    if (other->shape && !(other->flags & 0x1000) &&
                        room == brq_object_sector_room(other))
                        brq_apply_hit(item, other, 0, 0xff000000, 0);
                    other++;
                } while (other < &g_brq_objects[15]);
            } else {
                do {
                    if (other->shape && !(other->flags & 0x1000) &&
                        brq_object_sector_room(other) == 255 &&
                        brq_ground_distance(item, other) < 130 * FIXED_ONE)
                        brq_apply_hit(item, other, 0, 0xff000000, 0);
                    other++;
                } while (other < &g_brq_objects[15]);
            }
        }
    }
    brq_emit_hit_scatter(item);
    if (!BRQ_PLAYER->status_guard_timer) {
        damage = item->attack;
        if (BRQ_PLAYER->hp <= damage) damage = BRQ_PLAYER->hp - 1;
        brq_lose_hp(damage);
        brq_set_object_effect(item, 0, 1);
        brq_apply_hit(item, g_brq_objects, 0, 0xfd000000, 0);
    }
    brq_release_object(item);
}
