#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/brq_hud.h"

/* 06083230: only credit HP actually drained from each target. */
void brq_siphon_room(BrqObject *item, BrqObject *target)
{
    BrqObject *other;
    BrqEntityRecord *effect;
    Uint16 total, room, i, hit;
    BrqObjectStats *stats;
    Sint16 *amount;

    amount = &g_brq_room_siphon_amount;
    if (target != g_brq_objects)
        aaa_play_sfx(0x130, 0x200, target);
    brq_set_object_effect(item, 0, 0);
    other = &g_brq_objects[1];
    total = 0;
    room = brq_object_room(g_brq_objects);
    i = 1;
    do {
        if (other->shape && !(other->flags & 0x1000) && brq_object_type(other) <= 26) {
            hit = 0;
            if (room == 0xffff) {
                if (brq_ground_distance(target, other) < 640 * FIXED_ONE) hit = 1;
            } else if (room == brq_object_room(other)) {
                hit = 1;
            }
            if (hit) {
                stats = brq_object_stats(other);
                if ((Sint16)(stats->hp - *amount) < 0)
                    total += stats->hp;
                else
                    total += *amount;
                brq_change_hp(other, -*amount);
                brq_apply_hit(item, other, 0, 0xfd000000, 0);
                effect = brq_attach_record(other, brq_update_homing_effect);
                if (effect) {
                    effect->param_a = i & 1;
                    effect->angles.y = other->heading;
                }
            }
        }
        other++;
    } while (++i < 15);
    brq_gain_hp(total);
    brq_release_object(item);
}
