#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

void brq_transform_unique_item(BrqInventorySlot *slot)
{
    Uint16 attempt, key;
    BrqInventorySlot *other;

    for (attempt = 0; attempt < 100; attempt++) {
        key = brq_random_item();
        other = g_brq_inventory_slots;
        do {
            if (other->key == key)
                break;
            other++;
        } while (other < &g_brq_inventory_slots[BRQ_INVENTORY_SLOTS]);
        if (other == &g_brq_inventory_slots[BRQ_INVENTORY_SLOTS]) {
            brq_initialize_item(slot, key);
            brq_show_transformed_item(slot);
            goto done;
        }
    }
    brq_remove_item_with_notice();
done:
    g_brq_item_script_result = 0;
}
