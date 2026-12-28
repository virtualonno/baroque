#include "baroque/brq_internal.h"
#include "baroque/sys.h"
#include "baroque/brq_object.h"

/* 06066a38 */
void brq_update_burst_charge(BrqEntityRecord *record)
{
    Vec3Fx offset;
    BrqObject *owner;
    BrqEntityRecord *child;

    if (!(record->flags & 1)) {
        record->scale.x = record->scale.y = record->scale.z = 0x3000;
        record->angles.x = 0;
        record->angles.y = 0;
        record->angles.z = (g_brq_charge_roll_steps[record->param_b] + record->angles.z) & 0xff0000;
        record->origin.y = 0;
        record->param_a = 0;
        record->param_e = 15 - record->param_b;
        record->param_c = 0;
        record->param_d.value = record->param_b;
        if (record->param_b > 2) {
            record->param_b -= 3;
        }
        record->param_e = 8;
        record->flags |= 1;
    }
    owner = record->owner;
    if (owner == g_brq_objects) {
        record->x = g_brq_objects->x + brq_velocity_x(0x200000, 0, g_brq_objects->heading);
        record->z = g_brq_objects->z + brq_velocity_z(0x200000, 0, g_brq_objects->heading);
        brq_rotate_offset(&offset, 0, g_brq_charge_angles[record->origin.y], 0,
                          record->angles.z ^ 0x800000, 0, g_brq_objects->heading);
        record->displacement.x = -0x300000;
    } else {
        record->x = owner->x + brq_velocity_x(-0x100000, 0, g_brq_objects->angles.y);
        record->z = owner->z + brq_velocity_z(-0x100000, 0, g_brq_objects->angles.y);
        brq_rotate_offset(&offset, 0, g_brq_charge_angles[record->origin.y], 0,
                          record->angles.z ^ 0x800000, 0, g_brq_objects->angles.y);
    }
    record->y = record->displacement.x;
    record->x += offset.x;
    record->y += offset.y;
    record->z += offset.z;
    if (record->origin.y != 2) record->origin.y++;
    brq_draw_visible_actor((BrqObject *)record, 0, &g_brqBurstChargeMeshes[record->param_b], &record->angles,
                           (Vec3Fx *)&record->x, &record->scale, 0, 0, g_brqBurstChargeShades[record->param_b], 0);
    if (record->scale.z != g_brq_charge_scales[record->param_b]) {
        record->scale.x = record->scale.y = record->scale.z += 0x5000;
        if (record->scale.x > g_brq_charge_scales[record->param_b])
            record->scale.x = record->scale.y = record->scale.z = g_brq_charge_scales[record->param_b];
    } else if (!--record->param_e) {
        aaa_play_sfx(0x115, 0x200, record);
        record->flags = 0;
        record->update = brq_update_burst_pair;
        record->param_a = -FIXED_ONE;
        record->param_b = record->param_d.value * 2;
        record->angles.z ^= 0x800000;
        child = brq_spawn_effect((BrqObject *)record, brq_update_burst_pair);
        if (child) {
            child->displacement.x = record->displacement.x;
            child->param_a = -FIXED_ONE;
            child->owner = record->owner;
            child->param_b = record->param_b + 1;
            child->angles.z = record->angles.z;
        }
    }
}
