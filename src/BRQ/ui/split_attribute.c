#include "baroque/brq_internal.h"
#include "baroque/brq_item_overlay.h"
#include "baroque/bright.h"
#include "baroque/brq_items.h"

void brq_split_item_attribute(void)
{
    BrqInventorySlot *src, *dst;
    Uint16 column;

    src = brq_item_at_cursor(g_brq_item_cursor);
    dst = brq_item_at_cursor(g_brq_target_item_cursor);
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    column = brq_draw_item_name(dst, 3, 16, 0);
    text_draw_string(BRQ_MENU_TEXT(0x260), column, 16, 0, 0);
    if (dst->key == 0xd15) {
        dst->level += src->level;
    } else {
        dst->level = src->level + 1;
        dst->key = src->key;
        dst->attribute = src->attribute;
        dst->attributes = src->attributes;
        dst->hp_bonus = src->hp_bonus;
        dst->vitality_bonus = src->vitality_bonus;
        dst->attack_bonus = src->attack_bonus;
        dst->defense_bonus = src->defense_bonus;
        dst->luck_bonus = src->luck_bonus;
    }
    if (dst->level > 10) {
        brq_initialize_item(src, 0xd07);
        brq_initialize_item(dst, 0xd08);
        dst->attribute = src->key;
        dst->key = src->key;
        dst->attributes |= src->attributes;
        dst->hp_bonus += src->hp_bonus;
        dst->vitality_bonus += src->vitality_bonus;
        dst->attack_bonus += src->attack_bonus + 3;
        dst->defense_bonus += src->defense_bonus + 3;
        dst->luck_bonus += src->luck_bonus;
        dst->flags |= BRQ_ITEM_IDENTIFIED;
        text_draw_string(BRQ_MENU_TEXT(0x404), 3, 18, 0, 0);
    } else {
        brq_set_message_number(dst->level);
        text_draw_string(BRQ_MENU_TEXT(0x3f4), 3, 18, 0, 0);
    }
    text_flush_vram();
    aaa_play_sfx(0x111, 0, NULL);
}

void brq_identify_overlay_slot(void)
{
    brq_item_at_cursor(g_brq_target_item_cursor)->flags |= BRQ_ITEM_IDENTIFIED;
    brq_draw_inventory_page(g_brq_target_item_cursor, BRQ_ITEM_IDENTIFIED);
    brq_preview_inventory_item(g_brq_target_item_cursor, 0xd12);
    text_flush_vram();
    aaa_play_sfx(0xaa0e, 0, 0);
}
