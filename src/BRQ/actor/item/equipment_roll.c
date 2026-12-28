#include "baroque/brq_items.h"

enum {
    BRQ_ELEMENT_ROLL_FIRE = 0,
    BRQ_ELEMENT_ROLL_ICE = 1,
    BRQ_ELEMENT_ROLL_WIND = 2,
    BRQ_ELEMENT_ROLL_EARTH = 3,
    BRQ_ELEMENT_ROLL_DARK = 4
};

void brq_roll_equipment_effect(BrqObject *object)
{
    BrqObjectStats *stats = brq_object_stats(object);

    brq_item_info(stats->item);
    switch (stats->item) {
    case 0x402:
        object->attack += stats->amount;
        break;
    case 0x407:
        object->element_flags = 0x100;
        break;
    case 0x408:
        if (brq_random_range(0, 1))
            object->element_flags = 0x200;
        else
            object->element_flags = 0x2000;
        break;
    case 0x409:
        if (brq_random_range(0, 1))
            object->element_flags = 0x100;
        else
            object->element_flags = 0x400;
        break;
    case 0x40a:
        if (brq_random_range(0, 1))
            object->element_flags = 0x800;
        else
            object->element_flags = 0x2000;
        break;
    case 0x40b:
        switch (brq_random_range(0, 5)) {
        case BRQ_ELEMENT_ROLL_FIRE: object->element_flags = 0x100; break;
        case BRQ_ELEMENT_ROLL_ICE: object->element_flags = 0x200; break;
        case BRQ_ELEMENT_ROLL_WIND: object->element_flags = 0x400; break;
        case BRQ_ELEMENT_ROLL_EARTH: object->element_flags = 0x800; break;
        case BRQ_ELEMENT_ROLL_DARK: object->element_flags = 0x2000; break;
        default: object->element_flags = 0x4000; break;
        }
        break;
    }
}
