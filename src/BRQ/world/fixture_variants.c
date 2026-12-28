#include "baroque/brq_internal.h"
#include "baroque/brq_render.h"

/* 0606dcb4 */
BrqEntitySlot *brq_create_fixture_variant_0(void)
{
    BrqEntitySlot *slot = brq_create_entity(brq_update_pulsing_fixture);

    if (!slot) {
        return NULL;
    }
    slot->work.base.variant = 0;
    return slot;
}

/* 0606dce0 */
BrqEntitySlot *brq_create_fixture_variant_2(void)
{
    BrqEntitySlot *slot = brq_create_entity(brq_update_pulsing_fixture);

    if (!slot) {
        return NULL;
    }
    slot->work.base.variant = 2;
    return slot;
}

/* 0606dd0c */
BrqEntitySlot *brq_create_fixture_variant_5(void)
{
    BrqEntitySlot *slot = brq_create_entity(brq_update_pulsing_fixture);

    if (!slot) {
        return NULL;
    }
    slot->work.base.variant = 5;
    return slot;
}

/* 0606dd38 */
BrqEntitySlot *brq_create_fixture_variant_3(void)
{
    BrqEntitySlot *slot = brq_create_entity(brq_update_pulsing_fixture);

    if (!slot) {
        return NULL;
    }
    slot->work.base.variant = 3;
    return slot;
}
