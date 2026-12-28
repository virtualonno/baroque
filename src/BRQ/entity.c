/* Actor/entity pool clearers, velocity integration, and LCG RNG. */

#include "saturn/types.h"
#include "baroque/brq.h"

void brq_clear_actor(BrqActor *actor)
{
    Uint8 *p;
    Uint16 count;

    p = (Uint8 *)actor;
    for (count = sizeof(BrqActor); count != 0U; count--) {
        *p++ = 0U;
    }
}

void brq_clear_all_actors(void)
{
    BrqActor *actor;

    g_brq_actor_head = g_brq_actors;
    actor = g_brq_actors;
    do {
        brq_clear_actor(actor);
        actor++;
    } while (actor < &g_brq_actors[BRQ_MAX_ACTORS]);
}

void brq_clear_entity_slot(BrqEntitySlot *slot)
{
    Uint8 *p;
    Uint16 count;

    p = (Uint8 *)slot;
    for (count = sizeof(BrqEntitySlot); count != 0U; count--) {
        *p++ = 0U;
    }
}

void brq_clear_all_entities(void)
{
    BrqEntitySlot *slot;

    slot = g_brq_entities;
    do {
        brq_clear_entity_slot(slot);
        slot++;
    } while (slot < &g_brq_entities[BRQ_MAX_ENTITIES]);
}

void brq_actor_integrate_velocity(BrqActor *actor)
{
    if (!(actor->flags & BRQ_ACTOR_FLAG_LOCKED)) {
        actor->x += actor->vx;
        actor->y += actor->vy;
        actor->z += actor->vz;
    }
}

void brq_rng_set_seed(Uint32 seed)
{
    g_brq_rng_seed = seed;
}

Uint32 brq_rng_get_seed(void)
{
    return g_brq_rng_seed;
}

Uint32 brq_rng_next(void)
{
    g_brq_rng_seed = g_brq_rng_seed * 0x0019660DUL + 0x3C6EF35FUL;
    return g_brq_rng_seed;
}
