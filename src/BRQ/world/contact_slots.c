#include "baroque/brq_internal.h"
#include "baroque/sys.h"
#include "baroque/brq_object.h"

/* 0606e348 */
void brq_check_near_item(BrqObject *object)
{
    brq_collect_nearby_item(object, 32);
}

/* 0606e360 */
void brq_check_distant_item(BrqObject *object)
{
    brq_collect_nearby_item(object, 64);
}

/* 0606e380 */
void brq_collect_nearby_item(BrqObject *object, Uint16 radius)
{
    BrqObject *item;
    BrqObjectStats *stats;

    if (brq_ground_distance(object, g_brq_objects) > (Fixed32)(((radius << 2) + radius + radius) * 65536.0)) {
        return;
    }
    if (object->flags & 0x400) {
        return;
    }
    item = &g_brq_objects[15];
    do {
        stats = brq_object_stats(item);
        if (!(item->flags & 0x200) && !(stats->flags & 0x80) &&
            brq_ground_distance(object, item) < (Fixed32)(radius * 65536.0)) {
            item->update = brq_release_item_slot;
            item->flags |= 0x200;
            stats->flags |= 0x80;
            brq_move_object_item(item, object);
            object->flags |= 0x400;
            break;
        }
        item++;
    } while (item < &g_brq_objects[65]);
}

/* 0606e48c */
void brq_release_item_slot(BrqObject *object)
{
    brq_release_object(object);
}
