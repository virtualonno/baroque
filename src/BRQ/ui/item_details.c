#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/bright.h"

/* 06077e8c */
void brq_tick_item_message(void)
{
    g_brq_item_cycle_delay--;
    if (g_brq_pad_trigger)
        g_brq_item_cycle_delay = 0;
    if (!g_brq_item_cycle_delay)
        g_brq_event_suspended = 0;
}

/* 06077ec8 */
void brq_clear_inventory_marks(void)
{
    BrqInventorySlot *slot;

    aaa_play_sfx(0xaa0a, 0, 0);
    slot = g_brq_inventory_slots;
    do {
        if (slot->flags & 1)
            slot->flags &= ~1UL;
    } while (++slot < g_brq_inventory_slots + BRQ_INVENTORY_SLOTS);
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    brq_draw_inventory_page(g_brq_item_cursor, 0);
    text_draw_string(BRQ_MENU_TEXT(0x3a0), 3, 18, 0, 0);
    brq_draw_inventory_stats();
    text_flush_vram();
    g_brq_item_cycle_delay = 100;
}

/* 06077f70 */
void brq_use_lethal_item(void)
{
    Uint16 column;

    aaa_play_sfx(0xaa2a, 0, 0);
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    column = text_draw_string(BRQ_MENU_TEXT(4), 3, 18, 0, 0);
    text_draw_string(BRQ_MENU_TEXT(0x34), column, 18, 0, 0);
    brq_change_hp(g_brq_objects, -32768);
    text_flush_vram();
    brq_draw_inventory_stats();
    g_brq_item_cycle_delay = 100;
}

/* 0607800c */
void brq_apply_item_status(void)
{
    if (brq_apply_status(g_brq_objects, 0x10000000) & 0x10000000) {
        brq_clear_tile_rect(1, 12, 23, 26);
        text_reset_glyph_cursor(62);
        text_draw_string(BRQ_MENU_TEXT(0x2c0), 3, 18, 0, 0);
        text_flush_vram();
        g_brq_item_cycle_delay = 100;
    } else {
        g_brq_item_cycle_delay = 1;
    }
}

/* 06078088 */
void brq_identify_selected_item(void)
{
    brq_identify_item(brq_item_at_cursor(g_brq_item_cursor));
}
