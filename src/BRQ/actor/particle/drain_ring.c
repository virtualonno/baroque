#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"

void brq_update_drain_ring(BrqEntityRecord *record)
{
    Fixed32 angle;
    BrqObject *owner;
    Uint16 i;

    if (!(record->flags & 1)) {
        record->y = FIXED_ONE;
        record->param_a = 0;
        record->param_b = 5;
        record->param_c = 0x40000;
        record->flags |= 1;
    }
    if (record->param_b) {
        record->param_b--;
        return;
    }
    angle = record->angles.y;
    owner = record->owner;
    if (owner == g_brq_objects) {
        record->x = owner->x;
        record->z = owner->z;
    }
    for (i = 0; i < 8; i++) {
        brq_draw_visible_actor((BrqObject *)record, 0, g_brqDrainRingMesh, &record->angles,
                               (Vec3Fx *)&record->x, &record->scale, 0, 0,
                               &g_brq_drain_ring_shades[record->param_a], 0);
        record->angles.y = (record->angles.y + 0x200000) & 0xff0000;
    }
    if (record->scale.y >= 0xf0000) {
        record->param_c += 0x6666;
        record->scale.z += 0x3333;
        record->scale.x -= 0xa3d;
        if (record->scale.x < 0) {
            brq_clear_record(record);
            return;
        }
    } else {
        record->scale.y += 0x40000;
    }
    record->angles.y = (angle + record->param_c) & 0xff0000;
}
