#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"

/* 06066248 */
void brq_update_flutter(BrqEntityRecord *record)
{
    Fixed32 x, z;

    if (!(record->flags & 1)) {
        record->angles.y = brq_effect_random() & 0xff0000;
        record->x += brq_velocity_x(g_brq_flutter_velocities[record->param_a * 2], 0, record->angles.y);
        record->y += g_brq_flutter_velocities[record->param_a * 2 + 1];
        record->z += brq_velocity_z(g_brq_flutter_velocities[record->param_a * 2], 0, record->angles.y);
        record->displacement.x = record->x;
        record->displacement.y = record->z;
        record->scale.x = record->scale.y = record->scale.z = FIXED_ONE;
        record->angles.z = (brq_effect_random() & 0x3f0000) - 0x200000;
        if (record->angles.z > 0) record->param_c = -0x40000;
        else record->param_c = 0x40000;
        record->param_b = brq_effect_random() & 0xff0000;
        record->param_d.value = 10;
        record->displacement.z = (brq_effect_random() & 0x30000) * 2;
        record->flags |= 0x8001;
    }
    if (record->y) {
        record->y += (record->angles.z < 0 ? -record->angles.z : record->angles.z) >> 4;
        if (record->y > 0) record->y = 0;
        record->angles.y = (record->angles.y + 0x30000) & 0xff0000;
        x = brq_velocity_x(record->displacement.z + 0x30000, 0, record->param_b);
        z = brq_velocity_z(record->displacement.z + 0x30000, 0, record->param_b);
        record->x = record->displacement.x + x;
        record->z = record->displacement.y + z;
        record->param_b = (record->param_b + 0x60000) & 0xff0000;
        if ((Sint32)record->param_c < 0) {
            record->angles.z -= 0x40000;
            if (record->angles.z < 0 && record->angles.z < -0x200000)
                record->param_c = 0x40000;
        } else {
            record->angles.z += 0x40000;
            if (record->angles.z > 0 && record->angles.z > 0x200000)
                record->param_c = -0x40000;
        }
    } else if (!--record->param_d.value) {
        brq_clear_record(record);
        return;
    }
    brq_draw_visible_actor((BrqObject *)record, 0, g_brqFlutterMesh, &record->angles,
                           (Vec3Fx *)&record->x, &record->scale, 48, 3, 0, 0);
}
