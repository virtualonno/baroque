#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"
#include "baroque/sys.h"

/* 06067f2c */
void brq_spawn_effect_pair(BrqObject *owner)
{
    BrqEntityRecord *record;

    brq_spawn_effect(owner, brq_update_expanding_ring);
    record = brq_spawn_effect(owner, brq_update_paired_ring);
    if (record != NULL) {
        record->y = -6 * FIXED_ONE;
        record->param_e = 16;
    }
}

/* 06067f70 */
void brq_update_expanding_ring(BrqEntityRecord *record)
{
    if (!(record->flags & 1)) {
        record->y = 0;
        record->param_a = 0;
        record->param_b = 0;
        record->scale.z = record->scale.x = 0x40000;
        record->scale.y = 0x30000;
        record->flags |= 1;
        aaa_play_sfx(0x126, 0x200, record);
    }
    if (record->param_b == 12) {
        brq_clear_record(record);
        return;
    }
    record->param_b++;
    brq_draw_visible_actor((BrqObject *)record, 0, g_brqRingMesh, &record->angles,
                           (Vec3Fx *)&record->x, &record->scale,
                           g_brq_ring_textures[record->param_a], 0, g_brq_ring_effect_shades, 0x100);
    if (record->param_b <= 3) {
        if (record->scale.y != 0xf0000)
            record->scale.y += 0x30000;
    } else if (record->param_b > 7) {
        record->scale.y -= 0x20000;
    }
    record->scale.x = record->scale.z += 0x6666;
    record->param_a = (record->param_a + 1) & 3;
    record->angles.y = (record->angles.y + 0x20000) & 0xff0000;
}
