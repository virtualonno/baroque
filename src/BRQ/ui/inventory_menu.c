#include "baroque/brq_internal.h"
#include "baroque/bright.h"
#include "baroque/brq_items.h"
#include "baroque/brq_hud.h"
#include "inventory_scripts.inc"

/* The two inventory columns encode their starting slot in the high
 * byte and the row within that column in the low byte. */
void brq_restore_item_cursor(Uint16 removed)
{
    Uint16 saved, current;

    if ((g_brq_target_item_cursor & 255) >= 10) {
        g_brq_item_cursor = g_brq_target_item_cursor;
    } else {
        current = (g_brq_item_cursor & 255) + (g_brq_item_cursor >> 8);
        saved = (g_brq_target_item_cursor & 255) + (g_brq_target_item_cursor >> 8);
        if (current >= saved) {
            g_brq_item_cursor = g_brq_target_item_cursor;
        } else {
            if (removed) {
                saved--;
            }
            if (saved >= 10) {
                g_brq_item_cursor = 0xa00 | (saved - 10);
            } else {
                g_brq_item_cursor = saved;
            }
        }
    }
}

/* 060774dc */
void brq_identify_item(BrqInventorySlot *slot)
{
    aaa_play_sfx(0xaa0e, 0, 0);
    slot->flags |= BRQ_ITEM_IDENTIFIED;
    *(Uint8 *)&g_brq_item_cycle_delay = 0;
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    brq_draw_inventory_page(g_brq_item_cursor, 0);
    brq_draw_inventory_item_stats(slot, 0x8001);
    text_flush_vram();
    g_brq_item_cycle_delay = 100;
}

/* 06077568 */
void brq_draw_item_amount(Uint16 value, Uint16 x, Uint16 y)
{
    if (value == 999) {
        text_draw_string(BRQ_MENU_TEXT(0x2c), x, y, 0, 0);
    } else {
        brq_set_message_number(value);
        x = text_draw_string(g_brq_inventory_stat_separator, x, y, 0, 0);
        text_draw_string(BRQ_MENU_TEXT(0x26), x, y, 0, 0);
    }
}

/* 060775e0 */
void brq_show_item_message(Uint32 offset)
{
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    offset += (Uint32)BRQ_MENU_TEXT(0);
    text_draw_string((Uint8 *)offset, 3, 18, 0, 0);
    text_flush_vram();
}

/* 06077634 */
void brq_open_inventory(void)
{
    g_brq_event_pc = g_brq_script_open;
    g_brq_event_suspended = 0;
    if (!(BRQ_PLAYER->flags & 0x200000)) {
        g_brq_item_cursor = 0;
    }
    g_brq_overlay_state.state.word = 0;
    g_brq_overlay_state.work.selection = 0;
}
