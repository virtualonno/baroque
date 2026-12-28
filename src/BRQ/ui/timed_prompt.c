#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/bright.h"
#include "baroque/brq_hud.h"
#include "baroque/audio.h"

/* 060790bc */
void brq_draw_timed_item_prompt(void)
{
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    text_draw_string(BRQ_MENU_TEXT(0x2b6), 3, 18, 0, 0);
    text_flush_vram();
    g_brq_item_cycle_delay = 100;
}

/* 06079110 */
void brq_use_status_item_10(void)
{
    brq_show_item_condition(BRQ_STATUS_EFFECT_10, 0, BRQ_ITEM_CONDITION_APPLY);
    g_brq_item_cycle_delay = 100;
}
