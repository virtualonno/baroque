#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"

/* 060658d0 */
void brq_update_debris(BrqEntityRecord *record)
{
    Vec3Fx offset;
    Fixed32 angle;
    const BrqMesh *model;

    if (!(record->flags & 1)) {
        record->scale.x = record->scale.y = record->scale.z =
            (brq_effect_random() & 0x7000) + 0x18000;
        angle = (g_brq_objects->angles.y + 0x1e0000 + (brq_effect_random() & 0x1f0000)) & 0xff0000;
        record->angles.z = record->param_a;
        brq_rotate_offset(&offset, 0, -0x90000, 0, record->param_a, 0, angle);
        record->param_a = (brq_effect_random() & 1) + 1;
        record->displacement.x = offset.x;
        record->displacement.y = offset.y;
        record->displacement.z = offset.z;
        record->param_d.value = 0;
        record->param_e = 0x4ccc;
        record->flags |= 0x8001;
    }
    model = record->param_c ? g_brqImpactMesh4 : g_brqImpactMesh;
    if (!record->param_d.value) {
        record->x += record->displacement.x;
        record->y += record->displacement.y;
        record->z += record->displacement.z;
        record->displacement.y += record->param_e;
        if (record->y >= 0) {
            record->y = 0;
            record->angles.x = -0x400000;
            record->param_a = 0;
            record->param_b = 30;
            record->param_d.value++;
        }
    } else if (!record->param_b) {
        record->scale.x = record->scale.y = record->scale.z -= 0x3333;
        if (record->scale.z <= 0) {
            brq_clear_record(record);
            return;
        }
    } else {
        record->param_b--;
    }
    brq_draw_visible_actor((BrqObject *)record, 0, model, &record->angles,
                           (Vec3Fx *)&record->x, &record->scale, record->param_a + 32, 2, 0, 0);
}
