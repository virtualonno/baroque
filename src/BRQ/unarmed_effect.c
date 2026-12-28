#include "baroque/brq_internal.h"
#include "baroque/brq_player.h"
#include "baroque/sys.h"

void brq_update_unarmed_effect(BrqObject *effect)
{
    BrqEntitySlot *fixture;

    if (!(effect->effect_flags & 1)) {
        effect->effect_flags |= 1;
        aaa_play_sfx(0x102, 0, 0);
        effect->sub_state = 2;
    }
    if (--effect->sub_state == 0) {
        brq_resolve_melee();
        effect->shape = &g_brq_unarmed_shape;
        effect->x = g_brq_objects[0].x;
        effect->y = g_brq_objects[0].y;
        effect->z = g_brq_objects[0].z;
        brq_set_velocity(0x400000, 0, g_brq_objects[0].angles.y, effect);
        fixture = brq_trace_fixtures(effect);
        if (fixture)
            fixture->flags |= 0x100;
        g_brq_objects[0].flags &= ~0x40;
        brq_release_object(effect);
    }
}
