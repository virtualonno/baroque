#include "baroque/brq_dungeon.h"

/* 0605f5f8 */
BrqObject *brq_first_in_radius(BrqObject *object, BrqObject *other, Fixed32 radius)
{
    BrqObject *found = NULL;

    do {
        if (other != object && brq_object_has_shape(other) &&
            brq_ground_distance(object, other) < radius) {
            found = other;
            break;
        }
        other++;
    } while (other < &g_brq_objects[15]);
    return found;
}

/* 0605f664 */
void brq_invalidate_heading(BrqObject *object)
{
    brq_object_stats(object)->move_heading = 0xffff;
}
