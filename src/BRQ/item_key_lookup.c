#include "baroque/brq_items.h"

#include "player/item_catalog.inc"

/* 0608010c */
BrqItemInfo *brq_item_info(Uint16 key)
{
    Uint16 group = (key >> 8) - 1;
    BrqItemInfo *table = (BrqItemInfo *)g_brq_item_classes[group];

    table += (key & 255) - 1;
    return table;
}

/* 06080134 */
BrqInventorySlot *brq_find_item(Uint16 key, Uint32 mask)
{
    BrqInventorySlot *slot;

    slot = g_brq_inventory_slots;
    do {
        if (slot->key == key && (slot->flags & mask) == mask) {
            return slot;
        }
        slot++;
    } while (slot < &g_brq_inventory_slots[BRQ_INVENTORY_SLOTS]);
    return NULL;
}
