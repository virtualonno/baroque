#include "baroque/brq_object.h"

/* 0605f54c */
BrqObject *brq_nearest_in_arc(BrqObject *object, Fixed32 radius, Uint16 arc, Fixed32 unused)
{
    Vec3Fx velocity;
    BrqShape probe;
    Uint16 search_arc;
    BrqShape *shape;
    BrqObject *other, *found;
    Fixed32 result, nearest, zero;
    Uint16 has_shape;

    result = radius;
    search_arc = arc;
    zero = 0;
    /* Use a point probe for the duration of the search. */
    velocity = object->velocity;
    shape = object->shape;
    probe.radius = zero;
    object->shape = &probe;
    found = NULL;
    nearest = result;
    other = g_brq_objects;
    do {
        /* Reuse the mask for the distance so it spans the shape call and keeps
           the first call address local to the branch. */
        result = zero;
        if (other != object) {
            result = 0xffff;
            has_shape = brq_object_has_shape(other);
            if (has_shape & result) {
                result = brq_check_object_pair(object, other, radius, search_arc);
                if (result != zero && result < nearest) {
                    nearest = result;
                    found = other;
                }
            }
        } else {
            has_shape = zero;
        }
        other++;
    } while (other < &g_brq_objects[15]);
    object->velocity = velocity;
    object->shape = shape;
    return found;
}
