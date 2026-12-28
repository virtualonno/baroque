#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/bright.h"

/* 060792b0 */
void brq_dispatch_item_result(void)
{
    BrqInventorySlot *slot = brq_item_at_cursor(g_brq_item_cursor);
    BrqItemResultFn action = g_brq_item_result_actions[g_brq_item_script_selection];

    if (action == (BrqItemResultFn)brq_remove_item_with_notice ||
        action == (BrqItemResultFn)brq_item_failure_notice)
        ((void (*)(void))action)();
    else
        action(slot);
    if (BRQ_PLAYER->condition == 4) {
        if (slot->key != 0x702 && slot->key != 0x710 && slot->key != 0x713)
            brq_change_hp(g_brq_objects, 10);
        if (slot->key != 0x710)
            brq_change_vitality(10);
    }
    g_brq_item_cycle_delay = 100;
}
