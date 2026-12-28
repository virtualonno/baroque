#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/bright.h"

/* 0607a1a8 */
void brq_check_equipment_targets(void)
{
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    if (BRQ_PLAYER->armor || (BRQ_PLAYER->equipped && BRQ_PLAYER->equipped != 0x201)) {
        g_brq_item_use_mode = 1;
        g_brq_item_cycle_delay = 1;
    } else {
        aaa_play_sfx(0x121, 0, 0);
        text_draw_string(BRQ_MENU_TEXT(0x29c), 3, 18, 0, 0);
        text_flush_vram();
        brq_remove_selection();
        g_brq_item_use_mode = 0;
        g_brq_item_cycle_delay = 100;
    }
    brq_restore_item_hp_and_vitality(3);
}
