#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/bright.h"
#include "baroque/brq_item_overlay.h"

void brq_equip_attribute(void)
{
    BrqInventorySlot *slot;
    Uint16 i;
    Uint32 *backup, *to;
    Uint16 last_word;

    aaa_play_sfx(0xaa13, 0, NULL);
    slot = brq_item_at_cursor(g_brq_item_cursor);
    if (BRQ_PLAYER->attribute_id) {
        g_brq_previous_attribute = BRQ_PLAYER->attribute_id;
        i = 0;
        last_word = sizeof(g_brq_attribute_backup) / sizeof(g_brq_attribute_backup[0]) - 1;
        backup = g_brq_attribute_backup;
        do {
            to = &backup[i];
            *to = BRQ_PLAYER->attribute_header[i];
        } while (++i <= last_word);
        g_brq_item_script_selection = 0;
    } else {
        g_brq_item_script_selection = 1;
    }
    if (slot->attribute)
        BRQ_PLAYER->attribute_id = slot->attribute;
    else
        BRQ_PLAYER->attribute_id = slot->key;
    BRQ_PLAYER->attributes = slot->attributes;
    BRQ_PLAYER->attr_hp_bonus = slot->hp_bonus;
    BRQ_PLAYER->attr_vitality_bonus = slot->vitality_bonus;
    BRQ_PLAYER->attr_attack_bonus = slot->attack_bonus;
    BRQ_PLAYER->attr_defense_bonus = slot->defense_bonus;
    BRQ_PLAYER->attr_luck_bonus = slot->luck_bonus;
    if (BRQ_PLAYER->attributes & 0x200)
        brq_show_item_condition(BRQ_STATUS_EFFECT_01, 0, BRQ_ITEM_CONDITION_REMOVE);
    if (BRQ_PLAYER->attributes & 0x400)
        brq_show_item_condition(BRQ_STATUS_EFFECT_02, 0, BRQ_ITEM_CONDITION_REMOVE);
    if (BRQ_PLAYER->attributes & 0x800)
        brq_show_item_condition(BRQ_STATUS_EFFECT_04, 0, BRQ_ITEM_CONDITION_REMOVE);
    if (BRQ_PLAYER->attributes & 0x1000)
        brq_show_item_condition(BRQ_STATUS_EFFECT_08, 0, BRQ_ITEM_CONDITION_REMOVE);
    if (BRQ_PLAYER->attributes & 0x2000)
        brq_show_item_condition(BRQ_STATUS_EFFECT_10, 0, BRQ_ITEM_CONDITION_REMOVE);
    if (BRQ_PLAYER->attributes & 0x4000)
        brq_show_item_condition(BRQ_STATUS_EFFECT_20, 0, BRQ_ITEM_CONDITION_REMOVE);
    if (BRQ_PLAYER->attributes & 0x8000)
        brq_show_item_condition(BRQ_STATUS_EFFECT_40, 0, BRQ_ITEM_CONDITION_REMOVE);
}

void brq_identify_cursor_slot(void)
{
    brq_item_at_cursor(g_brq_item_cursor)->flags |= BRQ_ITEM_IDENTIFIED;
    brq_draw_inventory_page(g_brq_item_cursor, BRQ_ITEM_IDENTIFIED);
    brq_preview_inventory_item(g_brq_item_cursor, 0xd12);
    text_flush_vram();
    aaa_play_sfx(0xaa0e, 0, 0);
}

void brq_show_embedded_item(void)
{
    BrqInventorySlot *slot;
    Uint16 column;

    brq_item_at_cursor(g_brq_item_cursor);
    slot = brq_item_at_cursor(g_brq_target_item_cursor);
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    brq_draw_item_name(slot, 4, 14, 0x1000);
    column = text_draw_string(BRQ_MENU_TEXT(0x44c), 3, 18, 0, 0);
    text_draw_string(BRQ_MENU_TEXT(*brq_item_info(slot->level)->name), column, 18, 0, 0);
    switch (slot->key & 0xff) {
    case 19:
        text_draw_string(BRQ_MENU_TEXT(0x48a), 3, 20, 0, 0);
        break;
    case 20:
        text_draw_string(BRQ_MENU_TEXT(0x4a2), 3, 20, 0, 0);
        break;
    default:
        if (slot->script_result)
            text_draw_string(BRQ_MENU_TEXT(0x462), 3, 20, 0, 0);
        break;
    }
    text_flush_vram();
    aaa_play_sfx(0xaa0e, 0, 0);
}

void brq_clear_item_script_result(void)
{
    BrqInventorySlot *slot = brq_item_at_cursor(g_brq_target_item_cursor);

    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    text_draw_string(BRQ_MENU_TEXT(0x454), 3, 18, 0, 0);
    slot->script_result = 0;
    text_flush_vram();
    aaa_play_sfx(0xaa0e, 0, 0);
}

