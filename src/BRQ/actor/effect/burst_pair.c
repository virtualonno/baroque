#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"
#include "baroque/render.h"

/* 06066cd4 */
void brq_update_burst_pair(BrqEntityRecord *record)
{
    Vec3Fx position, scale;
    Mat3x4Fx combined, tilt, yaw, roll;
    BrqObject *owner;
    Fixed32 angle, speed;
    Uint16 model;
    Uint32 active;

    if (!(record->flags & 1)) {
        owner = record->owner;
        if (owner == g_brq_objects) {
            record->x = owner->x + brq_velocity_x(0x200000, 0, owner->heading);
            record->z = owner->z + brq_velocity_z(0x200000, 0, owner->heading);
        } else {
            record->x = owner->x + brq_velocity_x(-0xc0000, 0, g_brq_objects->angles.y);
            record->z = owner->z + brq_velocity_z(-0xc0000, 0, g_brq_objects->angles.y);
        }
        record->y = record->displacement.x;
        speed = -((brq_effect_random() & 0x70000) + 0x60000);
        brq_rotate_offset(&position, 0, speed, 0, record->angles.z, 0, g_brq_objects->angles.y);
        record->x += position.x;
        record->y += position.y;
        record->z += position.z;
        position.x = 0;
        position.y = -((brq_effect_random() & 0x30000) + 0x60000);
        position.z = 0;
        MTH_SetRotation((brq_effect_random() & 0xf0000) + 0x100000, 0, 0, &tilt.rot);
        if (record->param_a != -FIXED_ONE) {
            angle = (brq_effect_random() & 0x70000) - 0x40000;
            angle += record->param_a;
            angle &= 0xff0000;
        } else {
            angle = (brq_effect_random() & 0x70000) - 0x40000;
            angle += record->param_b * 0x150000;
            angle &= 0xff0000;
        }
        MTH_SetRotation(0, 0, angle, &roll.rot);
        MTH_ComposeRotation(&tilt.rot, &roll.rot, &combined.rot);
        MTH_SetRotation(0, g_brq_objects->angles.y, 0, &yaw.rot);
        MTH_ComposeRotation(&combined.rot, &yaw.rot, &combined.rot);
        MTH_TransformDirection(&position, &combined.rot, &position);
        record->origin.x = position.x;
        record->origin.y = position.y;
        record->origin.z = position.z;
        record->param_e = 30;
        record->angles.x = (brq_effect_random() & 0x3f0000) * 8;
        record->angles.y = (brq_effect_random() & 0x3f0000) * 8;
        record->angles.z = (brq_effect_random() & 0x3f0000) * 8;
        record->displacement.x = g_brq_burst_pair_offsets[brq_effect_random() & 3] << 4;
        record->displacement.y = (brq_effect_random() & 0x7000) + 0x8000;
        /* The second fragment uses the scale vector for its position. */
        record->scale.x = record->x + (brq_effect_random() & 0x70000) - 0x40000;
        record->scale.y = record->y + (brq_effect_random() & 0x70000) - 0x40000;
        record->scale.z = record->z + (brq_effect_random() & 0x70000) - 0x40000;
        position.x = 0;
        position.y = -((brq_effect_random() & 0x30000) + 0x60000);
        position.z = 0;
        MTH_SetRotation((brq_effect_random() & 0xf0000) + 0x100000, 0, 0, &tilt.rot);
        MTH_SetRotation(0, 0, brq_effect_random() & 0xff0000, &roll.rot);
        MTH_ComposeRotation(&tilt.rot, &roll.rot, &combined.rot);
        MTH_SetRotation(0, g_brq_objects->angles.y, 0, &yaw.rot);
        MTH_ComposeRotation(&combined.rot, &yaw.rot, &combined.rot);
        MTH_TransformDirection(&position, &combined.rot, &position);
        record->param_b = position.x;
        record->param_c = position.y;
        record->param_d.value = position.z;
        record->displacement.x |= g_brq_burst_pair_offsets[brq_effect_random() & 3];
        record->displacement.z = (brq_effect_random() & 0x7000) + 0x8000;
        record->flags |= 0x8001;
    }
    scale.x = scale.y = scale.z = FIXED_ONE;
    active = 0;
    if (record->y < 0) {
        active++;
        record->x += record->origin.x;
        record->y += record->origin.y;
        record->z += record->origin.z;
        record->origin.y += record->displacement.y;
        model = record->displacement.x >> 4;
        brq_draw_visible_actor((BrqObject *)record, 0, &g_brqBurstPairMeshes[model], &record->angles,
                               (Vec3Fx *)&record->x, &scale, 0, 0, g_brq_burst_pair_shades, 0x100);
    }
    if (record->scale.y < 0) {
        active++;
        record->scale.x += record->param_b;
        record->scale.y += record->param_c;
        record->scale.z += record->param_d.value;
        record->param_c += record->displacement.z;
        model = record->displacement.x & 15;
        position.x = record->scale.x;
        position.y = record->scale.y;
        position.z = record->scale.z;
        brq_draw_visible_actor((BrqObject *)record, 0, &g_brqBurstPairMeshes[model], &record->angles,
                               &position, &scale, 0, 0, g_brq_burst_pair_shades, 0x100);
    }
    record->angles.x = (record->angles.x + 0xc0000) & 0xff0000;
    record->angles.y = (record->angles.y + 0x80000) & 0xff0000;
    record->angles.z = (record->angles.z + 0x60000) & 0xff0000;
    if (!--record->param_e || !active)
        brq_clear_record(record);
}
