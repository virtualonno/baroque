#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/brq_hud.h"
#include "baroque/bright.h"

/* 0605c760 */
void brq_update_overlay_text(void)
{
    BrqInventorySlot *slot;
    Uint16 i, index, flags;

    if ((g_brq_pads[0].trigger & 0x1000) || (g_brq_pads[0].analog_dir_trig & 1)) {
        if (g_brq_overlay_timer) {
            aaa_play_sfx(0xaa09, 0, NULL);
            g_brq_overlay_timer--;
        }
    } else if ((g_brq_pads[0].trigger & 0x2000) || (g_brq_pads[0].analog_dir_trig & 2)) {
        if (!g_brq_overlay_timer) {
            aaa_play_sfx(0xaa09, 0, NULL);
            g_brq_overlay_timer++;
        }
    }
    if (g_brq_pads[0].trigger & BRQ_PLAYER->buttons[2]) {
        aaa_play_sfx(0xaa06, 0, NULL);
        g_brq_overlay_state.update = brq_clear_text_overlay;
        return;
    }
    i = (g_brq_pads[0].held & 0xf000) | (g_brq_pads[0].analog_dir_held & 15);
    if (!i &&
        (g_brq_pads[0].trigger & (BRQ_PLAYER->buttons[1] | BRQ_PLAYER->buttons[0]))) {
        if (!g_brq_overlay_state.state.frame) {
            aaa_play_sfx(0xaa06, 0, NULL);
            g_brq_overlay_state.update = brq_clear_text_overlay;
            return;
        }
        aaa_play_sfx(0xaa05, 0, NULL);
        if (BRQ_PLAYER->equipped == 26) {
            slot = brq_find_item(0x11a, 1);
            slot->flags &= ~1;
            slot->flags |= 2;
            BRQ_PLAYER->equipped = 0;
        } else if (BRQ_PLAYER->equipped == 25 && (BRQ_PLAYER->floor & 0xf00) == 0x100) {
            slot = brq_find_item(0x119, 1);
            slot->flags |= 8;
        }
        if (BRQ_PLAYER->armor == 18) {
            slot = brq_find_item(0x312, 1);
            slot->flags &= ~1;
            slot->flags |= 2;
            BRQ_PLAYER->armor = 0;
        } else if (BRQ_PLAYER->armor == 15 && (BRQ_PLAYER->floor & 0xf00) == 0x100) {
            slot = brq_find_item(0x30f, 1);
            slot->flags |= 8;
        }
        if (BRQ_PLAYER->accessory == 13) {
            slot = brq_find_item(0x40d, 1);
            slot->flags &= ~1;
            slot->flags |= 2;
            BRQ_PLAYER->accessory = 0;
        }
        if (BRQ_PLAYER->condition == 9 && (BRQ_PLAYER->floor & 0xf00) == 0x100) {
            index = brq_count_active_items();
            if (index) {
                index = brq_random_range(0, index - 1);
                for (i = 0; i < BRQ_INVENTORY_SLOTS; i++) {
                    slot = &g_brq_inventory_slots[index];
                    if (slot->key) {
                        slot->flags |= 4;
                        break;
                    }
                    if (++index >= BRQ_INVENTORY_SLOTS)
                        index = 0;
                }
            }
        }
        if (brq_random_range(0, 255) <= 84) {
            index = brq_count_active_items();
            if (index) {
                index = brq_random_range(0, index - 1);
                for (i = 0; i < BRQ_INVENTORY_SLOTS; i++) {
                    slot = &g_brq_inventory_slots[index];
                    if (slot->key && slot->key == 0xd01 && !(slot->flags & 4)) {
                        slot->flags |= 8;
                        break;
                    }
                    if (++index >= BRQ_INVENTORY_SLOTS)
                        index = 0;
                }
            }
        }
        switch (g_brq_selected_item_key) {
        case 3: BRQ_PLAYER->flags |= 0x100; break;
        case 6: BRQ_PLAYER->flags |= 0x200; break;
        case 9: BRQ_PLAYER->flags |= 0x400; break;
        }
        brq_start_fade_out();
        return;
    }
    text_reset_glyph_cursor(0);
    switch (g_brq_selected_item_key) {
    case 3: index = 12; break;
    case 6: index = 7; break;
    case 9: index = 10; break;
    default: index = 13; break;
    }
    text_draw_string(g_brq_prompt_text[g_brq_overlay_state.state.text.index], index, 11, 0, 0);
    for (index = 0; index < 2; index++) {
        flags = 0;
        if (g_brq_overlay_state.state.frame == index)
            flags = 0x1000;
        text_draw_string(g_brq_prompt_responses[g_brq_overlay_state.state.text.index + index], 18, 14 + index * 2, flags, 0);
    }
    text_flush_vram();
}
