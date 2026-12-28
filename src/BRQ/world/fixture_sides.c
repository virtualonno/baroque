#include "baroque/brq_internal.h"
#include "baroque/brq_render.h"

/* 0606e2dc */
BrqEntitySlot *brq_create_four_sided_fixture(void)
{
    BrqEntitySlot *slot = brq_create_entity(brq_draw_four_sides);

    if (!slot) {
        return NULL;
    }
    return slot;
}

/* 0606e300 */
void brq_draw_four_sides(BrqEntitySlot *slot)
{
    slot->angles.z = 0;
    brq_draw_fixture(slot);
    slot->angles.z = 0x400000;
    brq_draw_fixture(slot);
    slot->angles.z = 0x800000;
    brq_draw_fixture(slot);
    slot->angles.z = 0xc00000;
    brq_draw_fixture(slot);
}
