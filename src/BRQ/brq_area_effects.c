#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/brq_hud.h"

void brq_mark_player_flag(BrqObject *item)
{
    aaa_play_sfx(0x120, 0, NULL);
    BRQ_PLAYER->flags |= 8;
    brq_release_object(item);
}

void brq_random_area_effect(BrqObject *item, BrqObject *target)
{
    Uint16 choices[8] = { 1, 15, 23, 24, 21, 20, 17, 2 };
    BrqItemAction action;

    action = g_brq_area_actions[choices[brq_rng_next() & 7]];
    if (action)
        action(item, target);
    brq_release_object(item);
}
