#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

/* 06076f9c */
Uint32 brq_check_item_pair(BrqInventorySlot *source, BrqInventorySlot *target)
{
    Uint16 classes, group;
    Uint16 *targets;
    Uint32 first, second, result;

    classes = brq_target_classes(source);
    if (source == target)
        return 0;
    if (source->key == 0xd18)
        classes &= 0x1000;
    if (!target) {
        result = classes & 0x2000;
    } else {
        switch (source->key) {
        case 0xd16:
            if ((target->key & 0xff00) == 0xd00 && target->key != 0xd18)
                return 1;
            break;
        case 0xd15:
            if ((target->key & 0xff00) == 0xd00)
                return 1;
            break;
        case 0xd17:
            if (target->key == 0xd18)
                return 1;
            break;
        case 0xd18:
            if (target->key == 0xd17 || target->key == 0xd15)
                return 1;
            return 0;
        case 0xd12:
            if (target->flags & BRQ_ITEM_IDENTIFIED)
                return 0;
            return 1;
        case 0xd13:
            if ((target->key & 0xff00) == 0x700) {
                if (!target->level)
                    return 0;
                switch (target->key) {
                case 0x702:
                case 0x706:
                case 0x707:
                case 0x719:
                case 0x71a:
                    return 0;
                }
            }
            break;
        case 0xd14:
            targets = brq_item_info(target->key)->targets;
            if (!targets || !*targets)
                return 0;
            break;
        }
        if ((target->key & 0xff00) == 0xd00) {
            if (brq_last_attribute_row(source) && brq_last_attribute_row(target)) {
                first = brq_item_attribute_keys(source);
                second = brq_item_attribute_keys(target);
                if (first == second)
                    return 1;
                /* The same two attributes can also occur in reverse order. */
                result = second << 16;
                second >>= 16;
                second |= result;
                if (first == second) {
allow:
                    return 1;
                }
                return 0;
            }
            if (brq_last_attribute_row(source) || brq_last_attribute_row(target)) {
                if ((source->attributes & target->attributes) && target->key != 0xd18)
                    return 1;
                if (target->key == 0xd15 || target->key == 0xd16)
                    goto allow;
                return 0;
            }
        }
        group = brq_item_class_mask(target->key);
        first = brq_target_flags(source);
        if ((group & 0x1000) && (classes & 0x1000) && first)
            result = brq_attribute_key_mask(target->key) & first;
        else
            result = classes & group;
    }
    return result;
}
