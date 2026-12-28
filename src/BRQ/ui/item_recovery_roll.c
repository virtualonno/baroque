#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/bright.h"

void brq_roll_item_recovery(void)
{
    Uint16 column;
    Sint16 delta;

    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    column = text_draw_string(BRQ_MENU_TEXT(0xc), 3, 18, 0, 0);
    brq_refresh_equipment();
    if (BRQ_PLAYER->hp <= (Sint16)((Sint16)BRQ_PLAYER->hp_limit / 3)) {
        aaa_play_sfx(0xaa29, 0, NULL);
        text_draw_string(BRQ_MENU_TEXT(0x2c), column, 18, 0, 0);
        delta = 999;
        brq_change_hp(g_brq_objects, delta);
        brq_change_vitality(delta);
    } else {
        aaa_play_sfx(0xaa2a, 0, NULL);
        text_draw_string(BRQ_MENU_TEXT(0x34), column, 18, 0, 0);
        delta = BRQ_HALVE_VALUE;
        brq_change_hp(g_brq_objects, delta);
        brq_change_vitality(delta);
    }
    brq_draw_inventory_stats();
    brq_remove_selection();
    text_flush_vram();
    g_brq_item_script_result = 0;
}
