#include "baroque/brq_player.h"

/* 0607bfb8 */
void brq_restore_item_hp_and_vitality(Uint16 flags)
{
    if (flags & 1)
        brq_change_hp(g_brq_objects, 10);
    if (flags & 2)
        brq_change_vitality(10);
}
