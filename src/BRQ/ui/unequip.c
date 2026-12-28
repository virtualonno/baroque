#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/bright.h"
#include "baroque/brq_hud.h"
#include "baroque/audio.h"

Uint8 brq_unequip_matching_items(BrqInventorySlot *except, Uint16 pair);
Uint8 brq_unequip_item(BrqInventorySlot *slot);

/* 06078574 */
void brq_idle_item_overlay(void)
{
}

/* 06078580 */
void brq_prepare_equipment_change(void)
{
    BrqInventorySlot *slot, *other;
    Uint16 group;

    slot = brq_item_at_cursor(g_brq_item_cursor);
    g_brq_item_identified = g_brq_item_script_selection = g_brq_item_script_result = 0;
    if ((BRQ_PLAYER->flags & 4) && !(slot->flags & 1)) {
        g_brq_item_use_mode = 0;
        return;
    }
    if (slot->flags & 1) {
        g_brq_item_script_selection = brq_unequip_item(slot);
        g_brq_item_use_mode = 1;
        return;
    }
    g_brq_item_use_mode = 2;
    group = g_brq_selected_item_key & 0xff00;
    switch (group) {
    case BRQ_ITEM_KIND_WEAPON:
    case BRQ_ITEM_KIND_CONSUMABLE:
        if (BRQ_PLAYER->equipped) {
            if (BRQ_PLAYER->equipped == 0x1313) {
                if (g_brq_selected_item_key == 0x113)
                    g_brq_item_script_selection = brq_unequip_matching_items(slot, 0);
                else
                    g_brq_item_script_selection = brq_unequip_matching_items(slot, 1);
            } else if (BRQ_PLAYER->equipped == 0x201) {
                other = brq_find_item(0x201, 1);
                g_brq_item_script_selection = brq_unequip_item(other);
            } else {
                other = brq_find_item(BRQ_PLAYER->equipped | 0x100, 1);
                if (g_brq_selected_item_key == 0x113 && other->key == 0x113)
                    break;
                g_brq_item_script_selection = brq_unequip_item(other);
            }
        }
        break;
    case BRQ_ITEM_KIND_ARMOR:
        if (BRQ_PLAYER->armor) {
            other = brq_find_item(group | BRQ_PLAYER->armor, 1);
            g_brq_item_script_selection = brq_unequip_item(other);
        }
        break;
    case BRQ_ITEM_KIND_ACCESSORY:
        if (BRQ_PLAYER->accessory) {
            other = brq_find_item(group | BRQ_PLAYER->accessory, 1);
            g_brq_item_script_selection = brq_unequip_item(other);
        }
        break;
    }
    if (slot->flags & BRQ_ITEM_IDENTIFIED)
        g_brq_item_identified = 1;
}

/* 060786fc */
Uint8 brq_unequip_matching_items(BrqInventorySlot *except, Uint16 pair)
{
    BrqInventorySlot *slot;
    BrqInventorySlot *first;
    Uint16 result = 0;

    g_brq_item_script_result = 0;
    slot = g_brq_inventory_slots;
    first = NULL;
    do {
        if (slot->key != 0x113 || slot == except || !(slot->flags & 1))
            continue;
        if (slot->parasite != 11) {
            if (!first) {
                if (pair)
                    first = slot;
                else {
                    slot->flags &= ~1UL;
                    break;
                }
            } else {
                slot->flags &= ~1UL;
                first->flags &= ~1UL;
                break;
            }
        } else {
            result = 2;
            break;
        }
    } while (++slot < g_brq_inventory_slots + BRQ_INVENTORY_SLOTS);
    return result;
}

/* 06078790 */
Uint8 brq_unequip_item(BrqInventorySlot *slot)
{
    Uint16 result = 0;

    g_brq_item_script_result = 0;
    if (slot->key == 0x310 || slot->key == 0x40c)
        result = 1;
    else if (slot->parasite == 11)
        result = 2;
    else {
        switch (slot->key) {
        case BRQ_ITEM_KEY_WEAPON_PROGRESS:
            if (slot->level) {
                g_brq_item_script_result = 1;
                break;
            }
            slot->flags &= ~1UL;
            break;
        case BRQ_ITEM_KEY_SPECIAL_WEAPON:
            g_brq_item_script_result = 2;
            break;
        case BRQ_ITEM_KEY_ARMOR_PROGRESS:
            if (slot->level) {
                g_brq_item_script_result = 3;
                break;
            }
            slot->flags &= ~1UL;
            break;
        case BRQ_ITEM_KEY_SPECIAL_ARMOR:
            g_brq_item_script_result = 4;
            break;
        case BRQ_ITEM_KEY_SPECIAL_ACCESSORY:
            g_brq_item_script_result = 5;
            break;
        default:
            slot->flags &= ~1UL;
            break;
        }
    }
    return result;
}
