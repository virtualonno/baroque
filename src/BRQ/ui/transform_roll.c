#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

void brq_roll_transform_mode(BrqInventorySlot *slot)
{
    Uint16 roll;

    brq_initialize_item(slot, slot->level);
    brq_show_transformed_item(slot);
    roll = brq_random_range(0, 15);
    if ((BRQ_PLAYER->armor && BRQ_PLAYER->armor == 17) ||
        (BRQ_PLAYER->accessory && BRQ_PLAYER->accessory == 11) ||
        BRQ_PLAYER->status_guard_timer || g_brq_protection_timer) {
        g_brq_item_script_result = 2;
    } else if (roll <= 8) {
        if (g_brq_player_work[0x10bc / 4] || BRQ_PLAYER->accessory)
            g_brq_item_script_result = 6;
        else
            g_brq_item_script_result = 2;
    } else {
        g_brq_item_script_result = 0;
    }
}
