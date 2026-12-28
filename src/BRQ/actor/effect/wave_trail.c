#include "baroque/brq_internal.h"
#include "baroque/sys.h"
#include "baroque/brq_object.h"

/* 0606b758 */
void brq_update_wave_trail(BrqEntityRecord *record)
{
    Vec3Fx position, offset;
    Uint16 first, frame, next, i;

    if (!(record->flags & 1)) {
        record->x += brq_velocity_x(0x500000, 0, record->angles.y);
        record->z += brq_velocity_z(0x500000, 0, record->angles.y);
        record->y = 0;
        record->origin.x = brq_velocity_x(0x1a0000, 0, record->angles.y);
        record->origin.z = brq_velocity_z(0x1a0000, 0, record->angles.y);
        record->param_a = 0;
        record->param_b = 1;
        record->param_c = 0;
        record->param_d.value = 0;
        record->flags |= 0x8001;
    }
    position.x = record->x;
    position.y = record->y;
    position.z = record->z;
    first = record->param_c;
    frame = record->param_d.value;
    next = frame + 1;
    if (next == 3) next = 0;
    for (i = 0; i < record->param_b; i++) {
        if (!first) {
            if (!record->displacement.x) {
                brq_rotate_offset(&offset, 0x100000, 0, 0, 0, 0, record->angles.y);
                offset.x += position.x;
                offset.z += position.z;
                brq_draw_visible_actor((BrqObject *)record, 0, g_brq_wave_trail_mesh, NULL,
                                       &offset, &record->scale, frame + 70, 1, 0, 0x100);
                brq_rotate_offset(&offset, -0x100000, 0, 0, 0, 0, record->angles.y);
                offset.x += position.x;
                offset.z += position.z;
                brq_draw_visible_actor((BrqObject *)record, 0, g_brq_wave_trail_mesh, NULL,
                                       &offset, &record->scale, next + 70, 1, 0, 0x100);
            } else {
                brq_draw_visible_actor((BrqObject *)record, 0, g_brq_wave_trail_mesh, NULL,
                                       &position, &record->scale, frame + 70, 1, 0, 0x100);
            }
        } else {
            first--;
        }
        if (++frame == 3) frame = 0;
        if (++next == 3) next = 0;
        position.x += record->origin.x;
        position.y += record->origin.y;
        position.z += record->origin.z;
    }
    if (++record->param_d.value == 3) record->param_d.value = 0;
    if (record->param_b == 6) {
        if (++record->param_c == 6) brq_clear_record(record);
    } else {
        record->param_b++;
    }
}
