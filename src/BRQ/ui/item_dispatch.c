#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "inventory_actions.inc"

/* 06079f4c */
void brq_prepare_item_dispatch(void)
{
    BrqInventorySlot *slot;

    g_brq_item_identified = 0;
    slot = brq_item_at_cursor(g_brq_item_cursor);
    if (slot->flags & BRQ_ITEM_IDENTIFIED)
        g_brq_item_identified = 1;
    g_brq_item_script_selection = (Uint8)slot->key - 1;
}

/* 06079f9c */
void brq_dispatch_selected_item(void)
{
    BrqInventorySlot *slot = brq_item_at_cursor(g_brq_item_cursor);

    g_brq_item_dispatch_actions[g_brq_item_script_selection](slot);
}
