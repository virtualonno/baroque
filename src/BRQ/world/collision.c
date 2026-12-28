#include "baroque/brq_internal.h"
#include "baroque/sys.h"
#include "baroque/brq_object.h"

BrqObject *g_brq_contact_item __attribute__((section(".b0"))) = 0;
BrqContact g_brq_contact __attribute__((section(".b1"))) = { 0 };

/* 0606ef38 */
Uint16 brq_probe_horizontal(BrqObject *object)
{
    Fixed32 vy = object->velocity.y;
    Uint16 hit;

    object->velocity.y = 0;
    hit = brq_trace_world(object);
    object->velocity.y = vy;
    return hit;
}

/* 0606ef64 */
Uint16 brq_probe_vertical(BrqObject *object)
{
    Fixed32 y, vx, vz;
    Uint16 hit;

    if (!object->shape) {
        g_brq_contact.hit = 0;
        return 0;
    }
    y = object->y;
    if (object == g_brq_objects) {
        object->y += 0x330000;
    }
    object->y -= object->shape->radius;
    vx = object->velocity.x;
    vz = object->velocity.z;
    object->velocity.x = object->velocity.z = 0;
    hit = brq_trace_grid(object);
    object->y = y;
    object->velocity.x = vx;
    object->velocity.z = vz;
    return hit;
}

/* 0606efd4 */
BrqObject *brq_trace_object_and_world(BrqObject *object, BrqObject *first, Uint16 flags)
{
    BrqObject *other;
    Fixed32 distance, x, z;

    other = brq_trace_actors(object, first, flags);
    if (other) {
        distance = g_brq_contact.distance;
        x = g_brq_contact.x;
        z = g_brq_contact.z;
    } else {
        distance = 0;
        x = 0;
        z = 0;
    }
    /* The pointer value 1 distinguishes a world hit from a clear trace. */
    if (brq_trace_world(object)) {
        if (!other) {
            other = (BrqObject *)1;
        } else if (g_brq_contact.distance > distance) {
            g_brq_contact.distance = distance;
            g_brq_contact.x = x;
            g_brq_contact.z = z;
        }
    } else if (other) {
        g_brq_contact.distance = distance;
        g_brq_contact.x = x;
        g_brq_contact.z = z;
    }
    return other;
}
