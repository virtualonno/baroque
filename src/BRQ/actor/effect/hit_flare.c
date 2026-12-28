#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"
#include "baroque/sys.h"

/* 06065394 */
void brq_update_hit_flare(BrqEntityRecord *record)
{
    BrqObject *owner;
    Fixed32 height;

    owner = record->owner;
    if (!(record->flags & 1)) {
        height = brq_shape_effect_height(owner);
        record->origin.x = brq_velocity_x(-0x40000, 0, g_brq_objects->angles.y);
        record->y += height;
        record->origin.z = brq_velocity_z(-0x40000, 0, g_brq_objects->angles.y);
        record->scale.z = record->scale.y = record->scale.x = FIXED_ONE;
        record->param_a = 0;
        record->param_b = 6;
        record->flags |= 1;
        aaa_play_sfx(0xaa23, 0, owner);
    }
    record->x = record->origin.x + owner->x;
    record->z = record->origin.z + owner->z;
    brq_draw_visible_actor((BrqObject *)record, 0, g_brqImpactMesh2, &record->angles,
                           (Vec3Fx *)&record->x, &record->scale, record->param_a + 19, 0, 0, 0);
    if (++record->param_a == 4)
        brq_clear_record(record);
}
