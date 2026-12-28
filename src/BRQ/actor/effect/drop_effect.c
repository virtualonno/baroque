#include "baroque/brq_internal.h"
#include "baroque/brq_player.h"
#include "baroque/bright.h"

/* 0605c60c */
void brq_prepare_drop(BrqObject *object)
{
    if (object->angles.x == 0x400000) {
        SCL_SetColOffsetA(0, 0, 0);
        SCL_SetColOffset(71, 0);
        object->sub_state = 0;
        object->velocity.y = 0;
        object->update = brq_drop_and_darken;
    } else {
        object->angles.x += 0x40000;
    }
}

/* 0605c668 */
void brq_drop_and_darken(BrqObject *object)
{
    object->y -= object->velocity.y;
    object->velocity.y += 0x4000;
    if (object->velocity.y > 0x10000) {
        object->sub_state -= 16;
        if (object->sub_state & 255) {
            SCL_SetColOffsetA(object->sub_state, object->sub_state, object->sub_state);
        } else {
            g_brq_player_work[6] |= 0x4000;
            g_brq_player_work[12] |= 0x8000;
            SCL_SetFrameInterval();
            SCL_DisableColOffset(71);
        }
    }
}
