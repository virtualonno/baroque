#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"

/* 060697b0 */
void brq_update_trail_pair(BrqEntityRecord *record)
{
    Vec3Fx offset;
    BrqObject *player;

    if (!(record->flags & 1)) {
        player = g_brq_objects;
        brq_rotate_offset(&offset, 0, 0, 0x120000, 0, 0, player->heading - 0x200000);
        record->x = player->x + offset.x;
        record->z = player->z + offset.z;
        record->y = 0;
        brq_rotate_offset(&offset, 0, 0, 0x120000, 0, 0, player->heading + 0x600000);
        record->origin.x = player->x + offset.x;
        record->origin.z = player->z + offset.z;
        record->origin.y = 0;
        record->scale.x = 0x20000;
        record->scale.y = record->scale.z = 0x38000;
        record->angles.y = player->heading;
        record->angles.x = 0x400000;
        record->param_a = 200;
        record->flags |= 0x8001;
    }
    if (record->param_a) {
        record->param_a--;
    } else {
        record->scale.x -= 0x2000;
        record->scale.y = record->scale.z -= 0x3800;
        if (record->scale.x < 0) {
            brq_clear_record(record);
            return;
        }
    }
    brq_draw_visible_actor((BrqObject *)record, 0, g_brqImpactMesh4, &record->angles,
                           (Vec3Fx *)&record->x, &record->scale, 32, 2, 0, 0x100);
    brq_draw_visible_actor((BrqObject *)record, 0, g_brqImpactMesh4, &record->angles,
                           &record->origin, &record->scale, 32, 2, 0, 0x100);
}

/* 06069924 */
void brq_emit_player_trail(BrqEntityRecord *record)
{
    BrqObject *player = g_brq_objects;

    if (!(record->flags & 1)) {
        record->x = player->x;
        record->z = player->z;
        record->param_a = 200;
        record->param_b = 5;
        record->param_c = 2;
        record->flags |= 0x8001;
    }
    if (!--record->param_a) {
        brq_clear_record(record);
    } else if (!--record->param_b) {
        record->param_b = 5;
        if (brq_ground_distance((BrqObject *)record, player) > 0x460000) {
            brq_attach_record((BrqObject *)record, brq_update_trail_pair);
            record->x = player->x;
            record->z = player->z;
            if (!--record->param_c)
                brq_clear_record(record);
        }
    }
}
