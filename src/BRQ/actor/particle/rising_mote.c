#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"

/* 06067820 */
void brq_update_rising_mote(BrqEntityRecord *record)
{
    Vec3Fx offset;
    BrqObject *player;
    Fixed32 heading;

    if (!(record->flags & 1)) {
        record->y = -0x230000;
        record->scale.x = record->scale.y = record->scale.z = (brq_effect_random() & 0xc00) + 0x6000;
        record->angles.z = brq_rng_next() & 0xf80000;
        record->origin.y = (brq_rng_next() & 0x1c000) + 0x18000;
        record->param_a = brq_rng_next() & 0x3f0000;
        record->flags |= 1;
    }
    player = g_brq_objects;
    heading = player->heading - 0x200000;
    brq_rotate_offset(&offset, 0, 0, 0x200000, 0, 0, record->param_a + heading);
    record->x = offset.x + player->x;
    record->z = offset.z + player->z;
    brq_draw_visible_actor((BrqObject *)record, 0, g_brq_rising_mote_mesh, &record->angles,
                           (Vec3Fx *)&record->x, &record->scale, 67, 4, 0, 0);
    record->angles.z += 0x80000;
    record->y -= record->origin.y;
    if (record->y < -0x460000)
        brq_clear_record(record);
}
