#include "baroque/brq_internal.h"
#include "baroque/bright.h"
#include "baroque/brq_items.h"
#include "baroque/brq_hud.h"

/* The menu dispatch table is indexed by the low byte of the class 0x0c key
 * minus one. Numbered actions use the key suffix. HP costs leave at least one
 * point; the charge is spent separately. */
void brq_item_hp_cost_1(BrqInventorySlot *slot)
{
    Uint16 cost;
    Uint16 x;

    aaa_play_sfx(0xaa27, 0, 0);
    if (BRQ_PLAYER->hp > 10) {
        cost = 10;
    } else {
        cost = BRQ_PLAYER->hp - 1;
    }
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    text_draw_string(BRQ_MENU_TEXT(0x1fe), 3, 16, 0, 0);
    if (cost) {
        brq_set_message_number(cost);
        x = text_draw_string(BRQ_MENU_TEXT(0x52), 3, 18, 0, 0);
        text_draw_string(BRQ_MENU_TEXT(0x46), x, 18, 0, 0);
    }
    brq_change_hp(g_brq_objects, -cost);
    brq_restore_item_vitals(2);
    text_flush_vram();
    g_brq_item_script_selection = 0;
    g_brq_item_cycle_delay = 100;
}

/* 0607c7fc */
void brq_item_hp_cost_2(BrqInventorySlot *slot)
{
    Uint16 cost;
    Uint16 x;

    aaa_play_sfx(0xaa27, 0, 0);
    if (BRQ_PLAYER->hp > 15) {
        cost = 15;
    } else {
        cost = BRQ_PLAYER->hp - 1;
    }
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    text_draw_string(BRQ_MENU_TEXT(0x1fe), 3, 16, 0, 0);
    if (cost) {
        brq_set_message_number(cost);
        x = text_draw_string(BRQ_MENU_TEXT(0x52), 3, 18, 0, 0);
        text_draw_string(BRQ_MENU_TEXT(0x46), x, 18, 0, 0);
    }
    brq_change_hp(g_brq_objects, -cost);
    brq_restore_item_vitals(2);
    text_flush_vram();
    g_brq_item_script_selection = 0;
    g_brq_item_cycle_delay = 100;
}

/* 0607c8e4 */
void brq_item_hp_cost_3(BrqInventorySlot *slot)
{
    Uint16 cost;
    Uint16 x;

    aaa_play_sfx(0xaa27, 0, 0);
    if (BRQ_PLAYER->hp > 10) {
        cost = 10;
    } else {
        cost = BRQ_PLAYER->hp - 1;
    }
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    text_draw_string(BRQ_MENU_TEXT(0x1fe), 3, 16, 0, 0);
    if (cost) {
        brq_set_message_number(cost);
        x = text_draw_string(BRQ_MENU_TEXT(0x52), 3, 18, 0, 0);
        text_draw_string(BRQ_MENU_TEXT(0x46), x, 18, 0, 0);
    }
    brq_change_hp(g_brq_objects, -cost);
    brq_restore_item_vitals(2);
    text_flush_vram();
    g_brq_item_script_selection = 0;
    g_brq_item_cycle_delay = 100;
}

void brq_item_grant_element_resist(BrqInventorySlot *slot)
{
    aaa_play_sfx(0x10f, 0, 0);
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    text_draw_string(BRQ_MENU_TEXT(0x506), 3, 16, 0, 0);
    text_flush_vram();
    BRQ_PLAYER->element_resist_timer = 1600;
    brq_restore_item_vitals(3);
    g_brq_item_script_selection = 0;
    g_brq_item_cycle_delay = 100;
}

void brq_item_grant_exp_boost(BrqInventorySlot *slot)
{
    aaa_play_sfx(0x10f, 0, 0);
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    text_draw_string(BRQ_MENU_TEXT(0x4f2), 3, 16, 0, 0);
    text_flush_vram();
    BRQ_PLAYER->exp_boost_timer = 1200;
    brq_restore_item_vitals(3);
    g_brq_item_script_selection = 0;
    g_brq_item_cycle_delay = 100;
}

/* 0607cadc */
void brq_item_status_7(BrqInventorySlot *slot)
{
    if (!brq_show_item_condition(BRQ_STATUS_EFFECT_01, 0, BRQ_ITEM_CONDITION_APPLY)) {
        aaa_play_sfx(0x10f, 0, 0);
    }
    brq_restore_item_vitals(3);
    g_brq_item_script_selection = 0;
    g_brq_item_cycle_delay = 100;
}

/* 0607cb30 */
void brq_item_status_8(BrqInventorySlot *slot)
{
    if (!brq_show_item_condition(BRQ_STATUS_EFFECT_02, 0, BRQ_ITEM_CONDITION_APPLY)) {
        aaa_play_sfx(0x10f, 0, 0);
    }
    brq_restore_item_vitals(3);
    g_brq_item_script_selection = 0;
    g_brq_item_cycle_delay = 100;
}

/* 0607cb84 */
void brq_item_status_9(BrqInventorySlot *slot)
{
    if (!brq_show_item_condition(BRQ_STATUS_EFFECT_04, 0, BRQ_ITEM_CONDITION_APPLY)) {
        aaa_play_sfx(0x10f, 0, 0);
    }
    brq_restore_item_vitals(3);
    g_brq_item_script_selection = 0;
    g_brq_item_cycle_delay = 100;
}

