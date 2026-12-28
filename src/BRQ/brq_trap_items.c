#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

void brq_trap_all_status(BrqObject *item, BrqObject *target)
{
    if (item->effect_flags) {
        if ((target->flags & 0x7f000000) || (BRQ_PLAYER->flags & 4)) {
            brq_trap_message(item, target);
            if (target->flags & 0x1000000)
                brq_clear_status(target, 0x1000000);
            else if (target->flags & 0x2000000)
                brq_clear_status(target, 0x2000000);
            else if (target->flags & 0x4000000)
                brq_clear_status(target, 0x4000000);
            else if (target->flags & 0x8000000)
                brq_clear_status(target, 0x8000000);
            else if (target->flags & 0x10000000)
                brq_clear_status(target, 0x10000000);
            else if (target->flags & 0x20000000)
                brq_clear_status(target, 0x20000000);
            else if (target->flags & 0x40000000)
                brq_clear_status(target, 0x40000000);
            else if (BRQ_PLAYER->flags & 4) {
                brq_draw_message(g_brq_msg_status_cleared, 0, (Uint32)BRQ_MENU_TEXT(0x92));
                BRQ_PLAYER->flags &= ~4;
            }
        } else {
            if (!(item->flags & 0x100))
                brq_check_player_item_contact(item);
            if (!g_brq_contact_item)
                brq_trap_message(item, target);
        }
    } else {
        brq_trap_message(item, target);
        brq_trap_damage_nearby(item, target, 0, 0x7f00);
    }
}

BrqInventorySlot *brq_choose_trap_slot(Uint32 mask)
{
    BrqInventorySlot *choices[BRQ_INVENTORY_SLOTS];
    BrqInventorySlot *slot;
    Uint16 count, next, group, flags;
    Sint16 index;

    count = 0;
    slot = g_brq_inventory_slots;
    next = 0;
    do {
        group = slot->key & 0xff00;
        flags = slot->flags & 0x3000;
        if (!mask) {
            if ((group == 0x600 || group == 0x500) && !flags &&
                slot->key != 0x604 && slot->key != 0x503) {
                choices[next] = slot;
                next++;
                count++;
            }
        } else {
            flags &= 0x1000;
            if ((group == 0x600 || group == 0x500) && flags &&
                slot->key != 0x604 && slot->key != 0x503) {
                choices[next] = slot;
                next++;
                count++;
            }
        }
        slot++;
    } while (slot < &g_brq_inventory_slots[BRQ_INVENTORY_SLOTS]);
    if (!count)
        return NULL;
    if (count == 1)
        index = 0;
    else {
        index = (brq_rng_next() >> 8) & 31;
        while (index >= 0) {
            index -= count;
        }
        index += count;
    }
    return choices[index];
}

void brq_trap_toggle_item(BrqObject *item, BrqObject *target)
{
    BrqInventorySlot *slot;

    brq_trap_message(item, target);
    if (target == g_brq_objects) {
        if (item->effect_flags) {
            slot = brq_choose_trap_slot(0x1000);
            if (slot) {
                slot->flags &= ~0x1000;
                brq_draw_message(g_brq_msg_purify_item, 0, brq_item_message_text(slot));
                aaa_play_sfx(0xaa0b, 0, NULL);
                return;
            }
            brq_draw_message(g_brq_msg_no_flag_clear_target, 0, 0);
        } else {
            slot = brq_choose_trap_slot(0);
            if (slot) {
                slot->flags |= 0x1000;
                brq_draw_message(g_brq_msg_spoil_item, 0, brq_item_message_text(slot));
                aaa_play_sfx(0xaa0b, 0, NULL);
                return;
            }
            brq_draw_message(g_brq_msg_no_flag_set_target, 0, 0);
        }
    }
    brq_spawn_effect(item, brq_start_rising_flash);
}

void brq_trap_equipment_level(BrqObject *item, BrqObject *target)
{
    Uint16 count = 0;
    BrqInventorySlot *slot;

    brq_trap_message(item, target);
    if (target != g_brq_objects) {
        brq_spawn_effect(item, brq_start_rising_flash);
        return;
    }
    slot = g_brq_inventory_slots;
    do {
        if (((slot->key & 0xff00) == 0x100 || (slot->key & 0xff00) == 0x300) &&
            (slot->flags & 1)) {
            if (item->effect_flags) {
                if (slot->level < 0) {
                    slot->level++;
                    brq_draw_message(g_brq_msg_equipment_level_up, 1, brq_item_message_text(slot));
                    aaa_play_sfx(0xaa0d, 0, NULL);
                    count++;
                }
            } else if (!(slot->flags & 0x2000)) {
                if (--slot->level < -99) {
                    slot->level = -99;
                } else {
                    aaa_play_sfx(0xaa10, 0, NULL);
                    brq_draw_message(g_brq_msg_equipment_level_down, 0, brq_item_message_text(slot));
                    count++;
                }
            }
        }
        slot++;
    } while (slot < &g_brq_inventory_slots[BRQ_INVENTORY_SLOTS]);
    if (!count) {
        if (item->effect_flags)
            brq_draw_message(g_brq_msg_no_level_up_target, 0, 0);
        else
            brq_draw_message(g_brq_msg_no_level_down_target, 0, 0);
    }
}

void brq_trap_transform_item(BrqObject *item, BrqObject *target)
{
    BrqInventorySlot *slot;
    Uint16 key, i;

    brq_trap_message(item, target);
    if (target != g_brq_objects) {
        brq_spawn_effect(item, brq_start_rising_flash);
        return;
    }
    if (item->effect_flags) {
        slot = g_brq_inventory_slots;
        do {
            key = slot->key & 0xff00;
            if (key == 0x500 || key == 0x600) {
                brq_draw_message(g_brq_msg_before_transform, 0, brq_item_message_text(slot));
                brq_initialize_item(slot, brq_random_item());
                slot->flags |= BRQ_ITEM_IDENTIFIED;
                brq_draw_message(g_brq_msg_after_transform, 0, brq_item_message_text(slot));
                break;
            }
            slot++;
        } while (slot < &g_brq_inventory_slots[BRQ_INVENTORY_SLOTS]);
    } else {
        key = brq_random_range(0, 19);
        i = 0;
        do {
            slot = &g_brq_inventory_slots[key];
            if (slot->key && (slot->key & 0xff00) != 0x500 && (slot->key & 0xff00) != 0x600) {
                brq_draw_message(g_brq_msg_before_transform, 0, brq_item_message_text(slot));
                if (brq_random_range(0, 1))
                    key = brq_roll_item_key(0x500);
                else
                    key = brq_roll_item_key(0x600);
                brq_initialize_item(slot, key);
                slot->flags |= BRQ_ITEM_IDENTIFIED;
                brq_refresh_equipment();
                brq_draw_message(g_brq_msg_after_transform, 0, brq_item_message_text(slot));
                break;
            }
            if (++key >= BRQ_INVENTORY_SLOTS)
                key = 0;
        } while (++i < BRQ_INVENTORY_SLOTS);
    }
    aaa_play_sfx(0xaa0f, 0, NULL);
}
