#include "baroque/brq_internal.h"
#include "baroque/brq_item_overlay.h"
#include "baroque/bright.h"

void brq_apply_selected_attribute(void)
{
    BrqInventorySlot *source = brq_item_at_cursor(g_brq_item_cursor);
    BrqInventorySlot *target = brq_item_at_cursor(g_brq_overlay_state.work.item.cursor);
    BrqItemInfo *info;
    Uint16 value;

    if (brq_check_attribute_action(source, target)) {
        if (source->key == 0x90c) {
            aaa_play_sfx(0xaa1f, 0, NULL);
            if (!g_brq_overlay_state.work.item.active) {
                value = BRQ_PLAYER->condition;
                BRQ_PLAYER->condition = 0;
            } else {
                value = target->parasite;
                target->parasite = 0;
            }
            value |= 0x900;
            info = brq_item_info(value);
            brq_clear_tile_rect(1, 12, 23, 26);
            text_reset_glyph_cursor(62);
            value = text_draw_string(BRQ_MENU_TEXT(*info->name), 3, 18, 0, 0);
            text_draw_string(BRQ_MENU_TEXT(0x4e4), value, 18, 0, 0);
            text_flush_vram();
            g_brq_item_script_result = 2;
        } else {
            if (source->key == 0x905)
                g_brq_item_script_result = 1;
            else
                g_brq_item_script_result = 0;
            aaa_play_sfx(0x122, 0, NULL);
            if (!g_brq_overlay_state.work.item.active)
                BRQ_PLAYER->condition = g_brq_overlay_state.state.item.key;
            else
                target->parasite = g_brq_overlay_state.state.item.key;
        }
        g_brq_item_identified = 0;
        if (source->flags & BRQ_ITEM_IDENTIFIED)
            g_brq_item_identified = 1;
        g_brq_item_script_selection = 0;
    } else {
        g_brq_item_script_selection = 1;
    }
}
