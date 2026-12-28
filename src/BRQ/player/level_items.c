#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/bright.h"

void brq_use_level_up_item(void)
{
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    if (BRQ_PLAYER->level < 99) {
        BRQ_PLAYER->score = BRQ_PLAYER->next_level_score;
        brq_level_up();
        text_draw_string(BRQ_MENU_TEXT(0x2d2), 3, 18, 0, 0);
    } else {
        aaa_play_sfx(0xaa11, 0, 0);
        text_draw_string(BRQ_MENU_TEXT(0x29c), 3, 18, 0, 0);
    }
    brq_draw_inventory_stats();
    text_flush_vram();
    brq_remove_selection();
    if (BRQ_PLAYER->condition == 19) {
        brq_scan_sweeping_effects();
        g_brq_item_use_mode = 8;
    } else {
        g_brq_item_use_mode = 0;
    }
    brq_restore_item_hp_and_vitality(3);
}

void brq_use_level_down_item(void)
{
    Uint16 roll, loss;

    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    if (BRQ_PLAYER->level == 1) {
        aaa_play_sfx(0xaa11, 0, 0);
        text_draw_string(BRQ_MENU_TEXT(0x29c), 3, 18, 0, 0);
    } else {
        aaa_play_sfx(0xaa2a, 0, 0);
        if (!(BRQ_PLAYER->level & 1))
            --BRQ_PLAYER->extra_strength;
        if (!(BRQ_PLAYER->level & 3))
            --BRQ_PLAYER->extra_endurance;
        BRQ_PLAYER->next_level_score = brq_experience_threshold(--BRQ_PLAYER->level);
        BRQ_PLAYER->score = BRQ_PLAYER->next_level_score - 1;
        roll = brq_random_range(0, 0xffff);
        loss = 5 + ((roll >> 12) & 3) - ((roll & 0x30) >> 4);
        BRQ_PLAYER->max_hp -= loss;
        if (BRQ_PLAYER->hp > BRQ_PLAYER->max_hp)
            BRQ_PLAYER->hp = BRQ_PLAYER->max_hp;
        text_draw_string(BRQ_MENU_TEXT(0x2da), 3, 18, 0, 0);
    }
    brq_draw_inventory_stats();
    text_flush_vram();
    brq_remove_selection();
    brq_restore_item_hp_and_vitality(3);
    g_brq_item_use_mode = 0;
}
