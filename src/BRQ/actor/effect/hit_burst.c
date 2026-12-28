#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"
#include "baroque/sys.h"

/* The original passes the address of the record parameter, not its value,
 * to the pool in these emitters. */
void brq_emit_hit_triplet(BrqEntityRecord *record)
{
    BrqEntityRecord *child;
    BrqObject *owner;

    if (!(record->flags & 1)) {
        record->param_a = 3;
        record->flags |= 1;
        aaa_play_sfx(0x116, 0x200, record->owner);
    }
    child = brq_spawn_effect((BrqObject *)&record, brq_update_hit_burst);
    if (child) {
        owner = record->owner;
        if (!owner->update) {
            brq_clear_record(record);
            return;
        }
        child->y = owner->y + brq_shape_effect_height(owner);
        child->owner = record->owner;
        if (!--record->param_a)
            brq_clear_record(record);
    }
}

void brq_update_hit_burst(BrqEntityRecord *record)
{
    BrqObject *owner;
    Uint16 count, model, texture, i;

    if (!(record->flags & 1)) {
        record->scale.x = record->scale.y = record->scale.z = 0x60000;
        record->param_a = 0;
        record->param_b = 3;
        record->angles.z = brq_effect_random() & 0xff0000;
        record->flags |= 1;
    }
    owner = record->owner;
    if (owner == g_brq_objects) {
        record->x = owner->x + brq_velocity_x(0x300000, 0, owner->heading);
        record->z = owner->z + brq_velocity_z(0x300000, 0, owner->heading);
        record->y = -0x300000;
        record->angles.y = 0x800000;
    } else {
        record->x = owner->x;
        record->z = owner->z;
    }
    count = g_brq_hit_burst_counts[record->param_a];
    model = g_brq_hit_burst_counts[record->param_a + 1];
    texture = g_brq_hit_burst_counts[record->param_a + 2];
    for (i = 0; i < count; i++) {
        brq_draw_visible_actor((BrqObject *)record, 0, &g_brqHitTripletMeshes[model], &record->angles,
                               (Vec3Fx *)&record->x, &record->scale, texture + 49, 1, 0, 0);
        model++;
        texture++;
    }
    if (record->param_a == 15) {
        if (!--record->param_b) {
            brq_clear_record(record);
            return;
        }
        record->angles.z = brq_effect_random() & 0xff0000;
        record->param_a = 0;
    } else {
        record->param_a += 3;
    }
}

void brq_emit_hit_ring(BrqEntityRecord *record)
{
    BrqObject *owner = record->owner;
    Fixed32 height = brq_shape_effect_height(owner);
    BrqEntityRecord *child;
    Uint16 i;

    for (i = 0; i < 8; i++) {
        child = brq_attach_record((BrqObject *)&record, brq_update_ring_shard);
        if (child) {
            child->param_a = i;
            child->x = owner->x;
            child->y = owner->y + height;
            child->z = owner->z;
            child->param_b = g_brq_objects->angles.y;
        }
    }
    brq_clear_record(record);
}
