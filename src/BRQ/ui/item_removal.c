#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/bright.h"

void brq_remove_item_by_key(Uint16 key)
{
    Uint16 next, removed;
    Uint32 cursor;

    aaa_play_sfx(0x11c, 0, NULL);
    removed = brq_remove_inventory_item(key, 0);
    cursor = g_brq_item_cursor;
    if (removed < cursor) {
        next = cursor - 1;
        if ((next & 255) == 255) {
            if ((g_brq_item_cursor & 0xff00) == 0xa00)
                next = 9;
            else
                next = 10;
        }
        g_brq_item_cursor = next;
    }
}

/* 06078ae8 */
void brq_remove_item_11a(void)
{
    Uint16 column;

    brq_remove_item_by_key(0x11a);
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    column = text_draw_string(BRQ_MENU_TEXT(0x8ea), 3, 18, 0, 0);
    text_draw_string(BRQ_MENU_TEXT(0x26e), column, 18, 0, 0);
    text_flush_vram();
    g_brq_item_cycle_delay = 100;
}

/* 06078b60 */
void brq_remove_item_312(void)
{
    Uint16 column;

    brq_remove_item_by_key(0x312);
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    column = text_draw_string(BRQ_MENU_TEXT(0xbec), 3, 18, 0, 0);
    text_draw_string(BRQ_MENU_TEXT(0x26e), column, 18, 0, 0);
    text_flush_vram();
    g_brq_item_cycle_delay = 100;
}

/* 06078bd8 */
void brq_remove_item_40d(void)
{
    Uint16 column;

    brq_remove_item_by_key(0x40d);
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    column = text_draw_string(BRQ_MENU_TEXT(0xe3e), 3, 18, 0, 0);
    text_draw_string(BRQ_MENU_TEXT(0x26e), column, 18, 0, 0);
    text_flush_vram();
    g_brq_item_cycle_delay = 100;
}
