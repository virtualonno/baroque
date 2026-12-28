#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/bright.h"

void brq_cycle_negative_items(void)
{
    BrqInventorySlot *slot;
    Uint16 group, column;

    g_brq_item_cycle_delay = 100;
    if (brq_show_item_condition(BRQ_STATUS_EFFECT_10, 0, BRQ_ITEM_CONDITION_REMOVE)) {
        g_brq_item_script_selection = 1;
        return;
    }
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    slot = g_brq_inventory_slots;
    do {
        if (!slot->key)
            break;
        group = slot->key & 0xff00;
        if ((slot->flags & 0x1000) && (group == 0x500 || group == 0x600)) {
            aaa_play_sfx(0xaa11, 0, NULL);
            slot->flags &= ~0x1000;
            brq_draw_item_name(slot, 4, 14, 0x1000);
            column = text_draw_string(BRQ_MENU_TEXT(0x2e8), 3, 16, 0x1000, 0);
            text_draw_string(BRQ_MENU_TEXT(0x26), column, 16, 0x1000, 0);
            brq_draw_inventory_page(g_brq_item_cursor, 0);
            text_flush_vram();
            g_brq_item_script_selection = 1;
            return;
        }
    } while (++slot < g_brq_inventory_slots + BRQ_INVENTORY_SLOTS);
    slot = g_brq_inventory_slots;
    do {
        if (!slot->key)
            break;
        group = slot->key & 0xff00;
        if ((slot->flags & 1) && slot->level < 0 &&
            (group == 0x100 || group == 0x200 || group == 0x300)) {
            aaa_play_sfx(0xaa11, 0, NULL);
            slot->level = 0;
            brq_draw_inventory_item_stats(slot, BRQ_ITEM_IDENTIFIED);
            column = text_draw_string(BRQ_MENU_TEXT(0x2e2), 3, 18, 0x1000, 0);
            text_draw_string(BRQ_MENU_TEXT(0x26), column, 18, 0x1000, 0);
            brq_draw_inventory_page(g_brq_item_cursor, 0);
            brq_draw_inventory_stats();
            text_flush_vram();
            g_brq_item_script_selection = 1;
            return;
        }
    } while (++slot < g_brq_inventory_slots + BRQ_INVENTORY_SLOTS);
    brq_remove_selection();
    g_brq_item_script_selection = 0;
    g_brq_item_cycle_delay = 1;
}

void brq_cycle_unidentified_items(void)
{
    BrqInventorySlot *slot;

    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    slot = g_brq_inventory_slots;
    do {
        if (!slot->key)
            break;
        if (!(slot->flags & BRQ_ITEM_IDENTIFIED)) {
            void (*identify)(BrqInventorySlot *) = brq_identify_item;
            Uint8 *active = &g_brq_item_script_selection;
            Uint16 *timer = &g_brq_item_cycle_delay;

            identify(slot);
            *active = 1;
            *timer = 100;
            return;
        }
    } while (++slot < g_brq_inventory_slots + BRQ_INVENTORY_SLOTS);
    brq_remove_selection();
    g_brq_item_script_selection = 0;
    g_brq_item_cycle_delay = 1;
}

