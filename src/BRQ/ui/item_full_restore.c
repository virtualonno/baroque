#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/bright.h"

void brq_restore_from_item(BrqInventorySlot *slot)
{
    Uint16 amount, column;

    aaa_play_sfx(0xaa2b, 0, NULL);
    amount = *brq_item_info(slot->key)->targets;
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    column = text_draw_string(BRQ_MENU_TEXT(4), 3, 16, 0, 0);
    text_draw_string(BRQ_MENU_TEXT(0x2c), column, 16, 0, 0);
    column = text_draw_string(BRQ_MENU_TEXT(8), 3, 18, 0, 0);
    text_draw_string(BRQ_MENU_TEXT(0x2c), column, 18, 0, 0);
    column = text_draw_string(BRQ_MENU_TEXT(0x12), 3, 20, 0, 0);
    text_draw_string(BRQ_MENU_TEXT(0x2c), column, 20, 0, 0);
    column = text_draw_string(BRQ_MENU_TEXT(0x16), 3, 22, 0, 0);
    text_draw_string(BRQ_MENU_TEXT(0x2c), column, 22, 0, 0);
    brq_change_hp(g_brq_objects, amount);
    brq_change_vitality(amount);
    BRQ_PLAYER->strength += 999;
    BRQ_PLAYER->endurance += 999;
    brq_draw_inventory_stats();
    text_flush_vram();
    brq_restore_item_hp_and_vitality(3);
    g_brq_item_use_mode = 2;
}

/* 0607a708 */
void brq_check_unknown_items(BrqInventorySlot *source)
{
    BrqInventorySlot *slot = g_brq_inventory_slots;

    brq_restore_item_hp_and_vitality(3);
    do {
        if (slot->key && slot != source && !(slot->flags & BRQ_ITEM_IDENTIFIED)) {
            g_brq_item_use_mode = 3;
            g_brq_item_cycle_delay = 1;
            return;
        }
    } while (++slot < g_brq_inventory_slots + BRQ_INVENTORY_SLOTS);
    aaa_play_sfx(0x121, 0, 0);
    brq_show_item_message(0x2aa);
    brq_remove_selection();
    g_brq_item_use_mode = 0;
    g_brq_item_cycle_delay = 100;
}
