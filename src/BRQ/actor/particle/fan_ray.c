#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"

/* 06069ef8 */
void brq_emit_effect_fan(BrqEntityRecord *record)
{
    BrqEntityRecord *child;
    Fixed32 angle;
    Uint16 i;

    if (!(record->flags & 1)) {
        record->angles.z = -0x100000;
        record->param_a = 0;
        record->flags |= 0x8001;
    }
    angle = record->angles.z;
    for (i = 0; i < 3; i++) {
        child = brq_attach_record((BrqObject *)record, brq_update_fan_ray);
        if (child) {
            child->owner = record->owner;
            child->angles.z = angle;
        }
        angle += 0x150000 + (brq_effect_random() & 0x30000) * 2;
    }
    if (record->param_a) {
        brq_clear_record(record);
    } else {
        record->angles.z = (brq_effect_random() & 0x30000) * 2 - 0x58000;
        record->param_a++;
    }
}

/* 06069fcc */
void brq_update_fan_ray(BrqEntityRecord *record)
{
    BrqObject *owner;
    Vec3Fx position;
    Fixed32 height, jitter;

    owner = record->owner;
    if (!(record->flags & 1)) {
        record->scale.x = record->scale.z = FIXED_ONE;
        record->scale.y = 0xd0000 + (brq_effect_random() & 0x30000) * 2;
        height = brq_shape_effect_height(owner);
        jitter = (brq_effect_random() & 0x30000) - 0x20000;
        record->y += jitter + height;
        brq_rotate_offset(&position, (brq_effect_random() & 0x30000) - 0x20000,
                          0, 0, 0, 0, g_brq_objects->angles.y);
        record->x += position.x;
        record->z += position.z;
        record->displacement.x = 0;
        record->displacement.y = 0;
        record->displacement.z = 0;
        record->param_a = 0;
        record->param_b = brq_effect_random() & 3;
        record->param_c = 2;
        record->flags |= 0x8001;
    }
    if (record->param_b) {
        record->param_b--;
        return;
    }
    position.x = record->x + record->displacement.x + brq_velocity_x(-0x40000, 0, g_brq_objects->angles.y);
    position.y = record->y + record->displacement.y;
    position.z = record->z + record->displacement.z + brq_velocity_z(-0x40000, 0, g_brq_objects->angles.y);
    brq_draw_visible_actor((BrqObject *)record, 0, g_brq_fan_ray_mesh, &record->angles, &position,
                           &record->scale, 0, 0, &g_brq_fan_ray_shades[record->param_d.value], 0);
    brq_rotate_offset(&record->origin, 0, -0x80000, 0, record->angles.z, 0, g_brq_objects->angles.y);
    record->displacement.x += record->origin.x;
    record->displacement.y += record->origin.y;
    record->displacement.z += record->origin.z;
    record->scale.y -= 0x28000;
    record->param_a++;
    if (record->scale.y < 0xcccc) {
        if (!--record->param_c) {
            brq_clear_record(record);
            return;
        }
        record->scale.y = 0xd0000 + (brq_effect_random() & 0x30000) * 2;
        record->displacement.x = 0;
        record->displacement.y = 0;
        record->displacement.z = 0;
    }
}
