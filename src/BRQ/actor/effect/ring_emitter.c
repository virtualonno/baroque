#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"
#include "baroque/sys.h"

void brq_update_ring_emitter(BrqEntityRecord *record)
{
    BrqEntityRecord *child;
    BrqObject *owner;

    if (!(record->flags & 1)) {
        owner = record->owner;
        record->x = owner->x;
        record->z = owner->z;
        record->param_a = 12;
        record->param_b = 0;
        record->flags |= 1;
        aaa_play_sfx(0x126, 0, owner);
    }
    child = brq_attach_record((BrqObject *)&record, brq_update_ring_offsets);
    if (child) {
        child->x = record->x;
        child->z = record->z;
        child->param_b = record->param_b;
        child->displacement.z = g_brq_objects->angles.y;
        child->owner = record->owner;
        record->param_b++;
    }
    if (!--record->param_a)
        brq_clear_record(record);
}

void brq_update_ring_offsets(BrqEntityRecord *record)
{
    Vec3Fx position;
    Vec3Fx *offset;
    Uint16 flags;
    Fixed32 x, y, z;

    if (!(record->flags & 1)) {
        record->scale.x = 0x10000;
        record->scale.y = 0x10000;
        record->scale.z = 0x10000;
        record->param_a = 0;
        record->param_c = 0;
        record->flags |= 0x8001;
    }
    offset = &g_brq_ring_offsets[record->param_b];
    x = offset->x;
    y = offset->y;
    z = offset->z;
    brq_rotate_offset(&position, x, y, z + record->param_c,
                      0, 0, record->displacement.z);
    position.x += record->x;
    position.y -= 0x2a0000;
    position.z += record->z;
    flags = 0;
    if (record->param_a == 10)
        flags = 0x100;
    brq_draw_visible_actor((BrqObject *)record, 0, g_brqImpactMesh3, &record->angles,
                           &position, &record->scale, g_brq_particle_frames[record->param_a] + 23,
                           2, 0, flags);
    record->param_c -= g_brq_ring_steps[record->param_b & 3];
    if (++record->param_a == 9)
        brq_clear_record(record);
}
