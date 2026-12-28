#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/bright.h"
#include "baroque/brq_hud.h"
#include "baroque/audio.h"

/* 06079e10 */
void brq_remove_item_with_notice(void)
{
    aaa_play_sfx(0x11e, 0, 0);
    brq_remove_selection();
    brq_show_item_message(0x4ca);
}

/* 06079e48 */
void brq_item_failure_notice(void)
{
    aaa_play_sfx(0x11f, 0, 0);
    brq_show_item_message(0x4b4);
}

/* 06079e74 */
void brq_use_unmasked_item(void)
{
    brq_show_item_condition(0, 1, BRQ_ITEM_CONDITION_APPLY);
}

/* 06079e90 */
void brq_draw_item_notice(void)
{
    Uint16 column;

    aaa_play_sfx(0x11c, 0, 0);
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    column = text_draw_string(BRQ_MENU_TEXT(0x1528), 3, 18, 0, 0);
    text_draw_string(BRQ_MENU_TEXT(0x26e), column, 18, 0, 0);
    text_flush_vram();
    g_brq_item_cycle_delay = 100;
}

/* 06079f0c */
void brq_transform_selection(void)
{
    brq_transform_item(brq_item_at_cursor(g_brq_item_cursor));
}

/* 06079f38 */
void brq_finish_selection(void)
{
    g_brq_item_cycle_delay = 1;
}
