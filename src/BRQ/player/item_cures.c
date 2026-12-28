#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

/* 0607a49c */
void brq_apply_item_mode_1(BrqInventorySlot *slot)
{
    brq_restore_combat_stats(slot, 1);
}

/* 0607a4b4 */
void brq_apply_item_mode_2(BrqInventorySlot *slot)
{
    brq_restore_combat_stats(slot, 2);
}

/* 0607a4cc */
void brq_apply_item_mode_3(BrqInventorySlot *slot)
{
    brq_restore_combat_stats(slot, 3);
}

/* 0607a4e4 */
void brq_apply_item_mode_4(BrqInventorySlot *slot)
{
    brq_restore_combat_stats(slot, 4);
}

/* 0607a4fc */
void brq_cure_status_22(BrqInventorySlot *slot)
{
    brq_finish_condition_cycle(slot, 0x22000000, 0);
    brq_restore_item_hp_and_vitality(3);
}

/* 0607a524 */
void brq_cure_status_05(BrqInventorySlot *slot)
{
    brq_finish_condition_cycle(slot, 0x05000000, 0);
    brq_restore_item_hp_and_vitality(3);
}

/* 0607a54c */
void brq_cure_status_28(BrqInventorySlot *slot)
{
    brq_finish_condition_cycle(slot, 0x28000000, 0);
    brq_restore_item_hp_and_vitality(3);
}

/* 0607a574 */
void brq_cure_status_40(BrqInventorySlot *slot)
{
    brq_finish_condition_cycle(slot, 0x40000000, 0);
    brq_restore_item_hp_and_vitality(3);
}

/* 0607a59c */
void brq_cure_status_7f(BrqInventorySlot *slot)
{
    brq_finish_condition_cycle(slot, 0x7f000000, 1);
    brq_restore_item_hp_and_vitality(3);
}
