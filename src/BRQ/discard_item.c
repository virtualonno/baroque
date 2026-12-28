#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/bright.h"

/* 0607e0d8 */
void brq_discard_selected_item(void)
{
    brq_remove_selection();
    brq_restore_item_cursor(1);
}

/* 0607e0f8 */
void brq_show_selection_notice(void)
{
    BrqInventorySlot *slot = brq_item_at_cursor(g_brq_item_cursor);
    Uint16 column;

    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    column = brq_draw_item_name(slot, 3, 18, 0);
    text_draw_string(BRQ_MENU_TEXT(0x3cc), column, 18, 0, 0);
    text_flush_vram();
}
