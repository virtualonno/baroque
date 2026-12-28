#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

void brq_convert_to_floor_item(BrqObject *object, Uint16 key, Uint32 flags)
{
    Vec3Fx position;
    BrqObjectStats *stats;

    position.x = object->x;
    position.y = object->y + (object->shape->bounds->y0 >> 1);
    position.z = object->z;
    brq_release_object(object);
    object->x = position.x;
    object->y = position.y;
    object->z = position.z;
    brq_initialize_item(object, key);
    brq_init_floor_item(object);
    object->update = brq_update_thrown_item;
    object->flags |= 0x220;
    stats = brq_object_stats(object);
    if (!(Uint16)brq_item_is_eligible((BrqInventorySlot *)&stats->flags))
        flags &= ~0x1000;
    stats->flags |= flags;
}
