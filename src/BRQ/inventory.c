#include "baroque/brq_items.h"

/* 06081878 */
Uint32 brq_equipped_attributes(void)
{
    Uint32 attributes;
    BrqInventorySlot *slot;

    if (BRQ_PLAYER->equipped == 0x1313) {
        slot = g_brq_inventory_slots;
        attributes = 0;
        do {
            if (slot->key == 0x113 && (slot->flags & 1)) {
                attributes |= slot->attributes;
            }
            slot++;
        } while (slot < &g_brq_inventory_slots[BRQ_INVENTORY_SLOTS]);
    } else {
        slot = brq_find_item(BRQ_PLAYER->equipped | 0x100, 1);
        attributes = slot->attributes;
    }
    if (BRQ_PLAYER->attributes & 0x10000) {
        attributes |= 0x10000;
    }
    return attributes;
}

/* 06081900 */
Bool brq_has_item(Uint16 key)
{
    Uint16 i;

    for (i = 0; i < BRQ_INVENTORY_SLOTS; i++) {
        if (BRQ_PLAYER->inventory[i].key == key) {
            return TRUE;
        }
    }
    return FALSE;
}

/* 0608193c */
Bool brq_has_item_class(Uint16 key)
{
    Uint16 i;

    key &= 0xff00;
    for (i = 0; i < BRQ_INVENTORY_SLOTS; i++) {
        if ((BRQ_PLAYER->inventory[i].key & 0xff00) == key) {
            return TRUE;
        }
    }
    return FALSE;
}

Uint16 brq_count_active_items(void)
{
    Uint16 count;
    BrqInventorySlot *slot;

    count = 0;
    slot = g_brq_inventory_slots;
    do {
        if (slot++->key != 0) {
            count++;
        }
    } while (slot < &g_brq_inventory_slots[BRQ_INVENTORY_SLOTS]);
    return count;
}
