#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"

/* 06067958 */
void brq_update_bouncing_pair(BrqEntityRecord *record)
{
    Vec3Fx scale, position;
    Fixed32 angle;
    Uint16 active = 0;

    if (!(record->flags & 1)) {
        record->scale.x = 0x13333;
        record->scale.y = 0x8000;
        angle = (record->param_a + (brq_effect_random() & 0x7f0000)) & 0xff0000;
        record->origin.x = brq_velocity_x(0x18000, 0, angle);
        record->origin.z = brq_velocity_z(0x18000, 0, angle);
        record->origin.y = g_brq_bounce_heights[record->param_b];
        record->param_a = record->angles.z;
        record->angles.z = brq_effect_random() & 0xff0000;
        record->param_b = (brq_effect_random() & 0xf0000) + 0x60000;
        record->param_c = 0;
        record->param_d.value = 0;
        record->displacement.x = 0;
        record->displacement.y = 0;
        record->displacement.z = 0;
        record->param_e = 0;
        record->scale.z = -0x20000 - (brq_effect_random() & 0x1e000);
        if (record->y > -FIXED_ONE) record->y = -FIXED_ONE;
        record->flags |= 0x8001;
    }
    record->param_c += record->origin.x;
    record->param_d.value += record->origin.y;
    record->displacement.x += record->origin.z;
    position.x = record->x + record->param_c;
    position.y = record->y + record->param_d.value;
    position.z = record->z + record->displacement.x;
    if (position.y >= 0 && !(record->flags & 2)) {
        record->param_d.value = FIXED_ONE - record->y;
        record->origin.y = -(record->origin.y / 2);
        record->flags |= 2;
    }
    if (position.y < 0) {
        record->origin.y += 0xb333;
        record->angles.x += record->param_b;
        if (!(record->flags & 4)) {
            scale.x = scale.y = scale.z = record->scale.x;
            brq_draw_visible_actor((BrqObject *)record, 0, g_brqBounceTriangleMesh, &record->angles,
                                   &position, &scale, 0, 0, 0, 0);
        }
        if (record->flags & 2) record->flags ^= 4;
        active++;
    }
    record->displacement.y -= record->origin.x;
    record->displacement.z += record->scale.z;
    record->param_e -= record->origin.z;
    position.x = record->x + record->displacement.y;
    position.y = record->y + record->displacement.z;
    position.z = record->z + record->param_e;
    if (position.y >= 0 && !(record->flags & 8)) {
        record->displacement.z = FIXED_ONE - record->y;
        record->scale.z = -(record->scale.z / 2);
        record->flags |= 8;
    }
    if (position.y < 0) {
        record->scale.z += 0xb333;
        scale.x = scale.y = scale.z = record->scale.y;
        if (!(record->flags & 16))
            brq_draw_visible_actor((BrqObject *)record, 0, g_brqBounceQuadMesh, &record->angles,
                                   &position, &scale, 0, 0, 0, 0);
        if (record->flags & 8) record->flags ^= 16;
    }
    if (!active) brq_clear_record(record);
}
