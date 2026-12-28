#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

/* 06062700 */
void brq_resolve_melee(void)
{
    BrqObject *target;
    BrqInventorySlot *slot;
    Fixed32 radius, direction, force;
    Uint16 arc, kills, hit, amount;

    arc = 0x1000;
    radius = 0x6c0000;
    force = 0;
    kills = 0;
    if (!BRQ_PLAYER->equipped) {
        radius = 0x5a0000;
        if (BRQ_PLAYER->condition == 13 && !brq_random_range(0, 2)) {
            direction = g_brq_objects->heading;
            force = 0xc0000;
        } else {
            direction = 0xff000000;
        }
        target = brq_nearest_in_arc(g_brq_objects, radius, arc, 0);
        if (target) {
            brq_apply_hit(g_brq_objects, target, radius, direction, force);
            if (target->flags & 0x1000) kills++;
        }
    } else {
        if (g_brq_equipment_effect_flags & 8) force = 0xc0000;
        if (g_brq_equipment_effect_flags & 16) radius *= 2;
        if (g_brq_equipment_effect_flags & 4) arc = 0x2000;
        direction = force ? g_brq_objects->heading : 0xff000000;
        hit = 0;
        if (radius == 0x6c0000 && arc == 0x1000) {
            target = brq_nearest_in_arc(g_brq_objects, radius, arc, 0);
            if (target) {
                if (BRQ_PLAYER->equipped == 22 && brq_random_range(0, 15) <= 8) {
                    brq_draw_message(g_brq_msg_miss, 0, 0);
                    return;
                }
                hit = brq_apply_hit(g_brq_objects, target, radius, direction, force);
                if (target->flags & 0x1000) kills++;
            }
        } else {
            target = g_brq_objects + 1;
            do {
                if (target->shape && brq_check_object_pair(g_brq_objects, target, radius, arc)) {
                    if (BRQ_PLAYER->equipped == 22 && !hit && brq_random_range(0, 15) <= 8) {
                        brq_draw_message(g_brq_msg_miss, 0, 0);
                        return;
                    }
                    hit |= brq_apply_hit(g_brq_objects, target, radius, direction, force);
                    if (target->flags & 0x1000) kills++;
                }
                target++;
            } while (target < g_brq_objects + 15);
        }
        if (hit) {
            switch (BRQ_PLAYER->equipped) {
            case BRQ_EQUIPPED_SPECIAL_WEAPON:
                slot = brq_find_item(BRQ_PLAYER->equipped | 0x100, 1);
                if (!(slot->flags & 0x2000) && slot->level > 0 && !--slot->level)
                    brq_draw_message(g_brq_msg_weapon_depleted, 0, 0);
                break;
            case BRQ_EQUIPPED_SPECIAL_ACCESSORY:
                if (!brq_random_range(0, 15)) {
                    amount = brq_random_range(5, 15);
                    brq_draw_message(g_brq_msg_effect_amount, amount, 0);
                    brq_add_equipment_progress(amount);
                }
                break;
            }
        }
    }
    slot = g_brq_inventory_slots;
    do {
        if (slot->key == 0x719) {
            slot->kill_count += kills;
            if (slot->kill_count > 99) slot->kill_count = 99;
        }
        slot++;
    } while (slot < g_brq_inventory_slots + BRQ_INVENTORY_SLOTS);
}
