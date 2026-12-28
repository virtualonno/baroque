#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/bright.h"

/* 06079b64 */
void brq_transform_item_mode_3(BrqInventorySlot *slot)
{
    brq_initialize_item(slot, slot->level);
    brq_show_transformed_item(slot);
    g_brq_item_script_result = 3;
}

/* 06079b9c */
void brq_transform_item_mode_4(BrqInventorySlot *slot)
{
    brq_initialize_item(slot, slot->level);
    brq_show_transformed_item(slot);
    g_brq_item_script_result = 4;
}

/* 06079bd4 */
void brq_restore_item_fields(BrqInventorySlot *slot)
{
    if (slot->level) {
        slot->flags = slot->saved_flags;
        slot->key = slot->saved_key;
        slot->level = slot->saved_level;
        slot->kill_count = 0;
        slot->parasite = slot->saved_parasite;
        slot->attribute = slot->saved_attribute;
        brq_show_transformed_item(slot);
    } else {
        brq_remove_item_with_notice();
    }
    g_brq_item_script_result = 0;
}

/* 06079c48 */
void brq_use_wake_item(void)
{
    aaa_play_sfx(0x131, 0, 0);
    brq_wake_objects(1);
    brq_remove_selection();
    g_brq_item_script_result = 0;
}

/* 06079c84 */
void brq_transform_by_count(BrqInventorySlot *slot)
{
    if (slot->kill_count <= 5)
        slot->level = 0x90a;
    else if (slot->kill_count <= 10)
        slot->level = 0x601;
    else if (slot->kill_count <= 20)
        slot->level = 0x602;
    else if (slot->kill_count <= 30)
        slot->level = 0x603;
    else
        slot->level = 0x906;
    brq_transform_item(slot);
    g_brq_item_script_result = 0;
}

/* 06079cf8 */
void brq_distribute_random_item(BrqInventorySlot *source)
{
    Uint16 key = brq_random_item();
    BrqInventorySlot *slot;

    if (--source->level) {
        slot = g_brq_inventory_slots;
        do {
            if (!slot->key) {
                brq_initialize_item(slot, key);
                brq_show_transformed_item(slot);
                return;
            }
        } while (++slot < g_brq_inventory_slots + BRQ_INVENTORY_SLOTS);
    }
    brq_initialize_item(source, key);
    brq_show_transformed_item(source);
    g_brq_item_script_result = 1;
}

/* 06079d7c */
void brq_show_transformed_item(BrqInventorySlot *slot)
{
    slot->flags |= BRQ_ITEM_IDENTIFIED;
    aaa_play_sfx(0x11e, 0, 0);
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    text_draw_string(BRQ_MENU_TEXT(0x4ba), 3, 16, 0, 0);
    brq_draw_item_name(slot, 3, 18, 0);
    text_draw_string(BRQ_MENU_TEXT(0x4c2), 3, 20, 0, 0);
    text_flush_vram();
}
