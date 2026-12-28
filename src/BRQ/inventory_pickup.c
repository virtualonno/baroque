#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

Uint16 brq_try_pick_up_item(BrqObject *object)
{
    BrqInventorySlot *item = (BrqInventorySlot *)&brq_object_stats(object)->flags;
    BrqInventorySlot *slot;
    BrqPlayerWork *player;
    Uint16 i;

    slot = g_brq_inventory_slots;
    player = BRQ_PLAYER;
    do {
        if (!slot->key) {
            brq_clear_matching_slot(item);
            if (player->condition == 5)
                item->flags |= BRQ_ITEM_IDENTIFIED;
            for (i = 0; i < sizeof(*item); i++)
                ((Uint8 *)slot)[i] = ((Uint8 *)&g_brq_pickup_slot)[i] = ((Uint8 *)item)[i];
            if (item->key == 0x704) {
                for (item = g_brq_inventory_slots; item < slot; item++) {
                    if (item->key == 0x704) {
                        slot->level = player->pickup.level = item->level;
                        break;
                    }
                }
            }
            return 1;
        }
    } while ((Uint32)++slot < (Uint32)&g_brq_pickup_slot);
    return 0;
}
