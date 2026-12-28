#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

/* 060804dc */
Bool brq_item_is_eligible(BrqInventorySlot *slot)
{
    if ((slot->flags & 0x2000) || slot->key == 0x503 || slot->key == 0x604) {
        return FALSE;
    }
    return TRUE;
}

Uint16 brq_item_class_mask(Uint16 key)
{
    Uint16 group = key & 0xff00;
    Uint32 mask;

    if (group == 0x0e00)
        return 0;
    mask = 1;
    mask <<= (group >> 8) - 1;
    return mask;
}

/* 06080544 */
Uint32 brq_attribute_key_mask(Uint16 key)
{
    Uint32 mask;

    if ((key & 0xff00) == 0xd00) {
        mask = 1;
        mask <<= (key & 255) - 1;
        return mask;
    }
    return 0;
}

/* 06080578 */
Uint16 brq_first_attribute_key(Uint32 attributes)
{
    Uint16 key;
    Uint32 mask;

    key = 0xd01;
    mask = 1;
    for (;;) {
        if (attributes & mask) {
            return key;
        }
        key++;
        mask <<= 1;
    }
}

Uint32 brq_item_attribute_keys(BrqInventorySlot *slot)
{
    Uint32 mask;
    Uint32 extra;

    mask = brq_attribute_key_mask(slot->key);
    mask |= 0x200000;
    mask = slot->attributes & ~mask;
    if (mask)
        extra = brq_first_attribute_key(mask);
    else
        extra = 0;
    extra <<= 16;
    return slot->key | extra;
}
