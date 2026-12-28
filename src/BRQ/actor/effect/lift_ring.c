#include "baroque/brq_internal.h"
#include "baroque/sys.h"
#include "baroque/brq_object.h"

/* 0606760c */
void brq_update_lift_ring(BrqEntityRecord *record)
{
    Vec3Fx angles, scale;
    BrqObject *owner;
    Uint16 i;

    owner = record->owner;
    if (!(record->flags & 1)) {
        record->param_a = FIXED_ONE;
        record->param_b = 0;
        record->param_c = 5;
        record->param_d.value = 1;
        record->origin.x = record->x;
        record->origin.z = record->z;
        aaa_play_sfx(0x118, 0x200, owner);
        record->flags |= 1;
    }
    angles.y = angles.x = angles.z = 0;
    if (owner != g_brq_objects) {
        record->x = record->origin.x + brq_velocity_x(-0x40000, 0, g_brq_objects->angles.y);
        record->z = record->origin.z + brq_velocity_z(-0x40000, 0, g_brq_objects->angles.y);
    } else {
        record->y = -0x300000;
        record->x = owner->x + brq_velocity_x(0x100000, 0, owner->angles.y);
        record->z = owner->z + brq_velocity_z(0x100000, 0, owner->angles.y);
    }
    if (record->param_b != 8) {
        scale.z = scale.x = scale.y = record->param_a;
        brq_draw_visible_actor((BrqObject *)record, 0, g_brqLiftRingSegments, &angles,
                               (Vec3Fx *)&record->x, &scale, 0, 0, g_brqLiftRingShadeFrames[record->param_b], 0);
        record->param_a += 0x8000;
        record->param_b++;
    }
    if (owner == g_brq_objects) {
        angles.z = record->angles.z;
        for (i = 0; i < 8; i++) {
            brq_draw_visible_actor((BrqObject *)record, 0, g_brqLiftRingMesh, &angles,
                                   (Vec3Fx *)&record->x, &record->scale, 0, 0, g_brq_lift_ring_shades, 0);
            angles.z += 0x200000;
        }
        record->angles.z = (record->angles.z + 0x20000) & 0xff0000;
        if (record->param_d.value) brq_spawn_effect(owner, brq_update_rising_mote);
        record->param_d.value ^= 1;
    }
    if (record->scale.y < 0xc0000)
        record->scale.y += FIXED_ONE;
    else if (record->param_c)
        record->param_c--;
    else if (!(record->scale.x -= 0x2000))
        brq_clear_record(record);
}
