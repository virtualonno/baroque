#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"

typedef union FanCounters {
    Uint32 word;
    Uint8 count[4];
} FanCounters;

/* The four stretch factors occupy displacement and the following word. */
#define FAN_STRETCH(r, i) ((&((r)->displacement.x))[i])

/* 06065be8 */
void brq_update_drifting_fan(BrqEntityRecord *record)
{
    Vec3Fx position, scale, angles;
    Fixed32 sizes[4], heights[4];
    FanCounters delay, hold;
    BrqObject *owner;
    Uint16 i, index, active;

    if (!(record->flags & 1)) {
        record->param_a = 0x03020100;
        record->param_b = brq_effect_random() & 3;
        record->param_c = 0x06060606;
        index = brq_effect_random() & 7;
        record->displacement.x = g_brq_fan_displacements[index];
        record->displacement.y = g_brq_fan_displacements[(index + 1) & 7];
        record->displacement.z = g_brq_fan_displacements[(index + 2) & 7];
        record->param_e = g_brq_fan_displacements[(index + 3) & 7];
        record->angles.y = record->angles.x = record->origin.y = record->origin.z =
            brq_shape_effect_height(record->owner) + g_brq_fan_heights[record->param_b * 2 + 1];
        record->scale.x = record->scale.y = record->scale.z = record->origin.x = FIXED_ONE;
        record->flags |= 1;
    }
    owner = record->owner;
    if (owner->flags & 0x1000) {
        brq_clear_record(record);
        return;
    }
    record->x = owner->x + brq_velocity_x(-0x40000, 0, g_brq_objects->angles.y);
    record->z = owner->z + brq_velocity_z(-0x40000, 0, g_brq_objects->angles.y);
    index = record->param_b;
    /* Unpack the four independent sprites from the shared effect record. */
    sizes[0] = record->scale.x;
    sizes[1] = record->scale.y;
    sizes[2] = record->scale.z;
    sizes[3] = record->origin.x;
    heights[0] = record->angles.y;
    heights[1] = record->angles.x;
    heights[2] = record->origin.y;
    heights[3] = record->origin.z;
    delay.word = record->param_a;
    hold.word = record->param_c;
    angles.x = angles.y = angles.z = 0;
    active = 0;
    for (i = 0; i < 4; i++) {
        if (!(delay.count[i] & 15) && sizes[i] > 0x4ccc) {
            active++;
            heights[i] -= 0x9999;
            position.y = heights[i];
            position.x = record->x + brq_velocity_x(g_brq_fan_heights[index * 2], 0,
                                                    g_brq_objects->angles.y + 0x400000);
            position.z = record->z + brq_velocity_z(g_brq_fan_heights[index * 2], 0,
                                                    g_brq_objects->angles.y + 0x400000);
            scale.z = FIXED_ONE;
            scale.x = sizes[i];
            scale.y = FAN_STRETCH(record, i);
            brq_draw_visible_actor((BrqObject *)record, 0, g_brqDriftingFanMesh, &angles,
                                   &position, &scale, delay.count[0] + 41, 1, 0, 3);
            FAN_STRETCH(record, i) += g_brq_fan_stretch_steps[index];
            if (!hold.count[i])
                sizes[i] -= 0x1999;
            else
                hold.count[i]--;
        }
        if (delay.count[i]) delay.count[i]--;
        index = (index + 1) & 3;
    }
    if (!active) {
        brq_clear_record(record);
        return;
    }
    record->angles.y = heights[0];
    record->angles.x = heights[1];
    record->origin.y = heights[2];
    record->origin.z = heights[3];
    record->scale.x = sizes[0];
    record->scale.y = sizes[1];
    record->scale.z = sizes[2];
    record->origin.x = sizes[3];
    record->param_a = delay.word;
    record->param_c = hold.word;
}
