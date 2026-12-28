#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

void brq_emit_hit_scatter(BrqObject *object)
{
    Vec3Fx offset;
    BrqEntityRecord *child;
    Fixed32 angle;
    Uint16 i;

    if (object == g_brq_objects)
        brq_rotate_offset(&offset, 0, 0, 0x300000, 0, 0, object->heading);
    aaa_play_sfx(BRQ_SFX_HIT_SCATTER, BRQ_SFX_MODE_EFFECT, object);
    child = brq_attach_record(object, brq_update_scatter_trail);
    if (child) {
        child->param_b = brq_effect_random() & 1;
        child->y += brq_shape_effect_height(object);
        if (object == g_brq_objects) {
            child->x += offset.x;
            child->z += offset.z;
        }
    }
    angle = brq_effect_random() & BRQ_SCATTER_ANGLE_MASK;
    for (i = 0; i < 2; i++) {
        child = brq_attach_record(object, brq_update_scatter_shards);
        if (child) {
            child->y += brq_shape_effect_height(object);
            child->param_c = angle;
            if (object == g_brq_objects) {
                child->x += offset.x;
                child->z += offset.z;
            }
        }
        angle += BRQ_SCATTER_ANGLE_STEP +
                 (brq_effect_random() & BRQ_SCATTER_ANGLE_JITTER_MASK);
    }
}
