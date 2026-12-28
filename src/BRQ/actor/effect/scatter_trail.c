#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"

/* 0606ad34 */
void brq_update_scatter_trail(BrqEntityRecord *record)
{
    Vec3Fx position, angles;
    union { Sint32 word; Uint8 frame[4]; } frames;
    Fixed32 angle;
    Uint16 i, bit, frame;

    if (!(record->flags & 1)) {
        record->scale.x = record->scale.y = record->scale.z = 0x28000;
        record->param_a = 1;
        record->displacement.x = 0;
        record->displacement.y = 0;
        switch (record->param_b) {
        case 0:
            record->angles.y = g_brq_objects->heading;
            record->angles.z = brq_effect_random() & 0xff0000;
            break;
        case 1:
            record->angles.y = brq_effect_random() & 0xff0000;
            brq_set_velocity(0xd0000, 0, record->angles.y, (BrqObject *)record);
            record->origin.y = -0xd0000;
            break;
        }
        record->flags |= 1;
    }
    switch (record->param_b) {
    case 0:
        angle = record->angles.z;
        bit = 1;
        angles.x = angles.y = 0;
        for (i = 0; i < 8; i++) {
            if (record->param_a & bit) {
                brq_rotate_offset(&position, 0, -0x1a0000, 0, angle, 0, record->angles.y);
                position.x += record->x;
                position.y += record->y;
                position.z += record->z;
                if (i < 4) frames.word = record->displacement.x;
                else frames.word = record->displacement.y;
                frame = frames.frame[i & 3];
                if (frame != 8) {
                    angles.z = brq_effect_random() & 0xf80000;
                    brq_draw_visible_actor((BrqObject *)record, 0, g_brqImpactMesh3, &angles,
                                           &position, &record->scale, frame + 23, 2, 0, 0);
                    frame++;
                    frames.frame[i & 3] = frame;
                    if (i < 4) record->displacement.x = frames.word;
                    else record->displacement.y = frames.word;
                }
            }
            angle += 0x200000;
            bit <<= 1;
        }
        if (record->param_a != 255)
            record->param_a |= record->param_a << 1;
        else if (record->displacement.x + record->displacement.y == 0x10101010)
            brq_clear_record(record);
        break;
    case 1:
        bit = 1;
        angles.x = angles.y = 0;
        position.x = record->x;
        position.y = record->y;
        position.z = record->z;
        for (i = 0; i < 8; i++) {
            if (record->param_a & bit) {
                if (i < 4) frames.word = record->displacement.x;
                else frames.word = record->displacement.y;
                frame = frames.frame[i & 3];
                if (frame != 8) {
                    angles.z = brq_effect_random() & 0xf80000;
                    brq_draw_visible_actor((BrqObject *)record, 0, g_brqImpactMesh3, &angles,
                                           &position, &record->scale, frame + 23, 2, 0, 0);
                    frame++;
                    frames.frame[i & 3] = frame;
                    if (i < 4) record->displacement.x = frames.word;
                    else record->displacement.y = frames.word;
                }
            }
            position.x += record->origin.x;
            position.y += record->origin.y;
            position.z += record->origin.z;
            bit <<= 1;
        }
        if (record->param_a != 255)
            record->param_a |= record->param_a << 1;
        else if (record->displacement.x + record->displacement.y == 0x10101010)
            brq_clear_record(record);
        break;
    default:
        return;
    }
}
