#include "baroque/brq_item_overlay.h"
#include "baroque/bright.h"

void brq_choose_attribute_target(void)
{
    Uint16 status;

    brq_item_info(g_brq_overlay_state.state.item.key);
    if (g_brq_pads[0].trigger & BRQ_PLAYER->buttons[2]) {
        aaa_play_sfx(0xaa06, 0, NULL);
        g_brq_overlay_state.update = brq_check_item_launch;
        g_brq_item_use_mode = 0;
        g_brq_event_suspended = 0;
        return;
    }
    status = brq_update_item_selection(&g_brq_overlay_state.work.item.cursor, 0x8000);
    brq_preview_inventory_item(g_brq_overlay_state.work.item.cursor, 0x8000);
    if (status) {
        text_draw_string(BRQ_MENU_TEXT(0x3e8), 3, 16, 0, 0);
        g_brq_item_use_mode = 2;
        g_brq_event_suspended = 0;
    }
    text_flush_vram();
    BRQ_CONFIRM_INVENTORY_TARGET(status, g_brq_item_use_mode = 1, g_brq_event_suspended = 0);
}
