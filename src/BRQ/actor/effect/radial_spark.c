#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"
#include "baroque/render.h"
#include "baroque/brq_items.h"

/* 06069610 */
void brq_update_radial_spark(BrqEntityRecord *record)
{
    Vec3Fx offset;

    if (!(record->flags & 1)) {
        brq_rotate_offset(&offset, 0, 0, 0x60000, 0, 0, record->param_a * 0x2a9999);
        record->x += offset.x;
        record->z += offset.z;
        brq_rotate_offset(&offset, 0, 0, 0x8000 + ((brq_effect_random() & 0x30000) >> 1),
                          0, 0, record->param_a * 0x2a9999);
        record->origin.x = offset.x;
        record->origin.z = offset.z;
        record->y = 0;
        record->origin.y = -(0x33333 + (brq_effect_random() & 0x30000));
        record->scale.x = record->scale.y = record->scale.z = 0x33333;
        record->param_a &= 3;
        record->flags |= 0x8001;
    }
    record->x += record->origin.x;
    record->y += record->origin.y;
    record->z += record->origin.z;
    record->origin.y += 0x8000;
    if (record->origin.y > 0 && record->y > 0) {
        brq_clear_record(record);
        return;
    }
    brq_draw_visible_actor((BrqObject *)record, 0, g_brqStatusOrbitMesh, &record->angles,
                           (Vec3Fx *)&record->x, &record->scale, record->param_a + 35,
                           2, g_brq_spark_shades, 0x104);
}

/* 0606976c */
void brq_attach_six_effects(BrqObject *object)
{
    Uint16 i;
    BrqEntityRecord *record;

    for (i = 0; i < 6; i++) {
        record = brq_attach_record(object, brq_update_radial_spark);
        if (!record)
            break;
        record->param_a = i;
    }
}
