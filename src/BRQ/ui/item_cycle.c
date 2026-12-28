#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/bright.h"

/* 0607ab2c */
void brq_consume_with_notice(void)
{
    aaa_play_sfx(0x121, 0, 0);
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    text_draw_string(BRQ_MENU_TEXT(0x29c), 3, 18, 0, 0);
    brq_draw_inventory_stats();
    text_flush_vram();
    brq_remove_selection();
    brq_restore_item_hp_and_vitality(3);
    g_brq_item_use_mode = 0;
}

/* 0607abb0 */
void brq_reduce_hp_to_third(void)
{
    Sint16 lost;
    Uint16 column;

    aaa_play_sfx(0xaa2a, 0, 0);
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    lost = BRQ_PLAYER->hp;
    BRQ_PLAYER->hp /= 3;
    if (!BRQ_PLAYER->hp)
        BRQ_PLAYER->hp = 1;
    lost -= BRQ_PLAYER->hp;
    column = text_draw_string(BRQ_MENU_TEXT(4), 3, 18, 0, 0);
    brq_set_message_number(lost);
    text_draw_string(BRQ_MENU_TEXT(0x42), column, 18, 0, 0);
    brq_draw_inventory_stats();
    text_flush_vram();
    brq_remove_selection();
    g_brq_item_use_mode = 0;
}

/* 0607ac88 */
void brq_start_transformed_item_cycle(BrqInventorySlot *slot)
{
    brq_initialize_item(slot, slot->level);
    slot->flags |= BRQ_ITEM_IDENTIFIED;
    g_brq_overlay_state.work.item.cursor = 10;
    g_brq_overlay_state.work.item.active = 0;
    brq_restore_item_hp_and_vitality(3);
    g_brq_item_use_mode = 6;
    g_brq_overlay_state.delay.word = 1;
}
