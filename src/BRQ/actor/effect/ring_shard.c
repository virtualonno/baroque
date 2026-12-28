#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"
#include "baroque/render.h"
#include "baroque/brq_render.h"

/* 06066714 */
void brq_update_ring_shard(BrqEntityRecord *record)
{
    Vec3Fx offset;
    Mat3x4Fx matrix, pitch, yaw, roll;
    Fixed32 angle, jitter, speed;

    if (!(record->flags & 1)) {
        record->x += brq_velocity_x(-0x40000, 0, record->param_b);
        record->z += brq_velocity_z(-0x40000, 0, record->param_b);

        angle = ((brq_effect_random() & 0x1f0000) + 0x300000) & 0xff0000;
        jitter = ((brq_effect_random() & 0xf0000) - 0x80000) & 0xff0000;
        speed = -0x70000 - (brq_effect_random() & 0x30000);
        offset.x = 0;
        offset.y = speed;
        offset.z = 0;
        /* Tilt the initial vertical step, then turn it relative to the player. */
        MTH_SetRotation(angle, 0, 0, &pitch.rot);
        MTH_SetRotation(0, 0, 0x200000, &roll.rot);
        MTH_ComposeRotation(&pitch.rot, &roll.rot, &matrix.rot);
        MTH_SetRotation(0, (g_brq_objects->angles.y + jitter) & 0xff0000, 0, &yaw.rot);
        MTH_ComposeRotation(&matrix.rot, &yaw.rot, &matrix.rot);
        MTH_TransformDirection(&offset, &matrix.rot, &offset);

        record->displacement.x = offset.x;
        record->displacement.y = offset.y;
        record->displacement.z = offset.z;
        record->scale.x = record->scale.y = record->scale.z = FIXED_ONE;
        record->param_d.value = 0x18000;
        record->param_a &= 3;
        record->flags |= 0x8001;
    }

    record->x += record->displacement.x;
    record->y += record->displacement.y;
    record->z += record->displacement.z;
    brq_draw_visible_actor((BrqObject *)record, 0, &g_brqHitBurstMeshes[record->param_a], &record->angles,
                           (Vec3Fx *)&record->x, &record->scale, 0, 0, 0, 0);
    record->param_d.value -= 0x4ccc;
    if (record->param_d.value <= 0)
        brq_clear_record(record);
}
