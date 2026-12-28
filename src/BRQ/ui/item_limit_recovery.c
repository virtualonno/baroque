#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/bright.h"

void brq_use_vitality_limit_item(void)
{
    BrqItemInfo *info;
    Uint16 column, amount;

    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    info = brq_item_info(g_brq_selected_item_key);
    brq_remove_selection();
    brq_refresh_equipment();
    if (g_brq_selected_item_key == 0x503) {
        if (BRQ_PLAYER->vitality != (Sint16)BRQ_PLAYER->vitality_limit) {
            column = text_draw_string(BRQ_MENU_TEXT(8), 3, 18, 0, 0);
            amount = BRQ_PLAYER->vitality_limit - BRQ_PLAYER->vitality;
            brq_draw_item_amount(999, column, 18);
            brq_change_vitality(amount);
        }
        column = text_draw_string(BRQ_MENU_TEXT(4), 3, 20, 0, 0);
        text_draw_string(BRQ_MENU_TEXT(0x34), column, 20, 0, 0);
        brq_change_hp(g_brq_objects, BRQ_HALVE_VALUE);
    } else if (BRQ_PLAYER->vitality < 999 || (Sint16)BRQ_PLAYER->vitality_limit < 999) {
        column = text_draw_string(BRQ_MENU_TEXT(8), 3, 18, 0, 0);
        if (BRQ_PLAYER->vitality == (Sint16)BRQ_PLAYER->vitality_limit) {
            amount = info->targets[1];
            BRQ_PLAYER->max_vitality += amount;
            brq_set_message_number(amount);
            text_draw_string(BRQ_MENU_TEXT(0x2ca), column, 18, 0, 0);
        } else {
            amount = info->targets[0];
            brq_draw_item_amount(amount, column, 18);
        }
        brq_change_hp(g_brq_objects, 10);
        brq_change_vitality(amount);
    } else {
        text_draw_string(BRQ_MENU_TEXT(0x2a4), 3, 18, 0, 0);
    }
    text_flush_vram();
    g_brq_item_cycle_delay = 100;
}

void brq_use_hp_limit_item(void)
{
    BrqItemInfo *info;
    Uint16 column, amount;

    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    info = brq_item_info(g_brq_selected_item_key);
    brq_remove_selection();
    brq_refresh_equipment();
    if (g_brq_selected_item_key == 0x604) {
        if (BRQ_PLAYER->hp != (Sint16)BRQ_PLAYER->hp_limit) {
            column = text_draw_string(BRQ_MENU_TEXT(4), 3, 18, 0, 0);
            amount = BRQ_PLAYER->hp_limit - BRQ_PLAYER->hp;
            brq_draw_item_amount(999, column, 18);
            brq_change_hp(g_brq_objects, amount);
        }
        if (BRQ_PLAYER->vitality) {
            column = text_draw_string(BRQ_MENU_TEXT(8), 3, 20, 0, 0);
            brq_set_message_number(50);
            text_draw_string(BRQ_MENU_TEXT(0x42), column, 20, 0, 0);
            brq_change_vitality(-50);
        }
    } else {
        if (BRQ_PLAYER->hp < 999 || (Sint16)BRQ_PLAYER->hp_limit < 999) {
            column = text_draw_string(BRQ_MENU_TEXT(4), 3, 18, 0, 0);
            if (BRQ_PLAYER->hp == (Sint16)BRQ_PLAYER->hp_limit) {
                amount = info->targets[1];
                BRQ_PLAYER->max_hp += amount;
                brq_set_message_number(amount);
                text_draw_string(BRQ_MENU_TEXT(0x2ca), column, 18, 0, 0);
            } else {
                amount = info->targets[0];
                brq_draw_item_amount(amount, column, 18);
            }
            brq_change_hp(g_brq_objects, amount);
        } else {
            text_draw_string(BRQ_MENU_TEXT(0x2a4), 3, 18, 0, 0);
        }
        brq_change_vitality(10);
    }
    text_flush_vram();
    g_brq_item_cycle_delay = 100;
}
