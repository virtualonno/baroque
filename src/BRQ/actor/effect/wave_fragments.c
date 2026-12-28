#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"

/* 06065134: The two fragments share a model but scatter independently.
 * The scale vector doubles as the second fragment's position. */
void brq_update_wave_fragments(BrqEntityRecord *record)
{
    Vec3Fx position, scale;
    Fixed32 side, speed, angle, turn, yaw;

    if (!(record->flags & 1)) {
        side = record->scale.x;
        record->scale.x = record->x += brq_velocity_x(0x200000, 0, record->param_b);
        record->scale.z = record->z += brq_velocity_z(0x200000, 0, record->param_b);
        record->scale.y = record->y;

        angle = (brq_effect_random() & 0x1f0000) + 0x200000 + record->angles.z;
        if (side < 0)
            angle = ~angle + 1;
        turn = brq_effect_random() & 0xf0000;
        speed = -0x70000 - (brq_effect_random() & 0x30000);
        yaw = turn + 0x280000;
        brq_rotate_offset(&position, 0, speed, 0, angle, 0,
                          (g_brq_objects->angles.y + yaw) & 0xff0000);
        record->origin.x = position.x;
        record->origin.y = position.y;
        record->origin.z = position.z;

        angle = (brq_effect_random() & 0x1f0000) + 0x200000 + record->angles.z;
        if (side < 0)
            angle = ~angle + 1;
        turn = brq_effect_random() & 0xf0000;
        speed = -0x70000 - (brq_effect_random() & 0x30000);
        yaw = turn + 0x280000;
        brq_rotate_offset(&position, 0, speed, 0, angle, 0,
                          (g_brq_objects->angles.y + yaw) & 0xff0000);
        record->displacement.y = position.x;
        record->displacement.z = position.y;
        record->param_e = position.z;

        record->angles.z = 0;
        record->param_d.value = 0x18000;
        record->param_a = brq_effect_random() & 3;
        record->flags |= 0x8001;
    }

    scale.x = scale.y = scale.z = 0x9999;
    record->x += record->origin.x;
    record->y += record->origin.y;
    record->z += record->origin.z;
    brq_draw_visible_actor((BrqObject *)record, 0, g_brqFlashFrames[record->param_a], &record->angles,
                           (Vec3Fx *)&record->x, &scale, 0, 0, 0, 0);

    record->scale.x += record->displacement.y;
    record->scale.y += record->displacement.z;
    record->scale.z += record->param_e;
    brq_draw_visible_actor((BrqObject *)record, 0, g_brqFlashFrames[record->param_a], &record->angles,
                           &record->scale, &scale, 0, 0, 0, 0);

    record->param_d.value -= 0x4ccc;
    if (record->param_d.value <= 0)
        brq_clear_record(record);
}
