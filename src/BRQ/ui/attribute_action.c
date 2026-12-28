#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

/* 06076eec */
Uint16 brq_check_attribute_action(BrqInventorySlot *source, BrqInventorySlot *target)
{
    Uint16 classes, mask;

    if (!source || source == target)
        return 0;
    if (source->key == 0x90c) {
        if (!target)
            return BRQ_PLAYER->condition;
        return target->parasite;
    }
    classes = *brq_item_info(source->key)->targets;
    if (!target)
        return !BRQ_PLAYER->condition && (classes & 0x2000);
    if (target->key == 0x201)
        return 0;
    mask = brq_item_class_mask(target->key);
    return !target->parasite && (classes & mask);
}