/* 0607cbd8 */
void brq_item_status_10(BrqInventorySlot *slot)
{
    if (!brq_show_item_condition(BRQ_STATUS_EFFECT_08, 0, BRQ_ITEM_CONDITION_APPLY)) {
        aaa_play_sfx(0x10f, 0, 0);
    }
    brq_restore_item_vitals(3);
    g_brq_item_script_selection = 0;
    g_brq_item_cycle_delay = 100;
}

/* 0607cc2c */
void brq_item_status_11(BrqInventorySlot *slot)
{
    if (!brq_show_item_condition(BRQ_STATUS_EFFECT_10, 0, BRQ_ITEM_CONDITION_APPLY)) {
        aaa_play_sfx(0x10f, 0, 0);
    }
    brq_restore_item_vitals(3);
    g_brq_item_script_selection = 0;
    g_brq_item_cycle_delay = 100;
}

/* 0607cc80 */
void brq_item_status_12(BrqInventorySlot *slot)
{
    if (!brq_show_item_condition(BRQ_STATUS_EFFECT_20, 0, BRQ_ITEM_CONDITION_APPLY)) {
        aaa_play_sfx(0x10f, 0, 0);
    }
    brq_restore_item_vitals(3);
    g_brq_item_script_selection = 0;
    g_brq_item_cycle_delay = 100;
}

/* 0607ccd4 */
void brq_item_status_13(BrqInventorySlot *slot)
{
    if (!brq_show_item_condition(BRQ_STATUS_EFFECT_40, 0, BRQ_ITEM_CONDITION_APPLY)) {
        aaa_play_sfx(0x10f, 0, 0);
    }
    brq_restore_item_vitals(3);
    g_brq_item_script_selection = 0;
    g_brq_item_cycle_delay = 100;
}

/* 0607cd28 */
void brq_item_status_14(BrqInventorySlot *slot)
{
    if (!brq_show_item_condition(BRQ_STATUS_EFFECT_10, 0, BRQ_ITEM_CONDITION_APPLY)) {
        aaa_play_sfx(0x10f, 0, 0);
    }
    brq_restore_item_vitals(3);
    g_brq_item_script_selection = 0;
    g_brq_item_cycle_delay = 100;
}

void brq_item_grant_status_guard(BrqInventorySlot *slot)
{
    Uint16 x;

    aaa_play_sfx(0x10f, 0, 0);
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    x = text_draw_string(BRQ_MENU_TEXT(0x4fc), 3, 16, 0, 0);
    text_draw_string(BRQ_MENU_TEXT(0x502), x, 16, 0, 0);
    text_flush_vram();
    brq_show_status_guard(g_brq_objects);
    BRQ_PLAYER->status_guard_timer = 300;
    brq_restore_item_vitals(3);
    g_brq_item_script_selection = 0;
    g_brq_item_cycle_delay = 100;
}

void brq_item_grant_silence(BrqInventorySlot *slot)
{
    aaa_play_sfx(0x10f, 0, 0);
    aaa_audio_duck_bgm();
    BRQ_PLAYER->silence_timer = 1200;
    brq_restore_item_vitals(3);
    g_brq_item_script_selection = 0;
    g_brq_item_cycle_delay = 1;
}

/* 0607ce84 */
void brq_item_leave_one_hp(BrqInventorySlot *slot)
{
    Sint16 cost;

    aaa_play_sfx(0xaa2a, 0, 0);
    cost = BRQ_PLAYER->hp - 1;
    brq_change_hp(g_brq_objects, -cost);
    brq_restore_item_vitals(2);
    g_brq_item_script_selection = 0;
    g_brq_item_cycle_delay = 1;
}

/* 0607cee4 */
void brq_item_spawn_actor(BrqInventorySlot *slot)
{
    aaa_play_sfx(0x127, 0, 0);
    brq_spawn_actor(g_brq_objects);
    brq_restore_item_vitals(3);
    g_brq_item_script_selection = 0;
    g_brq_item_cycle_delay = 1;
}

/* 0607cf30 */
void brq_item_effect_22(BrqInventorySlot *slot)
{
    brq_scan_sweeping_effects();
    brq_restore_item_vitals(3);
    g_brq_item_script_selection = 2;
}

/* 0607cf5c */
void brq_item_effect_23(BrqInventorySlot *slot)
{
    brq_spawn_at_player();
    brq_restore_item_vitals(3);
    g_brq_item_script_selection = 2;
}

/* 0607cf88 */
void brq_pay_to_identify(BrqInventorySlot *slot)
{
    Sint16 cost;
    Uint16 x;

    aaa_play_sfx(0xaa27, 0, 0);
    if (BRQ_PLAYER->hp > 20) {
        cost = 20;
    } else {
        cost = BRQ_PLAYER->hp - 1;
    }
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    text_draw_string(BRQ_MENU_TEXT(0x1fe), 3, 16, 0, 0);
    if (cost) {
        brq_set_message_number(cost);
        x = text_draw_string(BRQ_MENU_TEXT(0x52), 3, 18, 0, 0);
        text_draw_string(BRQ_MENU_TEXT(0x46), x, 18, 0, 0);
    }
    brq_change_hp(g_brq_objects, -cost);
    brq_restore_item_vitals(2);
    brq_draw_inventory_stats();
    text_flush_vram();
    g_brq_item_cycle_delay = 100;
    slot = g_brq_inventory_slots;
    while (slot->key) {
        if (!(slot->flags & BRQ_ITEM_IDENTIFIED)) {
            g_brq_item_script_selection = 1;
            return;
        }
        if (++slot >= &g_brq_inventory_slots[BRQ_INVENTORY_SLOTS]) {
            break;
        }
    }
    g_brq_item_script_selection = 3;
}
