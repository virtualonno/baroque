#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"

/* 06067410 */
void brq_start_lift_effect(BrqObject *object)
{
    Fixed32 height;
    BrqEntityRecord *record;

    height = brq_shape_effect_height(object);
    object->velocity.x = object->velocity.z = 0;
    object->velocity.y = 0x500000;
    if (object != g_brq_objects) {
        if (brq_probe_vertical(object) && brq_object_type(object) <= 26)
            brq_spawn_actor(object);
        record = brq_spawn_effect(object, brq_update_lift_spokes);
        if (record) {
            record->owner = object;
            record->y = object->y + height;
        }
    } else {
        brq_spawn_effect(object, brq_update_drain_ring);
    }
    record = brq_spawn_effect(object, brq_update_lift_ring);
    if (record)
        record->y = object->y + height;
    if (object != g_brq_objects)
        brq_start_object_fade(object);
}
