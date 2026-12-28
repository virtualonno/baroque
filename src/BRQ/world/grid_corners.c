#include "baroque/brq_internal.h"
#include "baroque/sys.h"
#include "baroque/brq_object.h"

/* 0606f260 */
Uint16 brq_trace_grid(BrqObject *object)
{
    Vec3Fx step;
    Fixed32 x, z;
    Uint16 count;

    g_brq_contact.hit = 0;
    if (object->velocity.x || object->velocity.y || object->velocity.z) {
        count = (MTH_FixedToInt(MTH_Normalize(&object->velocity, &step)) >> 5) + 1;
        step.x <<= 5;
        step.z <<= 5;
        x = object->x + 0x10000000;
        z = 0x10000000 - object->z;
        while (count && !g_brq_contact.hit) {
            brq_check_grid_corners(x, z, object);
            x += step.x;
            z -= step.z;
            count--;
        }
    }
    return g_brq_contact.hit;
}

void brq_check_grid_corners(Fixed32 x, Fixed32 z, BrqObject *context)
{
    Sint16 left = MTH_FixedToInt(x - 0x400000) / 128;
    Sint16 right = MTH_FixedToInt(x + 0x3f0000) / 128;
    Sint16 top = MTH_FixedToInt(z - 0x400000) / 128;
    Sint16 bottom = MTH_FixedToInt(z + 0x3f0000) / 128;

    if (left == right) {
        brq_resolve_grid_contact(right, top, context);
        if (top != bottom)
            brq_resolve_grid_contact(right, bottom, context);
    } else {
        brq_resolve_grid_contact(left, top, context);
        brq_resolve_grid_contact(right, top, context);
        if (top != bottom) {
            brq_resolve_grid_contact(left, bottom, context);
            brq_resolve_grid_contact(right, bottom, context);
        }
    }
}
