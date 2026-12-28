#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

/* 06077234 */
Uint16 brq_target_classes(BrqInventorySlot *slot)
{
    Uint16 classes;
    Uint32 keys;

    if (brq_last_attribute_row(slot)) {
        keys = brq_item_attribute_keys(slot);
        classes = *brq_item_info(keys)->targets;
        classes |= *brq_item_info(keys >> 16)->targets;
    } else {
        classes = *brq_item_info(slot->key)->targets;
    }
    return classes;
}

/* 0607729c */
Uint32 brq_target_flags(BrqInventorySlot *slot)
{
    Uint32 flags, keys;

    if (brq_last_attribute_row(slot)) {
        keys = brq_item_attribute_keys(slot);
        flags = ((SaturnUint32Alias *)brq_item_info(keys)->targets)[1];
        flags |= ((SaturnUint32Alias *)brq_item_info(keys >> 16)->targets)[1];
    } else {
        flags = ((SaturnUint32Alias *)brq_item_info(slot->key)->targets)[1];
    }
    return flags;
}
