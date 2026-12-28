#include "baroque/brq_internal.h"
#include "baroque/brq_object.h"
#include "baroque/sys.h"

/* 06066954 */
void brq_emit_hit_spokes(BrqEntityRecord *record)
{
    BrqEntityRecord *child;
    BrqObject *owner;

    if (!(record->flags & 1)) {
        record->param_a = brq_effect_random() & 0xff0000;
        record->param_b = 6;
        aaa_play_sfx(0x117, 0x200, record->owner);
        record->flags |= 1;
    }
    child = brq_spawn_effect((BrqObject *)record, brq_update_burst_charge);
    if (child) {
        owner = record->owner;
        if (!owner->update) {
            brq_clear_record(record);
            return;
        }
        child->displacement.x = owner->y + brq_shape_effect_height(owner);
        child->owner = record->owner;
        child->angles.z = record->param_a;
        child->param_b = 6 - record->param_b;
    }
    if (!--record->param_b)
        brq_clear_record(record);
}
