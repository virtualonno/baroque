#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/bright.h"

/* 0607ace8 */
void brq_show_equipment_change(BrqInventorySlot *slot, Uint16 sound)
{
    Sint16 change;
    Uint16 key;
    Uint16 x, row;
    BrqItemInfo *info;

    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    change = brq_adjust_weapon_level(slot);
    if (!change) {
        aaa_play_sfx(0x121, 0, NULL);
        text_draw_string(BRQ_MENU_TEXT(0x29c), 3, 18, 0, 0);
    } else {
        if (BRQ_PLAYER->equipped == 0x1313) {
            key = 0x113;
            slot = brq_find_item(key, 1);
            info = brq_item_info(key);
            brq_draw_item_name(slot, 3, 16, 0x1000);
            key = slot->level;
            row = 18;
            slot = g_brq_inventory_slots;
            do {
                if (slot->key == 0x113 && (slot->flags & 1)) {
                    if ((Sint16)key < 0 && (slot->flags & 0x2000))
                        continue;
                    x = text_draw_string(BRQ_MENU_TEXT(0x12), 3, row, 0, 0);
                    brq_set_message_number(info->targets[2]);
                    x = text_draw_string(g_brq_inventory_stat_separator, x, row, 0, 0);
                    if (slot->level >= 0) {
                        x = text_draw_string(BRQ_MENU_TEXT(0x598), x, row, 0x1000, 0);
                        brq_set_message_number(slot->level);
                    } else {
                        x = text_draw_string(BRQ_MENU_TEXT(0x59a), x, row, 0x1000, 0);
                        brq_set_message_number(-slot->level);
                    }
                    text_draw_string(g_brq_inventory_stat_separator, x, row, 0x1000, 0);
                    row += 2;
                }
            } while (++slot < g_brq_inventory_slots + BRQ_INVENTORY_SLOTS);
        } else {
            key = BRQ_PLAYER->equipped | 0x100;
            slot = brq_find_item(key, 1);
            info = brq_item_info(key);
            brq_draw_item_name(slot, 3, 16, 0x1000);
            x = text_draw_string(BRQ_MENU_TEXT(0x12), 3, 18, 0, 0);
            brq_set_message_number(info->targets[2]);
            x = text_draw_string(g_brq_inventory_stat_separator, x, 18, 0, 0);
            if (slot->level >= 0) {
                x = text_draw_string(BRQ_MENU_TEXT(0x598), x, 18, 0x1000, 0);
                brq_set_message_number(slot->level);
            } else {
                x = text_draw_string(BRQ_MENU_TEXT(0x59a), x, 18, 0x1000, 0);
                brq_set_message_number(-slot->level);
            }
            text_draw_string(g_brq_inventory_stat_separator, x, 18, 0x1000, 0);
            row = 20;
        }
        if (change > 0) {
            aaa_play_sfx(sound, 0, NULL);
            brq_set_message_number(change);
            x = text_draw_string(BRQ_MENU_TEXT(0x52), 3, row, 0x1000, 0);
            text_draw_string(BRQ_MENU_TEXT(0x3e), x, row, 0x1000, 0);
        } else {
            aaa_play_sfx(0xaa10, 0, NULL);
            brq_set_message_number(-change);
            x = text_draw_string(BRQ_MENU_TEXT(0x52), 3, row, 0x1000, 0);
            text_draw_string(BRQ_MENU_TEXT(0x42), x, row, 0x1000, 0);
        }
    }
    brq_draw_inventory_stats();
    text_flush_vram();
}

/* 0607b000 */
void brq_show_equipment_level(BrqInventorySlot *slot)
{
    Sint16 change;
    Uint16 key;
    Uint16 x;
    BrqItemInfo *info;

    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    change = brq_adjust_equipped_level(slot);
    if (!change) {
        aaa_play_sfx(0x121, 0, NULL);
        text_draw_string(BRQ_MENU_TEXT(0x29c), 3, 18, 0, 0);
    } else {
        key = BRQ_PLAYER->armor | 0x300;
        slot = brq_find_item(key, 1);
        info = brq_item_info(key);
        brq_draw_item_name(slot, 3, 16, 0x1000);
        x = text_draw_string(BRQ_MENU_TEXT(0x16), 3, 18, 0, 0);
        brq_set_message_number(info->targets[2]);
        x = text_draw_string(g_brq_inventory_stat_separator, x, 18, 0, 0);
        if (slot->level >= 0) {
            x = text_draw_string(BRQ_MENU_TEXT(0x598), x, 18, 0x1000, 0);
            brq_set_message_number(slot->level);
        } else {
            x = text_draw_string(BRQ_MENU_TEXT(0x59a), x, 18, 0x1000, 0);
            brq_set_message_number(-slot->level);
        }
        text_draw_string(g_brq_inventory_stat_separator, x, 18, 0x1000, 0);
        if (change > 0) {
            aaa_play_sfx(0xaa0d, 0, NULL);
            brq_set_message_number(change);
            x = text_draw_string(BRQ_MENU_TEXT(0x52), 3, 20, 0x1000, 0);
            text_draw_string(BRQ_MENU_TEXT(0x3e), x, 20, 0x1000, 0);
        } else {
            aaa_play_sfx(0xaa10, 0, NULL);
            brq_set_message_number(-change);
            x = text_draw_string(BRQ_MENU_TEXT(0x52), 3, 20, 0x1000, 0);
            text_draw_string(BRQ_MENU_TEXT(0x42), x, 20, 0x1000, 0);
        }
    }
    brq_draw_inventory_stats();
    text_flush_vram();
}

/* 0607b1c0 */
Sint16 brq_adjust_weapon_level(BrqInventorySlot *slot)
{
    Sint16 delta;

    if (!BRQ_PLAYER->equipped || BRQ_PLAYER->equipped == 0x201)
        return 0;
    delta = slot->level;
    if (BRQ_PLAYER->equipped == 0x1313) {
        slot = g_brq_inventory_slots;
        do {
            if (slot->key == 0x113 && (slot->flags & 1)) {
                if (delta < 0 && (slot->flags & 0x2000))
                    continue;
                slot->level += delta;
                if (slot->level > 99) {
                    slot->level = 99;
                    delta = 0;
                } else if (slot->level < -99) {
                    slot->level = -99;
                    delta = 0;
                }
            }
        } while (++slot < g_brq_inventory_slots + BRQ_INVENTORY_SLOTS);
    } else {
        slot = brq_find_item(0x100 | BRQ_PLAYER->equipped, 1);
        if (delta < 0 && (slot->flags & 0x2000))
            return 0;
        slot->level += delta;
        if (slot->level > 99) {
            slot->level = 99;
            delta = 0;
        } else if (slot->level < -99) {
            slot->level = -99;
            delta = 0;
        }
    }
    return delta;
}

/* 0607b2b4 */
Sint16 brq_adjust_equipped_level(BrqInventorySlot *slot)
{
    Sint16 delta;

    if (!BRQ_PLAYER->armor)
        return 0;
    delta = slot->level;
    slot = brq_find_item(0x300 | BRQ_PLAYER->armor, 1);
    if (delta < 0 && (slot->flags & 0x2000))
        return 0;
    slot->level += delta;
    if (slot->level > 99) {
        slot->level = 99;
        delta = 0;
    } else if (slot->level < -99) {
        slot->level = -99;
        delta = 0;
    }
    return delta;
}
