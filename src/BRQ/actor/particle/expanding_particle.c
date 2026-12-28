#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"

/* 0606b034 */
void brq_expand_particle(BrqEntityRecord *record)
{
    Fixed32 heading;

    if (!(record->flags & 1)) {
        record->y = -0x2e0000;
        heading = (brq_effect_random() & 0x3f0000) - 0x200000;
        heading *= 2;
        heading = (g_brq_objects->heading + heading) & 0xff0000;
        record->origin.x = brq_velocity_x(0x48000, 0, heading);
        record->origin.z = brq_velocity_z(0x48000, 0, heading);
        record->origin.y = g_brq_particle_heights[brq_effect_random() & 7];
        record->param_a = 5;
        record->param_b = 4;
        record->angles.z = brq_effect_random() & 0xf80000;
        record->flags |= 1;
    }
    if (record->param_c) {
        record->param_c--;
        return;
    } else {
        if (record->scale.z < 0xf0000) {
            record->scale.x = record->scale.y = record->scale.z += 0xb333;
        } else {
            brq_clear_record(record);
            return;
        }
        record->x += record->origin.x;
        record->y += record->origin.y;
        record->z += record->origin.z;
        brq_draw_visible_actor((BrqObject *)record, 0, g_brq_expanding_particle_mesh, &record->angles,
                               (Vec3Fx *)&record->x, &record->scale, record->param_a, 0, 0, 0);
        if (record->param_a != 8 && !--record->param_b) {
            record->param_a++;
            record->param_b = 4;
        }
    }
}
