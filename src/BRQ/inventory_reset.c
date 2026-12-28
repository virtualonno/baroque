#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

/* 06075230 */
void brq_reset_inventory(void)
{
    Uint16 i;

    for (i = 0; i < sizeof(g_brq_inventory_slots); i++)
        ((Uint8 *)g_brq_inventory_slots)[i] = 0;
    for (i = 0; i < sizeof(g_brq_pickup_slot); i++)
        ((Uint8 *)&g_brq_pickup_slot)[i] = 0;
    if (!g_brq_run_count) {
        for (i = 0; i < 20 * sizeof(BrqInventorySlot); i++)
            ((Uint8 *)g_brq_reserve_slots)[i] = 0;
        for (i = 0; i < 10 * sizeof(BrqInventorySlot); i++)
            ((Uint8 *)(g_brq_reserve_slots + 20))[i] = 0;
    }
    g_brq_item_cursor = 0;
}

/* 060752b8 */
BrqInventorySlot *brq_item_at_cursor(Uint16 cursor)
{
    Uint8 index;

    index = cursor;
    return index < 10 ? &g_brq_inventory_slots[index + (cursor >> 8)] : NULL;
}
