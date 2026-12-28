#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/bright.h"

/* 0607a91c */
void brq_invert_vitals(void)
{
    Sint16 delta;
    Uint16 x, row;

    brq_refresh_equipment();
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    row = 18;

    delta = BRQ_PLAYER->hp_limit - BRQ_PLAYER->hp;
    if (!delta)
        delta = 1;
    delta -= BRQ_PLAYER->hp;
    if (delta > 0) {
        x = text_draw_string(BRQ_MENU_TEXT(4), 3, row, 0, 0);
        brq_set_message_number(delta);
        x = text_draw_string(BRQ_MENU_TEXT(0x52), x, row, 0, 0);
        text_draw_string(BRQ_MENU_TEXT(0x3e), x, row, 0, 0);
        row += 2;
    } else if (delta < 0) {
        x = text_draw_string(BRQ_MENU_TEXT(4), 3, row, 0, 0);
        brq_set_message_number(-delta);
        x = text_draw_string(BRQ_MENU_TEXT(0x52), x, row, 0, 0);
        text_draw_string(BRQ_MENU_TEXT(0x42), x, row, 0, 0);
        row += 2;
    } else {
        row -= 2;
    }

    delta = BRQ_PLAYER->vitality_limit - BRQ_PLAYER->vitality;
    if (!delta)
        delta = 1;
    delta -= BRQ_PLAYER->vitality;
    if (delta > 0) {
        x = text_draw_string(BRQ_MENU_TEXT(8), 3, row, 0, 0);
        brq_set_message_number(delta);
        x = text_draw_string(BRQ_MENU_TEXT(0x52), x, row, 0, 0);
        text_draw_string(BRQ_MENU_TEXT(0x3e), x, row, 0, 0);
        row += 2;
    } else if (delta < 0) {
        x = text_draw_string(BRQ_MENU_TEXT(8), 3, row, 0, 0);
        brq_set_message_number(-delta);
        x = text_draw_string(BRQ_MENU_TEXT(0x52), x, row, 0, 0);
        text_draw_string(BRQ_MENU_TEXT(0x42), x, row, 0, 0);
        row += 2;
    } else {
        row -= 2;
    }

    if (row == 14) {
        aaa_play_sfx(0x121, 0, NULL);
        text_draw_string(BRQ_MENU_TEXT(0x29c), 3, 18, 0, 0);
    } else {
        aaa_play_sfx(0xaa1b, 0, NULL);
        brq_change_hp(g_brq_objects, BRQ_INVERT_VALUE);
        brq_change_vitality(BRQ_INVERT_VALUE);
    }
    brq_draw_inventory_stats();
    text_flush_vram();
    brq_remove_selection();
    g_brq_item_use_mode = 0;
}
