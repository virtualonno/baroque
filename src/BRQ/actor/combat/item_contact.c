#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"

/* 0606f054 */
BrqObject *brq_test_item_motion(BrqObject *item)
{
    Vec3Fx saved, pos, other;
    BrqObject *object;

    saved.x = item->x;
    saved.y = item->y;
    saved.z = item->z;
    item->x += item->velocity.x;
    item->y += item->velocity.y;
    item->z += item->velocity.z;
    brq_update_bounds(item);
    pos.y = other.y = 0;
    pos.x = item->x;
    pos.z = item->z;
    object = g_brq_objects + 15;
    do {
        if (object != item && object->shape && !(object->flags & 0x200) &&
            item->max_z >= object->min_z && item->min_z <= object->max_z &&
            item->min_x <= object->max_x && item->max_x >= object->min_x &&
            item->y0 <= object->y1 && item->y1 >= object->y0) {
            other.x = object->x;
            other.z = object->z;
            if (MTH_Distance(&pos, &other) -
                (item->shape->bounds->radius + object->shape->bounds->radius) <= 0) {
                item->x = saved.x;
                item->y = saved.y;
                item->z = saved.z;
                return object;
            }
        }
    } while (++object < g_brq_objects + 65);
    item->x = saved.x;
    item->y = saved.y;
    item->z = saved.z;
    return NULL;
}

/* 0606f184 */
void brq_check_player_item_contact(BrqObject *item)
{
    Vec3Fx pos, other;
    BrqObject *player;

    if (!item->shape)
        return;
    brq_update_bounds(item);
    pos.y = other.y = 0;
    pos.x = item->x;
    pos.z = item->z;
    player = g_brq_objects;
    if (player->shape && !(player->flags & 0x1000) &&
        item->max_z >= player->min_z && item->min_z <= player->max_z &&
        item->min_x <= player->max_x && item->max_x >= player->min_x &&
        item->y0 <= player->y1 && item->y1 >= player->y0) {
        other.x = player->x;
        other.z = player->z;
        if (MTH_Distance(&pos, &other) -
            (item->shape->bounds->radius + player->shape->bounds->radius) <= 0)
            g_brq_contact_item = item;
    }
}
