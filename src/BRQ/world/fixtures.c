#include "baroque/brq_internal.h"
#include "baroque/brq_render.h"

/* 0606c5cc */
void brq_draw_fixture(BrqEntitySlot *slot)
{
    Fixed32 dx, dz;

    dx = (slot->position.x & 0xff800000) - (g_brq_objects[0].x & 0xff800000);
    dz = (slot->position.z & 0xff800000) - (g_brq_objects[0].z & 0xff800000);
    if ((dx + 0x800000U <= 0x1000000U && dz + 0x800000U <= 0x1000000U) ||
        brq_in_view((BrqObject *)slot)) {
        brq_draw_tile_model(&g_brq_fixtures->models[slot->flags & 255], &slot->angles,
                            &slot->position, slot->flags & 0xc000, NULL);
    }
}

/* 0606c658 */
BrqEntitySlot *brq_create_fixture(void)
{
    BrqEntitySlot *slot = brq_create_entity(brq_update_flare_trap);

    if (!slot) {
        return NULL;
    }
    return slot;
}
