#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

/* 0607b71c */
void brq_use_on_weapon(void)
{
    Uint32 weapon = BRQ_PLAYER->equipped;

    if (weapon && weapon != 0x201) {
        BrqInventorySlot *slot = brq_item_at_cursor(g_brq_item_cursor);
        brq_show_equipment_change(slot, 0xaa29);
        g_brq_item_cycle_delay = 100;
    } else {
        g_brq_item_cycle_delay = 1;
    }
}

/* 0607b778 */
void brq_use_on_armor(void)
{
    if (BRQ_PLAYER->armor) {
        brq_show_equipment_level(brq_item_at_cursor(g_brq_item_cursor));
        g_brq_item_cycle_delay = 100;
    } else {
        g_brq_item_cycle_delay = 1;
    }
}
