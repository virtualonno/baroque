#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"

typedef union ShardCounters {
    Uint32 word;
    Uint16 pair[2];
    Uint8 count[4];
} ShardCounters;

/* 06068394 */
void brq_update_scatter_shards(BrqEntityRecord *record)
{
    Vec3Fx position, offset, scale;
    ShardCounters frames, delays;
    Fixed32 angle, speed;
    Uint16 i;

    if (!(record->flags & 1)) {
        record->param_a = 0;
        record->param_b = 0x01000100;
        /* The launch angle is only needed until these velocity components replace it. */
        angle = record->param_c;
        speed = -((brq_effect_random() & 0x7c000) + 0x40000);
        brq_rotate_offset(&offset, 0, speed, 0, angle, 0, g_brq_objects->heading);
        record->param_c = offset.x;
        record->param_d.value = offset.y;
        record->displacement.x = offset.z;
        record->displacement.y = offset.x * 2;
        record->displacement.z = offset.y * 2;
        record->param_e = offset.z * 2;
        speed = -((brq_effect_random() & 0x7c000) + 0x40000);
        angle += 0x400000;
        brq_rotate_offset(&offset, 0, speed, 0, angle, 0, g_brq_objects->heading);
        record->scale.x = offset.x;
        record->scale.y = offset.y;
        record->scale.z = offset.z;
        record->origin.x = offset.x * 2;
        record->origin.y = offset.y * 2;
        record->origin.z = offset.z * 2;
        record->flags |= 0x8001;
    }
    scale.x = scale.y = scale.z = 0x28000;
    /* Stagger the two opposing pairs by one frame, each with its own animation counter. */
    frames.word = record->param_a;
    delays.word = record->param_b;
    if (frames.count[0] != 8 && !delays.count[0]) {
        position.x = record->x + record->origin.x;
        position.y = record->y + record->origin.y;
        position.z = record->z + record->origin.z;
        record->angles.z = brq_effect_random() & 0xf80000;
        brq_draw_visible_actor((BrqObject *)record, 0, g_brqImpactMesh3, &record->angles,
                               &position, &scale, frames.count[0] + 23, 2, 0, 0);
        frames.count[0]++;
    }
    if (frames.count[1] != 8 && !delays.count[1]) {
        position.x = record->x - record->origin.x;
        position.y = record->y - record->origin.y;
        position.z = record->z - record->origin.z;
        record->angles.z = brq_effect_random() & 0xf80000;
        brq_draw_visible_actor((BrqObject *)record, 0, g_brqImpactMesh3, &record->angles,
                               &position, &scale, frames.count[1] + 23, 2, 0, 0);
        frames.count[1]++;
    }
    record->origin.x += record->scale.x;
    record->origin.y += record->scale.y;
    record->origin.z += record->scale.z;
    record->scale.x += -(Sint32)record->scale.x / 10;
    record->scale.y += -(Sint32)record->scale.y / 10;
    record->scale.z += -(Sint32)record->scale.z / 10;
    if (frames.count[2] != 8 && !delays.count[2]) {
        position.x = record->x + record->displacement.y;
        position.y = record->y + record->displacement.z;
        position.z = record->z + record->param_e;
        record->angles.z = brq_effect_random() & 0xf80000;
        brq_draw_visible_actor((BrqObject *)record, 0, g_brqImpactMesh3, &record->angles,
                               &position, &scale, frames.count[2] + 23, 2, 0, 0);
        frames.count[2]++;
    }
    if (frames.count[3] != 8 && !delays.count[3]) {
        position.x = record->x - record->displacement.y;
        position.y = record->y - record->displacement.z;
        position.z = record->z - record->param_e;
        record->angles.z = brq_effect_random() & 0xf80000;
        brq_draw_visible_actor((BrqObject *)record, 0, g_brqImpactMesh3, &record->angles,
                               &position, &scale, frames.count[3] + 23, 2, 0, 0);
        frames.count[3]++;
    }
    if (!delays.pair[1]) {
        record->displacement.y += record->param_c;
        record->displacement.z += record->param_d.value;
        record->param_e += record->displacement.x;
        record->param_c += -(Sint32)record->param_c / 10;
        record->param_d.value += -(Sint32)record->param_d.value / 10;
        record->displacement.x += -(Sint32)record->displacement.x / 10;
    }
    for (i = 0; i < 4; i++) {
        if (delays.count[i])
            delays.count[i]--;
    }
    record->param_a = frames.word;
    record->param_b = delays.word;
    if (record->param_a == 0x08080808)
        brq_clear_record(record);
}
