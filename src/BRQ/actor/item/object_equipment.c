#include "baroque/brq_items.h"

void brq_apply_object_equipment(BrqObject *object)
{
    BrqEquipStats equipment;
    BrqObjectStats *stats = brq_object_stats(object);

    brq_item_info(stats->item);
    equipment.resist = 0;
    brq_add_equipment_stats(&equipment, (BrqInventorySlot *)&stats->flags, 1);
    object->element_flags = equipment.resist;
    switch (stats->item) {
    case 9:
        object->attack += stats->amount;
        break;
    case 0x30f:
        stats->amount = 0;
        break;
    }
}
