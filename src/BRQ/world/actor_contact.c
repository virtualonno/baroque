#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"

enum {
    BRQ_TRACE_MODE_MOVE = 1,
    BRQ_TRACE_MODE_BLOCKED = 2,
    BRQ_TRACE_MODE_PLACEMENT = 3
};

/* 0606e4a4 */
BrqObject *brq_trace_actors(BrqObject *object, BrqObject *other, Uint16 mode)
{
    Vec3Fx saved, from, to;
    Fixed32 radius, distance, best = 0;
    BrqObject *hit = NULL;
    BrqObjectStats *stats;
    Uint16 eligible;

    saved.x = object->x;
    saved.y = object->y;
    saved.z = object->z;
    /* Mode 3 tests placement; the other modes predict the next horizontal step. */
    if (mode != BRQ_TRACE_MODE_PLACEMENT) {
        object->x += object->velocity.x;
        object->z += object->velocity.z;
    }
    from.y = to.y = 0;
    from.x = object->x;
    from.z = object->z;
    radius = object->shape->bounds->radius;
    brq_update_bounds(object);
    do {
        switch (mode) {
        case BRQ_TRACE_MODE_MOVE:
            eligible = other->shape && other != object && !(other->flags & 0x1000);
            break;
        case BRQ_TRACE_MODE_BLOCKED:
            eligible = other->shape && !(other->flags & 0x1020);
            break;
        default:
            eligible = other->shape && other != object;
            break;
        }
        if (other != object && other != g_brq_objects) {
            stats = brq_object_stats(other);
            eligible = eligible && stats->type;
        }
        if (eligible && object->max_z >= other->min_z && object->min_z <= other->max_z &&
            object->min_x <= other->max_x && object->max_x >= other->min_x &&
            object->y0 <= other->y1 && object->y1 >= other->y0) {
            to.x = other->x;
            to.z = other->z;
            distance = MTH_Distance(&from, &to);
            distance -= radius + other->shape->bounds->radius;
            if (distance < best) {
                best = distance;
                hit = other;
            }
        }
        other++;
    } while (other < &g_brq_objects[15]);
    /* Report clearance and relative heading from the original position. */
    object->x = saved.x;
    object->y = saved.y;
    object->z = saved.z;
    if (hit) {
        g_brq_contact.hit = 1;
        from.x = object->x;
        from.z = object->z;
        to.x = hit->x;
        to.z = hit->z;
        distance = MTH_Distance(&from, &to);
        g_brq_contact.distance = distance - (radius + hit->shape->bounds->radius);
        g_brq_contact.x = 0;
        g_brq_contact.z = object->heading;
        g_brq_contact.z -= brq_heading_to_object(object, hit) << 16;
        if (g_brq_contact.z & 0x800000)
            g_brq_contact.z |= 0xff000000;
        else
            g_brq_contact.z &= 0xffffff;
    }
    return hit;
}
