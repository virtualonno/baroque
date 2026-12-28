#include "baroque/brq_internal.h"
#include "baroque/sys.h"
#include "baroque/brq_object.h"

/* 060687dc */
void brq_update_rising_flash(BrqEntityRecord *record)
{
    Uint16 delay[] = { 1, 1, 1, 1, 2, 2, 3, 4, 2 };

    record->y -= 0x10000;
    if (record->param_a < 8)
        brq_draw_visible_actor((BrqObject *)record, 0, g_brqImpactMesh3, &record->angles,
                               (Vec3Fx *)&record->x, &record->scale,
                               record->param_a + 23, 4, 0, 0x100);
    if (--record->param_c == 0) {
        if (++record->param_a == 8) {
            brq_clear_record(record);
            return;
        }
        record->param_c = delay[++record->param_b];
    }
    if (record->param_b > 5)
        record->scale.x = record->scale.y -= 0x1999;
}

/* 060688d8 */
void brq_start_rising_flash(BrqEntityRecord *record)
{
    if (!(record->flags & 1)) {
        aaa_play_sfx(0xaa0b, 0x200, record);
        record->y = -0x40000;
        record->scale.x = record->scale.y = record->scale.z = 0x28000;
        record->param_a = 0;
        record->param_b = 0;
        record->param_c = 1;
        record->param_d.value = 8;
        record->flags |= 1;
    }
    brq_update_rising_flash(record);
}

/* 06068960 */
void brq_start_forward_flash(BrqEntityRecord *record)
{
    BrqObject *owner;

    if (!(record->flags & 1)) {
        owner = record->owner;
        if (owner == g_brq_objects) {
            record->x += brq_velocity_x(0x80000, 0, owner->angles.y);
            record->z += brq_velocity_z(0x80000, 0, owner->angles.y);
            record->y += 0x80000;
        }
        record->scale.x = record->scale.y = record->scale.z = 0x28000;
        record->param_a = 0;
        record->param_b = 0;
        record->param_c = 1;
        record->param_d.value = 8;
        record->flags |= 1;
    }
    brq_update_rising_flash(record);
}

/* 06068a18 */
void brq_start_large_flash(BrqEntityRecord *record)
{
    if (!(record->flags & 1)) {
        if (record->owner == g_brq_objects) {
            record->x += brq_velocity_x(0x80000, 0, g_brq_objects->angles.y);
            record->z += brq_velocity_z(0x80000, 0, g_brq_objects->angles.y);
            record->y += 0x80000;
        } else {
            record->x += brq_velocity_x(-0x40000, 0, g_brq_objects->angles.y);
            record->z += brq_velocity_z(-0x40000, 0, g_brq_objects->angles.y);
            record->y -= 0x180000;
        }
        record->scale.x = record->scale.y = record->scale.z = 0x60000;
        record->param_a = 0;
        record->param_b = 0;
        record->param_c = 1;
        record->param_d.value = 8;
        record->flags |= 1;
    }
    brq_update_rising_flash(record);
}
