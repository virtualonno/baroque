#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"

/* 06068090 */
void brq_update_paired_ring(BrqEntityRecord *record)
{
    Vec3Fx position, offset;
    Fixed32 angle, step;
    Uint16 i;

    if (!(record->flags & 1)) {
        record->param_a = 0;
        record->param_c = 0;
        record->origin.y = 0x20000;
        record->origin.x = -0xe0000;
        record->origin.z = -0x180000;
        record->scale.x = record->scale.y = record->scale.z = 0x28000;
        record->param_b = 0;
        record->flags |= 1;
    }
    step = 0x1000000 / (Sint32)record->param_e;
    angle = record->param_b;
    for (i = 0; i < (Sint32)record->param_e / 2; i++) {
        brq_rotate_offset(&offset, 0, 0, record->origin.z, 0, 0, angle);
        position.x = record->x + offset.x;
        position.y = record->y + offset.y;
        position.z = record->z + offset.z;
        record->angles.z = brq_rng_next() & 0xf80000;
        brq_draw_visible_actor((BrqObject *)record, 0, g_brqImpactMesh3, &record->angles,
                               &position, &record->scale, record->param_a + 23, 2, 0, 0);
        position.x = record->x - offset.x;
        position.y = record->y - offset.y;
        position.z = record->z - offset.z;
        brq_draw_visible_actor((BrqObject *)record, 0, g_brqImpactMesh3, &record->angles,
                               &position, &record->scale, record->param_a + 23, 2, 0, 0);
        angle += step;
    }
    record->param_b = (record->param_b + record->origin.y) & 0xff0000;
    record->origin.z += record->origin.x;
    if (record->origin.x) {
        record->origin.x += 0x6666;
        if (record->origin.x > 0) record->origin.x = 0;
    }
    record->origin.y += 0x3333;
    if (++record->param_a == 9) brq_clear_record(record);
}