void brq_apply_equipped_attribute(void)
{
    BrqInventorySlot *src, *dst;
    Uint16 column;

    src = brq_item_at_cursor(g_brq_item_cursor);
    dst = brq_item_at_cursor(g_brq_target_item_cursor);
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    column = brq_draw_item_name(src, 3, 16, 0);
    text_draw_string(BRQ_MENU_TEXT(0x260), column, 16, 0, 0);
    if (src->key == 0xd15)
        dst->level += src->level;
    else
        dst->level++;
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

void brq_exchange_item_attribute(void)
{
    BrqInventorySlot *src = brq_item_at_cursor(g_brq_item_cursor);
    BrqInventorySlot *dst = brq_item_at_cursor(g_brq_overlay_state.work.item.cursor);
    Uint16 key = dst->key;
    Uint32 mask;
    Uint16 attribute = dst->attribute;
    mask = dst->attributes;

    if (src->stored_attribute)
        dst->key = 0xd00 | src->stored_attribute;
    else
        brq_initialize_item(dst, 0xd00 | brq_random_range(2, 17));
    dst->attribute = src->attribute;
    dst->flags = src->flags | BRQ_ITEM_IDENTIFIED;
    dst->attributes = src->attributes;
    dst->hp_bonus = src->hp_bonus;
    dst->vitality_bonus = src->vitality_bonus;
    dst->attack_bonus = src->attack_bonus;
    dst->defense_bonus = src->defense_bonus;
    dst->luck_bonus = src->luck_bonus;
    src->attribute = attribute;
    src->attributes = mask;
    src->key = key;
    brq_draw_inventory_page(g_brq_overlay_state.work.item.cursor, BRQ_ITEM_IDENTIFIED);
    brq_show_item_message(0x41a);
    aaa_play_sfx(0xaa14, 0, 0);
}

void brq_reveal_attribute_item(void)
{
    BrqInventorySlot *slot = brq_item_at_cursor(g_brq_target_item_cursor);

    if (slot->stored_attribute)
        slot->key = 0xd00 | slot->stored_attribute;
    else
        brq_initialize_item(slot, 0xd00 | brq_random_range(2, 17));
    slot->flags |= BRQ_ITEM_IDENTIFIED;
    brq_draw_inventory_page(g_brq_target_item_cursor, BRQ_ITEM_IDENTIFIED);
    brq_show_item_message(0x41a);
    aaa_play_sfx(0xaa14, 0, 0);
}

void brq_merge_attributes(void)
{
    BrqInventorySlot *src, *dst;
    Uint16 i;

    aaa_play_sfx(0xaa13, 0, 0);
    src = brq_item_at_cursor(g_brq_item_cursor);
    dst = brq_item_at_cursor(g_brq_overlay_state.work.item.cursor);
    if (dst->attribute) {
        g_brq_previous_attribute = dst->attribute;
        for (i = 0; i < 8; i++) {
            Uint32 *word = (Uint32 *)dst;
            word += i;
            g_brq_attribute_backup[i] = word[2];
        }
        g_brq_item_script_selection = 0;
    } else {
        g_brq_item_script_selection = 1;
    }
    if (src->attribute || !dst->attribute) {
        dst->attribute = src->key;
        if ((src->key & 0xff) != 0x16)
            dst->key = src->key;
    } else {
        dst->attribute = dst->key;
    }
    dst->attributes |= src->attributes;
    dst->hp_bonus += src->hp_bonus;
    if (dst->hp_bonus > 999)
        dst->hp_bonus = 999;
    dst->vitality_bonus += src->vitality_bonus;
    if (dst->vitality_bonus > 999)
        dst->vitality_bonus = 999;
    dst->attack_bonus += src->attack_bonus;
    if (dst->attack_bonus > 99)
        dst->attack_bonus = 99;
    dst->defense_bonus += src->defense_bonus;
    if (dst->defense_bonus > 99)
        dst->defense_bonus = 99;
    dst->luck_bonus += src->luck_bonus;
    if (dst->luck_bonus > 99)
        dst->luck_bonus = 99;
}

void brq_copy_attributes(void)
{
    BrqInventorySlot *src, *dst;
    Uint16 i;

    aaa_play_sfx(0xaa13, 0, 0);
    src = brq_item_at_cursor(g_brq_item_cursor);
    dst = brq_item_at_cursor(g_brq_overlay_state.work.item.cursor);
    if (dst->attribute) {
        for (i = 0; i < 8; i++) {
            Uint32 *word = (Uint32 *)dst;
            word += i;
            g_brq_attribute_backup[i] = word[2];
        }
        g_brq_item_script_selection = 0;
    } else {
        g_brq_item_script_selection = 1;
    }
    if (src->attribute)
        dst->attribute = src->attribute;
    else
        dst->attribute = src->key;
    dst->attributes = src->attributes;
    dst->hp_bonus = src->hp_bonus;
    dst->vitality_bonus = src->vitality_bonus;
    dst->attack_bonus = src->attack_bonus;
    dst->defense_bonus = src->defense_bonus;
    dst->luck_bonus = src->luck_bonus;
}

void brq_restore_item_payload(void)
{
    BrqInventorySlot *slot = brq_item_at_cursor(g_brq_item_cursor);
    Uint16 i;

    for (i = 0; i < 8; i++) {
        Uint32 *word = (Uint32 *)slot;
        word += i;
        word[2] = g_brq_attribute_backup[i];
    }
    slot->parasite = 0;
    slot->key = 0x0d18;
    slot->stored_attribute = slot->attribute;
    brq_show_item_message(0x3da);
    brq_restore_item_cursor(0);
}
