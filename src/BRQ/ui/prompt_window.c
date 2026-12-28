#include "baroque/brq_items.h"
#include "baroque/bright.h"

/* 06078c50 */
void brq_draw_item_prompt(void)
{
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    text_draw_string(BRQ_MENU_TEXT(0x3be), 3, 18, 0, 0);
    text_flush_vram();
}
