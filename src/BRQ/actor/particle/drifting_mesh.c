#include "baroque/brq_internal.h"
#include "baroque/brq_player.h"
#include "baroque/render.h"

/* 0606e114 */
void brq_update_drifting_mesh(BrqEntityRecord *record)
{
    if (!(record->flags & 1)) {
        record->scale.x = 0xccc;
        record->scale.y = 0x1999;
        record->origin.y = 0x10000;
        record->y = 0xa0000;
        record->angles.z = 0x800000;
        record->param_a = 0;
        record->flags |= 1;
    }
    if ((BRQ_PLAYER->flags & 2) &&
        ((BRQ_PLAYER->equipped && brq_ground_distance((BrqObject *)record, g_brq_objects) < 0x1000000) ||
         (!BRQ_PLAYER->equipped && brq_ground_distance((BrqObject *)record, g_brq_objects) < 0x800000))) {
        record->origin.x = brq_velocity_x(0x60000, 0, g_brq_objects->angles.y);
        record->origin.z = brq_velocity_z(0x60000, 0, g_brq_objects->angles.y);
    }
    record->origin.y += 0x1999;
    record->y -= record->origin.y;
    if (record->y < -0x800000) {
        brq_clear_record(record);
        return;
    }
    record->angles.y = g_brq_objects->angles.y;
    aaa_submit_mesh_node(NULL, (const RenderMesh *)g_brq_drifting_mesh, &record->angles, (Vec3Fx *)&record->x,
                         &record->scale, 2, 0, g_brq_drifting_shades, 0);
    record->x += record->origin.x;
    record->z += record->origin.z;
    if (record->origin.x > 0) {
        if (record->origin.x > 0x20000) record->origin.x -= 0x10000;
        else record->origin.x -= 0x3333;
    } else if (record->origin.x < 0) {
        if (record->origin.x < -0x20000) record->origin.x += 0x10000;
        else record->origin.x += 0x3333;
    }
    if (record->origin.z > 0) {
        if (record->origin.z > 0x20000) record->origin.z -= 0x10000;
        else record->origin.z -= 0x3333;
    } else if (record->origin.z < 0) {
        if (record->origin.z < -0x20000) record->origin.z += 0x10000;
        else record->origin.z += 0x3333;
    }
}
