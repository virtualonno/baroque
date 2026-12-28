#include "baroque/brq_items.h"
#include "baroque/bright.h"

/* 0607befc */
void brq_show_selected_item_name(void)
{
    BrqItemInfo *info;
    Uint16 column;

    aaa_play_sfx(0xaa0e, 0, 0);
    info = brq_item_info(brq_item_at_cursor(g_brq_item_cursor)->key);
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    column = text_draw_string(BRQ_MENU_TEXT(0x136), 3, 18, 0, 0);
    column = text_draw_string(BRQ_MENU_TEXT(*info->name), column, 18, 0, 0);
    text_draw_string(BRQ_MENU_TEXT(0x13c), column, 18, 0, 0);
    text_flush_vram();
    g_brq_item_cycle_delay = 100;
}
