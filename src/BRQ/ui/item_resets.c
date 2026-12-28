#include "baroque/brq_items.h"
#include "baroque/bright.h"

/* 06078948 */
void brq_reset_item_119(void)
{
    BrqInventorySlot *slot;

    aaa_play_sfx(0xaa10, 0, 0);
    slot = brq_find_item(0x0119, 1);
    slot->level = 0;
    slot->flags &= ~1UL;
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    text_draw_string(BRQ_MENU_TEXT(0x806), 3, 18, 0, 0);
    text_draw_string(BRQ_MENU_TEXT(0x28c), 3, 20, 0, 0);
    text_flush_vram();
    g_brq_item_cycle_delay = 100;
}

/* 060789e4 */
void brq_reset_item_30f(void)
{
    BrqInventorySlot *slot;

    aaa_play_sfx(0xaa10, 0, 0);
    slot = brq_find_item(0x030f, 1);
    slot->level = 0;
    slot->flags &= ~1UL;
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    text_draw_string(BRQ_MENU_TEXT(0xb3e), 3, 18, 0, 0);
    text_draw_string(BRQ_MENU_TEXT(0x28c), 3, 20, 0, 0);
    text_flush_vram();
    g_brq_item_cycle_delay = 100;
}
