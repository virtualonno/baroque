#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

/* 0607a124 */
void brq_consume_weapon_item(BrqInventorySlot *slot)
{
    brq_show_equipment_change(slot, 0xaa0d);
    brq_remove_selection();
    g_brq_item_use_mode = 0;
    brq_restore_item_hp_and_vitality(3);
    g_brq_item_cycle_delay = 100;
}

/* 0607a168 */
void brq_consume_armor_item(BrqInventorySlot *slot)
{
    brq_show_equipment_level(slot);
    brq_remove_selection();
    g_brq_item_use_mode = 0;
    brq_restore_item_hp_and_vitality(3);
    g_brq_item_cycle_delay = 100;
}
