#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/bright.h"

void brq_check_item_launch(void)
{
    Sint16 held;

    if (g_brq_pads[0].trigger & g_brq_cancel_button) {
        aaa_play_sfx(0xaa06, 0, NULL);
        g_brq_item_choice = 3;
        g_brq_event_suspended = 0;
        return;
    } else {
        if ((g_brq_pads[0].trigger & 0x1000) || (g_brq_pads[0].analog_dir_trig & 1)) {
            aaa_play_sfx(0xaa09, 0, NULL);
            if (g_brq_item_choice)
                g_brq_item_choice--;
            else
                g_brq_item_choice = 2;
        } else if ((g_brq_pads[0].trigger & 0x2000) || (g_brq_pads[0].analog_dir_trig & 2)) {
            aaa_play_sfx(0xaa09, 0, NULL);
            g_brq_item_choice = g_brq_item_choice < 2 ? g_brq_item_choice + 1 : 0;
        }
        held = g_brq_pads[0].held;
        held &= 0xf000;
        if (!((g_brq_pads[0].analog_dir_held & 15) | held) &&
            (g_brq_pads[0].trigger & (BRQ_PLAYER->buttons[1] | BRQ_PLAYER->buttons[0]))) {
            g_brq_event_suspended = 0;
            return;
        }
    }
    brq_draw_item_choices(g_brq_item_choice);
    text_flush_vram();
}

void brq_prepare_item_launch(void)
{
    BrqInventorySlot *slot;
    BrqObject *item;

    g_brq_item_use_mode = 0;
    g_brq_item_script_selection = 0;
    slot = brq_item_at_cursor(g_brq_item_cursor);
    if (slot->flags & 1) {
        if (slot->key == 0x310 || slot->key == 0x40c) {
            g_brq_item_use_mode = 1;
            return;
        }
        if (slot->parasite == 11) {
            g_brq_item_use_mode = 2;
            return;
        }
        if (slot->key == 0x119 && slot->level) {
            g_brq_item_script_selection = 1;
        } else if (slot->key == 0x11a) {
            g_brq_item_script_selection = 2;
            return;
        } else if (slot->key == 0x30f && slot->level) {
            g_brq_item_script_selection = 3;
        } else if (slot->key == 0x312) {
            g_brq_item_script_selection = 4;
            return;
        } else if (slot->key == 0x40d) {
            g_brq_item_script_selection = 5;
            return;
        }
    }
    item = brq_spawn_selected_item(brq_setup_item_launch, g_brq_item_cursor);
    if (item) {
        item->state = 1;
        item->param = g_brq_item_choice - 1;
        if (!item->param && (slot->key & 0xff00) == 0xc00) {
            brq_object_stats(item)->amount = 1;
            if (--slot->level == 0)
                brq_remove_selection();
        } else {
            brq_remove_selection();
        }
        brq_draw_inventory_stats();
    } else {
        g_brq_item_use_mode = 3;
    }
}
