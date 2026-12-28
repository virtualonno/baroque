#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

/* 06078c9c */
void brq_read_selected_item_flags(void)
{
    BrqInventorySlot *slot;

    g_brq_item_identified = 0;
    g_brq_item_script_selection = 0;
    aaa_play_sfx(0x10e, 0, 0);
    slot = brq_item_at_cursor(g_brq_item_cursor);
    if (slot->flags & BRQ_ITEM_IDENTIFIED)
        g_brq_item_identified = 1;
    if ((g_brq_selected_item_key & 0xff00) == 0x0500)
        g_brq_item_use_mode = 0;
    else
        g_brq_item_use_mode = 1;
    if (slot->flags & 0x1000)
        g_brq_item_script_selection = 1;
}
