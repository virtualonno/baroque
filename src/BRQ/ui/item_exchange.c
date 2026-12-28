#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/bright.h"

/* 0607961c */
void brq_transform_item(BrqInventorySlot *slot)
{
    brq_initialize_item(slot, slot->level);
    brq_show_transformed_item(slot);
    g_brq_item_script_result = 0;
}

/* 06079654 */
void brq_use_healing_item(BrqInventorySlot *slot)
{
    Uint16 amount, column;

    aaa_play_sfx(0xaa29, 0, 0);
    brq_refresh_equipment();
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    if ((Sint16)BRQ_PLAYER->hp_limit == BRQ_PLAYER->hp) {
        text_draw_string(BRQ_MENU_TEXT(0x29c), 3, 18, 0, 0);
    } else {
        amount = slot->level;
        brq_change_hp(g_brq_objects, amount);
        column = text_draw_string(BRQ_MENU_TEXT(4), 3, 18, 0, 0);
        brq_draw_item_amount(amount, column, 18);
    }
    brq_draw_inventory_stats();
    text_flush_vram();
    brq_remove_selection();
    g_brq_item_script_result = 0;
}

/* 06079734 */
void brq_transform_matching_item(BrqInventorySlot *source)
{
    BrqInventorySlot *slot = g_brq_inventory_slots;

    do {
        if (slot != source && slot->key == 0x704 && slot->level == source->level) {
            brq_initialize_item(slot, slot->level);
            slot->flags |= BRQ_ITEM_IDENTIFIED;
            brq_show_transformed_item(slot);
            break;
        }
    } while (++slot < g_brq_inventory_slots + BRQ_INVENTORY_SLOTS);
    g_brq_item_script_result = 5;
}

/* 060797b4 */
void brq_restore_saved_item(BrqInventorySlot *slot)
{
    Uint16 i;

    if (BRQ_PLAYER->pickup.key) {
        for (i = 0; i < sizeof(*slot); i++)
            ((Uint8 *)slot)[i] = ((Uint8 *)&g_brq_pickup_slot)[i];
        brq_show_transformed_item(slot);
    } else {
        brq_remove_item_with_notice();
    }
    g_brq_item_script_result = 0;
}
