#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/bright.h"

/* 0607b32c */
void brq_restore_combat_stats(BrqInventorySlot *slot, Uint16 mode)
{
    BrqItemInfo *info;
    Uint16 attack, defense, amount, x, row;

    info = brq_item_info(slot->key);
    brq_refresh_equipment();
    row = 18;
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    attack = defense = 0;

    if ((mode & 1) && (BRQ_PLAYER->strength != BRQ_PLAYER->max_strength || BRQ_PLAYER->max_strength < 99)) {
        x = text_draw_string(BRQ_MENU_TEXT(0x12), 3, row, 0, 0);
        if (BRQ_PLAYER->strength == BRQ_PLAYER->max_strength) {
            attack = info->targets[1];
            BRQ_PLAYER->max_strength += attack;
            brq_set_message_number(attack);
            text_draw_string(BRQ_MENU_TEXT(0x2ca), x, row, 0, 0);
        } else {
            text_draw_string(BRQ_MENU_TEXT(0x2c), x, row, 0, 0);
            attack = 999;
        }
        BRQ_PLAYER->strength += 999;
        row += 2;
    }

    if ((mode & 2) && (BRQ_PLAYER->endurance != BRQ_PLAYER->max_endurance || BRQ_PLAYER->max_endurance < 99)) {
        x = text_draw_string(BRQ_MENU_TEXT(0x16), 3, row, 0, 0);
        if (BRQ_PLAYER->endurance == BRQ_PLAYER->max_endurance) {
            defense = info->targets[1];
            BRQ_PLAYER->max_endurance += defense;
            brq_set_message_number(defense);
            text_draw_string(BRQ_MENU_TEXT(0x2ca), x, row, 0, 0);
        } else {
            text_draw_string(BRQ_MENU_TEXT(0x2c), x, row, 0, 0);
            defense = 999;
        }
        BRQ_PLAYER->endurance += 999;
    }

    if (mode & 4) {
        if (BRQ_PLAYER->strength != BRQ_PLAYER->max_strength) {
            BRQ_PLAYER->strength = BRQ_PLAYER->max_strength;
            x = text_draw_string(BRQ_MENU_TEXT(0x12), 3, row, 0, 0);
            text_draw_string(BRQ_MENU_TEXT(0x2c), x, row, 0, 0);
            row += 2;
            attack = 999;
        }
        if (BRQ_PLAYER->endurance != BRQ_PLAYER->max_endurance) {
            BRQ_PLAYER->endurance = BRQ_PLAYER->max_endurance;
            x = text_draw_string(BRQ_MENU_TEXT(0x16), 3, row, 0, 0);
            text_draw_string(BRQ_MENU_TEXT(0x2c), x, row, 0, 0);
            row += 2;
            defense = 999;
        }
        amount = info->targets[1];
        if (BRQ_PLAYER->max_strength < 99) {
            BRQ_PLAYER->max_strength += amount;
            BRQ_PLAYER->strength += amount;
            x = text_draw_string(BRQ_MENU_TEXT(0x12), 3, row, 0, 0);
            brq_set_message_number(amount);
            text_draw_string(BRQ_MENU_TEXT(0x2ca), x, row, 0, 0);
            row += 2;
            attack = amount;
        }
        if (BRQ_PLAYER->max_endurance < 99) {
            BRQ_PLAYER->max_endurance += amount;
            BRQ_PLAYER->endurance += amount;
            x = text_draw_string(BRQ_MENU_TEXT(0x16), 3, row, 0, 0);
            brq_set_message_number(amount);
            text_draw_string(BRQ_MENU_TEXT(0x2ca), x, row, 0, 0);
            defense = amount;
        }
    }
    brq_remove_selection();
    brq_restore_item_hp_and_vitality(3);
    g_brq_item_cycle_delay = 100;
    if ((g_brq_objects->flags & 0x10000000) && BRQ_PLAYER->max_strength <= BRQ_PLAYER->strength &&
        BRQ_PLAYER->max_endurance <= BRQ_PLAYER->endurance) {
        g_brq_saved_object_flags = 0x10000000;
        g_brq_condition_all = 0;
        g_brq_item_use_mode = 7;
    } else {
        g_brq_item_use_mode = 0;
    }
    if (!(attack | defense) && !g_brq_item_use_mode) {
        aaa_play_sfx(0x121, 0, NULL);
        text_draw_string(BRQ_MENU_TEXT(0x29c), 3, 18, 0, 0);
    } else {
        aaa_play_sfx(0xaa29, 0, NULL);
    }
    brq_draw_inventory_stats();
    text_flush_vram();
}