void brq_cycle_equipment_flags(void)
{
    BrqInventorySlot *slot;
    Uint16 group, column;

    g_brq_item_cycle_delay = 100;
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    slot = g_brq_inventory_slots;
    do {
        if (!slot->key)
            break;
        group = slot->key & 0xff00;
        if (!(slot->flags & 0x3000) && (group == 0x500 || group == 0x600) &&
            slot->key != 0x503 && slot->key != 0x604) {
            Uint16 row = 16;

            aaa_play_sfx(0xaa11, 0, NULL);
            brq_draw_item_name(slot, 4, 14, 0x1000);
            slot->flags |= 0x2000;
            column = text_draw_string(BRQ_MENU_TEXT(0x2e8), 3, row, 0x1000, 0);
            text_draw_string(BRQ_MENU_TEXT(0x2ec), column, row, 0x1000, 0);
            brq_draw_inventory_page(g_brq_item_cursor, 0);
            text_flush_vram();
            g_brq_item_script_selection = 1;
            return;
        }
    } while (++slot < g_brq_inventory_slots + BRQ_INVENTORY_SLOTS);
    slot = g_brq_inventory_slots;
    do {
        if (!slot->key)
            break;
        group = slot->key & 0xff00;
        if ((slot->flags & 0x2001) == 1 && (group == 0x100 || group == 0x300)) {
            aaa_play_sfx(0xaa11, 0, NULL);
            brq_draw_inventory_item_stats(slot, BRQ_ITEM_IDENTIFIED);
            slot->flags |= 0x2000;
            column = text_draw_string(BRQ_MENU_TEXT(0x2e2), 3, 18, 0x1000, 0);
            text_draw_string(BRQ_MENU_TEXT(0x2ec), column, 18, 0x1000, 0);
            brq_draw_inventory_page(g_brq_item_cursor, 0);
            brq_draw_inventory_stats();
            text_flush_vram();
            g_brq_item_script_selection = 1;
            return;
        }
    } while (++slot < g_brq_inventory_slots + BRQ_INVENTORY_SLOTS);
    brq_remove_selection();
    g_brq_item_script_selection = 0;
    g_brq_item_cycle_delay = 1;
}

/* 0607bc58 */
void brq_cycle_item_levels(void)
{
    BrqInventorySlot *source, *slot;

    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    source = brq_item_at_cursor(g_brq_item_cursor);
    for (slot = g_brq_overlay_state.work.next; slot < g_brq_inventory_slots + BRQ_INVENTORY_SLOTS; slot++) {
        if ((slot->key & 0xff00) == 0xc00) {
            brq_draw_inventory_item_stats(slot, BRQ_ITEM_IDENTIFIED);
            if (slot->level < 99) {
                aaa_play_sfx(0xaa0f, 0, NULL);
                slot->level += source->level;
                if (slot->level > 99) {
                    source->level = slot->level - 99;
                    slot->level = 99;
                }
                brq_set_message_number(source->level);
                text_draw_string(BRQ_MENU_TEXT(0x14c), 3, 16, 0x1000, 0);
            } else {
                text_draw_string(BRQ_MENU_TEXT(0x29c), 3, 18, 0, 0);
            }
            brq_draw_inventory_page(g_brq_item_cursor, 0);
            brq_draw_inventory_stats();
            text_flush_vram();
            g_brq_overlay_state.work.next = slot + 1;
            g_brq_overlay_state.delay.word = 100;
            g_brq_item_script_selection = 1;
            return;
        }
    }
    brq_remove_selection();
    g_brq_item_cycle_delay = 1;
    g_brq_item_script_selection = 0;
}

/* 0607bdb8 */
void brq_finish_condition_cycle(BrqInventorySlot *slot, Uint32 mask, Uint16 all)
{
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    mask &= g_brq_objects->flags;
    if (mask || (all && (BRQ_PLAYER->flags & 4))) {
        g_brq_saved_object_flags = mask;
        g_brq_condition_all = all;
        g_brq_item_use_mode = 7;
        g_brq_item_cycle_delay = 1;
    } else {
        aaa_play_sfx(0x121, 0, 0);
        text_draw_string(BRQ_MENU_TEXT(0x29c), 3, 18, 0, 0);
        g_brq_item_use_mode = 0;
        g_brq_item_cycle_delay = 100;
    }
    brq_draw_inventory_stats();
    text_flush_vram();
    brq_remove_selection();
}

/* 0607be8c */
void brq_use_matching_status_item(void)
{
    Uint32 mask = g_brq_objects->flags & g_brq_saved_object_flags;

    if (mask || (g_brq_condition_all && (BRQ_PLAYER->flags & 4))) {
        brq_show_item_condition(mask, g_brq_condition_all, BRQ_ITEM_CONDITION_REMOVE);
        g_brq_item_script_selection = 0;
        g_brq_item_cycle_delay = 100;
    } else {
        g_brq_item_script_selection = 1;
        g_brq_item_cycle_delay = 1;
    }
}
