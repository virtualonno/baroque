#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"

/* 0606ac80 */
void brq_update_flash(BrqEntityRecord *record)
{
    if (!(record->flags & 1)) {
        record->scale.x = record->scale.y = record->scale.z = 0x28000;
        record->param_a = 0;
        record->angles.z = brq_effect_random() & 0xf80000;
        record->flags |= 0x8001;
    }
    brq_draw_visible_actor((BrqObject *)record, 0, g_brqImpactMesh3, &record->angles,
                           (Vec3Fx *)&record->x, &record->scale,
                           record->param_a + 23, 2, 0, 0);
    if (record->param_a == 8)
        brq_clear_record(record);
    else
        record->param_a++;
}
