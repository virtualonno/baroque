#include "baroque/brq_item_overlay.h"
#include "baroque/bright.h"

void brq_choose_item_target(void)
{
    Uint16 status;

    brq_item_info(g_brq_overlay_state.state.item.key);
    if (g_brq_pad_trigger & g_brq_cancel_button) {
        aaa_play_sfx(0xaa06, 0, NULL);
        g_brq_event_suspended = 0;
        g_brq_item_use_mode = 0;
        return;
    }
    status = brq_update_item_selection(&g_brq_overlay_state.work.item.cursor, 0x4000);
    if (status) {
        brq_clear_tile_rect(1, 12, 23, 26);
        text_reset_glyph_cursor(62);
        text_draw_string(BRQ_MENU_TEXT(0x4d8), 3, 18, 0, 0);
        text_flush_vram();
        g_brq_event_suspended = 0;
        g_brq_item_use_mode = 2;
    } else {
        brq_preview_inventory_item(g_brq_overlay_state.work.item.cursor, 0x4000);
    }
    text_flush_vram();
    BRQ_CONFIRM_INVENTORY_TARGET(status, g_brq_event_suspended = 0, g_brq_item_use_mode = 1);
}
