#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"
#include "baroque/sys.h"

/* 060699e0 */
void brq_update_burst_particle(BrqEntityRecord *record)
{
    Vec3Fx offset;

    if (!(record->flags & 1)) {
        brq_rotate_offset(&offset, 0, 0, record->param_a, 0, 0, record->param_b);
        record->x += offset.x;
        record->y = -0x230000 - (brq_effect_random() & 0x30000) * 2;
        record->z += offset.z;
        record->scale.x = record->scale.y = record->scale.z = 0x28000;
        record->param_a = 0;
        record->param_c = 0;
        record->angles.z = brq_effect_random() & 0xf80000;
        record->flags |= 0x8001;
    }
    brq_draw_visible_actor((BrqObject *)record, 0, g_brqImpactMesh3, &record->angles,
                           (Vec3Fx *)&record->x, &record->scale,
                           g_brq_particle_frames[record->param_a] + 23, 2, 0, 0);
    record->y -= 0x18000 + (brq_effect_random() & 0x30000);
    if (++record->param_a == 9)
        brq_clear_record(record);
}

/* 06069b08 */
void brq_emit_particle_ring(BrqEntityRecord *record)
{
    Fixed32 angle;
    Uint16 i;
    BrqEntityRecord *child;

    if (!(record->flags & 1)) {
        record->y = 0;
        record->param_a = 0x600000;
        record->param_b = brq_effect_random() & 0xfc0000;
        record->param_c = 1;
        record->flags |= 1;
    }
    brq_draw_visible_actor((BrqObject *)record, 0, g_brqParticleBurstMesh, &record->angles,
                           (Vec3Fx *)&record->x, &record->scale, 0, 0, g_brq_burst_shading, 0x100);
    if (!--record->param_c) {
        record->param_c = 2;
        angle = record->param_b;
        for (i = 0; i < 6; i++) {
            child = brq_attach_record((BrqObject *)record, brq_update_burst_particle);
            if (!child)
                break;
            child->x = record->x;
            child->z = record->z;
            child->param_b = angle;
            child->param_a = record->param_a;
            angle += 0x2aaaaa;
        }
        record->param_b = (record->param_b + 0x200000) & 0xff0000;
        record->param_a += 0x140000;
    }
    record->scale.x = record->scale.z += 0x6666;
    if (record->scale.x > 0xa0000)
        brq_clear_record(record);
}

/* 06069c4c */
void brq_update_homing_effect(BrqEntityRecord *record)
{
    Fixed32 heading;

    if (!(record->flags & 1)) {
        record->y = -0x280000;
        record->scale.x = record->scale.y = record->scale.z = 0x8000;
        brq_set_velocity(0xa0000, 0, record->angles.y, (BrqObject *)record);
        record->param_b = 300;
        record->param_c = 0;
        record->flags |= 0x8001;
    }
    record->scale.x = record->scale.y = record->scale.z ^= 0x2000;
    record->x += record->origin.x;
    record->z += record->origin.z;
    if (brq_ground_distance((BrqObject *)record, g_brq_objects) < 0x320000) {
        brq_clear_record(record);
        return;
    }
    if (!record->param_c && brq_ground_distance((BrqObject *)record, g_brq_objects) < 0x1000000) {
        record->param_c++;
        aaa_play_sfx(0xaa1f, 0x200, record);
    }
    brq_draw_visible_actor((BrqObject *)record, 0, g_brqHomingMesh, NULL,
                           (Vec3Fx *)&record->x, &record->scale, 0, 0, g_brq_particle_burst_shades, 0);
    if (!record->param_a) {
        record->param_a = 1;
        heading = brq_heading_to_object((BrqObject *)record, g_brq_objects) << 16;
        record->angles.y = brq_approach_yaw((BrqObject *)record, heading, 0x100000);
        brq_set_velocity(0xf0000, 0, record->angles.y, (BrqObject *)record);
    } else {
        record->param_a--;
    }
    if (!--record->param_b)
        brq_clear_record(record);
}

/* 06069dc0 */
void brq_update_scattered_particle(BrqEntityRecord *record)
{
    Vec3Fx offset;

    if (!(record->flags & 1)) {
        record->scale.x = record->scale.y = record->scale.z = 0x20000;
        brq_rotate_offset(&offset, (brq_effect_random() & 0x70000) - 0x20000,
                          0, 0, 0, 0, record->param_a);
        record->x += offset.x;
        record->z += offset.z;
        brq_set_velocity(0xb0000 + (brq_effect_random() & 0x30000), 0,
                         record->param_a, (BrqObject *)record);
        record->angles.z = brq_effect_random() & 0xf80000;
        record->param_a = 0;
        record->flags |= 0x8001;
    }
    brq_draw_visible_actor((BrqObject *)record, 0, g_brqImpactMesh3, &record->angles,
                           (Vec3Fx *)&record->x, &record->scale, record->param_a + 23, 2, 0, 0);
    brq_actor_integrate_velocity((BrqActor *)record);
    record->param_a += 1 + (brq_effect_random() & 1);
    if (record->param_a > 7)
        brq_clear_record(record);
}
