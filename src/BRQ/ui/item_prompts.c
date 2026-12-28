#include "baroque/brq_items.h"
#include "baroque/bright.h"
#include "baroque/brq_hud.h"
#include "baroque/audio.h"

/* 06078844 */
void brq_mark_selected_item(void)
{
    BrqInventorySlot *slot;

    aaa_play_sfx(0xaa24, 0, 0);
    slot = brq_item_at_cursor(g_brq_item_cursor);
    slot->flags |= 1;
    if (slot->parasite == 11)
        g_brq_item_script_selection = 1;
    else
        g_brq_item_script_selection = 0;
}

/* 0607889c */
void brq_finish_item_action_with_sound(void)
{
    aaa_play_sfx(0xaa0a, 0, 0);
    g_brq_item_cycle_delay = 1;
}

/* 060788c8 */
void brq_item_prompt_392(void)
{
    brq_show_item_message(0x392);
    g_brq_item_cycle_delay = 100;
}

/* 060788ec */
void brq_item_prompt_384(void)
{
    brq_show_item_message(0x384);
    g_brq_item_cycle_delay = 100;
}

/* 06078910 */
void brq_item_prompt_3ac(void)
{
    brq_show_item_message(0x3ac);
    g_brq_item_cycle_delay = 100;
}

/* 06078934 */
void brq_finish_item_action(void)
{
    g_brq_item_cycle_delay = 1;
}
