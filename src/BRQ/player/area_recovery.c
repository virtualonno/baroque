#include "baroque/brq_internal.h"
#include "baroque/bright.h"
#include "baroque/brq_items.h"
#include "baroque/brq_dungeon.h"
#include "baroque/brq_hud.h"
#include "item_effects.inc"

/* 06083e20 */
void brq_apply_item_action(BrqObject *item, BrqObject *target)
{
    Uint16 index = (brq_object_stats(item)->item & 255) - 1;
    BrqItemAction action = g_brq_selected_item_actions[index];

    if (action) {
        action(item, target);
    }
}

void brq_restore_points(Uint16 mask)
{
    if (mask & 1)
        brq_gain_hp(10);
    if (mask & 2)
        brq_gain_vitality(10);
}

void brq_restore_vitality_and_hit_area(BrqObject *item, BrqObject *target)
{
    BrqItemInfo *info;
    BrqObject *other;
    Uint16 damage;

    brq_emit_hit_scatter(target);
    if (target == g_brq_objects) {
        brq_restore_points(2);
        if (!BRQ_PLAYER->status_guard_timer) {
            damage = BRQ_PLAYER->hp > 20 ? 20 : BRQ_PLAYER->hp - 1;
            brq_lose_hp(damage);
            brq_set_object_effect(item, 0, 1);
            brq_apply_hit(item, target, 0, 0xfd000000, 0);
        }
        info = brq_item_info(brq_object_stats(item)->item);
        item->attack = info->throw_power;
    }
    item->element_flags = 1;
    other = &g_brq_objects[1];
    do {
        if (other->shape && !(other->flags & 0x1000) &&
            brq_ground_distance(target, other) < 0x820000)
            brq_draw_message(g_brq_msg_hit_damage, brq_apply_hit(item, other, 0, 0xff000000, 0), 0);
    } while (++other < &g_brq_objects[15]);
    brq_release_object(item);
}
