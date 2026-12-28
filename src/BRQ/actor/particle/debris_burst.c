#include "baroque/brq_internal.h"
#include "baroque/sys.h"
#include "baroque/brq_object.h"

/* 060656a4 */
void brq_update_debris_burst(BrqEntityRecord *record)
{
    BrqObject *owner = record->owner;
    BrqEntityRecord *child;

    if (!(record->flags & 1)) {
        record->y += brq_shape_effect_height(owner);
        record->scale.x = record->scale.y = record->scale.z = 0x40000;
        record->param_a = 0;
        record->param_b = 1;
        record->flags |= 1;
        aaa_play_sfx(0x128, 0, owner);
    }
    record->x += brq_velocity_x(0x40000, 0, (g_brq_objects->angles.y + 0xc00000) & 0xff0000);
    record->z += brq_velocity_z(0x40000, 0, (g_brq_objects->angles.y + 0xc00000) & 0xff0000);
    brq_draw_visible_actor((BrqObject *)record, 0, g_brqDebrisMesh, &record->angles,
                           (Vec3Fx *)&record->x, &record->scale, record->param_a + 35, 2, 0, 0);
    if (record->param_a == 4) {
        brq_clear_record(record);
        return;
    }
    record->param_a++;
    /* Both allocations use the address of the record parameter. */
    child = brq_attach_record((BrqObject *)&record, brq_update_debris);
    if (child) {
        child->x = record->x + brq_velocity_x(0xb0000, 0, (g_brq_objects->angles.y + 0x400000) & 0xff0000);
        child->y = record->y - 0x80000;
        child->z = record->z + brq_velocity_z(0xb0000, 0, (g_brq_objects->angles.y + 0x400000) & 0xff0000);
        child->param_a = (brq_effect_random() & 0x1f0000) + 0x900000;
        child->param_c = record->param_a & 1;
    }
    child = brq_attach_record((BrqObject *)&record, brq_update_debris);
    if (child) {
        child->x = record->x + brq_velocity_x(0xb0000, 0, (g_brq_objects->angles.y + 0x400000) & 0xff0000);
        child->y = record->y - 0x80000;
        child->z = record->z + brq_velocity_z(0xb0000, 0, (g_brq_objects->angles.y + 0x400000) & 0xff0000);
        child->param_a = (brq_effect_random() & 0x1f0000) + 0x900000;
        child->param_c = (record->param_a & 1) ^ 1;
    }
}
