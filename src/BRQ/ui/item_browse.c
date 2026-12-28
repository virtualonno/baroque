#include "baroque/brq_internal.h"
#include "baroque/brq_item_overlay.h"
#include "baroque/bright.h"

void brq_browse_inventory(void)
{
    Uint16 index;

    if (g_brq_pad_trigger & BRQ_PLAYER->buttons[2]) {
        aaa_play_sfx(0xaa06, 0, NULL);
        g_brq_item_use_mode = 0;
        g_brq_event_suspended = 0;
        return;
    }
    brq_draw_inventory_stats();
    brq_update_item_selection(&g_brq_item_cursor, 0);
    brq_preview_inventory_item(g_brq_item_cursor, 0);
    text_flush_vram();
    if (g_brq_pad_trigger & BRQ_PLAYER->buttons[4]) {
        brq_sort_inventory();
        g_brq_item_use_mode = 2;
        g_brq_event_suspended = 0;
    } else if (g_brq_pad_trigger & (BRQ_PLAYER->buttons[1] | BRQ_PLAYER->buttons[0])) {
        index = g_brq_item_cursor & 255;
        if (index != 10) {
            aaa_play_sfx(0xaa05, 0, NULL);
            g_brq_overlay_state.state.item.frame = 0;
            g_brq_overlay_state.delay.byte = 0;
            g_brq_overlay_state.state.item.choice = 0;
            index += g_brq_item_cursor >> 8;
            g_brq_overlay_state.state.item.key = BRQ_PLAYER->inventory[index].key;
            g_brq_item_use_mode = 1;
            g_brq_event_suspended = 0;
        }
    }
}
