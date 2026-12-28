#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/bright.h"

void brq_use_full_restore(BrqInventorySlot *slot)
{
    Uint16 column;

    aaa_play_sfx(0xaa11, 0, NULL);
    brq_item_info(slot->key);
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    brq_refresh_equipment();
    column = text_draw_string(BRQ_MENU_TEXT(4), 3, 16, 0, 0);
    text_draw_string(BRQ_MENU_TEXT(0x2c), column, 16, 0, 0);
    brq_change_hp(g_brq_objects, BRQ_PLAYER->hp_limit - BRQ_PLAYER->hp);
    column = text_draw_string(BRQ_MENU_TEXT(8), 3, 18, 0, 0);
    text_draw_string(BRQ_MENU_TEXT(0x2c), column, 18, 0, 0);
    brq_change_vitality(BRQ_PLAYER->vitality_limit - BRQ_PLAYER->vitality);
    g_brq_saved_object_flags = g_brq_objects->flags & 0x40000000;
    if (g_brq_saved_object_flags) {
        g_brq_condition_all = 0;
        g_brq_item_use_mode = 7;
    } else {
        g_brq_item_use_mode = 0;
    }
    brq_draw_inventory_stats();
    text_flush_vram();
    brq_remove_selection();
    g_brq_item_cycle_delay = 100;
}
