#include "baroque/brq_internal.h"
#include "baroque/sys.h"
#include "baroque/brq_object.h"

typedef union BrqLiftColumn {
    Sint32 word;
    struct BrqLiftColumnParts { Sint16 height, speed; } parts;
} BrqLiftColumn;

typedef struct BrqColumnState {
    unsigned char pad_0x00[0x70];
    Sint32 column[4];
} BrqColumnState;
typedef BrqColumnState BrqColumnStateAlias __attribute__((__may_alias__));

void brq_update_lift_columns(BrqEntityRecord *record)
{
    Vec3Fx offset, position;
    union { Sint32 word; Uint8 index[4]; } frames;
    Sint32 *state;
    BrqLiftColumn column;
    BrqObject *owner;
    Uint16 i;
    Uint16 active;

    if (!(record->flags & 1)) {
        aaa_play_sfx(0x114, 0x200, record);
        record->displacement.x = record->displacement.y = record->displacement.z = record->param_e = 0x01000500;
        record->scale.x = record->scale.z = FIXED_ONE;
        record->param_a = 0;
        record->param_b = 1;
        record->origin.y = 0x50000;
        record->flags |= 1;
    }
    owner = record->owner;
    if (owner == g_brq_objects) {
        record->x = owner->x + brq_velocity_x(0x300000, 0, owner->heading);
        record->z = owner->z + brq_velocity_z(0x300000, 0, owner->heading);
    } else {
        record->x = owner->x + brq_velocity_x(-0x40000, 0, g_brq_objects->angles.y);
        record->z = owner->z + brq_velocity_z(-0x40000, 0, g_brq_objects->angles.y);
    }
    position.y = 0;
    frames.word = record->param_a;
    active = 0;
    for (i = 0; i < record->param_b; i++) {
        brq_rotate_offset(&offset, g_brq_lift_column_angles[i], 0, 0, 0, 0, g_brq_objects->angles.y);
        state = &((BrqColumnStateAlias *)((Uint8 *)record + i * 4))->column[0];
        position.x = record->x + offset.x;
        position.z = record->z + offset.z;
        column.word = *state;
        if (column.parts.height <= 0) continue;
        column.parts.height += column.parts.speed;
        record->scale.y = column.parts.height * 256;
        if (record->scale.y <= 0) continue;
        active++;
        column.parts.speed -= 0xe0;
        brq_draw_visible_actor((BrqObject *)record, 0, g_brqLiftColumnMesh, &record->angles,
                               &position, &record->scale, g_brq_lift_column_frames[frames.index[i]] + 16,
                               0, g_brq_lift_column_shades, 7);
        frames.index[i] = (frames.index[i] + 1) & 3;
        *state = column.word;
    }
    record->param_a = frames.word;
    if (record->param_b < 4) record->param_b++;
    else if (!active) brq_clear_record(record);
}
