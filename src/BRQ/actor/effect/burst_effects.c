#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"
#include "baroque/sys.h"

/* 0606b1a8 */
void brq_spawn_effect_burst(BrqObject *owner)
{
    BrqEntityRecord *record;
    Uint16 i;

    brq_effect_random();
    for (i = 0; i < 16; i++) {
        record = brq_spawn_effect(owner, brq_expand_particle);
        if (record != NULL) {
            record->param_c = (i >> 1) + 1;
        }
    }
}

/* 0606b1f8 */
void brq_spawn_single_effect(BrqObject *owner)
{
    brq_spawn_effect(owner, brq_update_burst_scale);
}

void brq_update_burst_scale(BrqEntityRecord *record)
{
    Vec3Fx position;
    Fixed32 scale[] = { FIXED_ONE, 0xcccc, 0x9999, 0x6666, 0x9999, 0xcccc };
    BrqObject *owner = record->owner;

    if (owner->flags & 0x1000) {
        brq_clear_record(record);
        return;
    }
    if (!(record->flags & 1)) {
        record->param_a = 0;
        record->param_b = 5;
        record->flags |= 1;
        aaa_play_sfx(0xaa23, 0x200, owner);
    }
    position.x = owner->x + brq_velocity_x(-0x40000, 0, g_brq_objects->angles.y);
    position.z = owner->z + brq_velocity_z(-0x40000, 0, g_brq_objects->angles.y);
    position.y = owner->y + brq_shape_effect_height(owner);
    record->scale.x = record->scale.y = record->scale.z = scale[record->param_a];
    brq_draw_visible_actor((BrqObject *)record, 0, g_brqImpactMesh2, &record->angles,
                           &position, &record->scale, 69, 0, 0, 0);
    record->angles.z -= 0xc0000;
    if (++record->param_a == 6) {
        record->param_a = 0;
        if (!--record->param_b)
            brq_clear_record(record);
    }
}
