#include "baroque/brq_object.h"

/* 06064fc0 */
Uint32 brq_effect_random(void)
{
    return brq_rng_next() >> 4;
}

Fixed32 brq_shape_effect_height(BrqObject *object)
{
    Fixed32 height = 0;
    void *part;

    if (brq_object_type(object) == 12 && !(g_brq_objects->flags & 0x20000000) &&
        object->y < -0x4f0000) {
        height = 0x300000;
    } else if ((part = object->shape) != NULL) {
        part = ((BrqShape *)part)->bounds;
        height = ((BrqBounds *)part)->y0 * 70 / 100;
    }
    return height;
}
