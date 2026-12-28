#include "baroque/brq_items.h"

void brq_copy_inventory_flags(BrqEquipStats *stats, BrqInventorySlot *slot)
{
    if (slot->attribute) {
        if (slot->attributes & 2) {
            stats->flags |= 1;
        }
        if (slot->attributes & 4) {
            stats->flags |= 2;
        }
        if (slot->attributes & 8) {
            stats->flags |= 4;
        }
    }
}

void brq_read_equipment_stats(BrqEquipStats *stats)
{
    BrqInventorySlot *slot;

    stats->power = 0;
    stats->defense = 0;
    stats->flags = 0;
    stats->resist = 0;
    stats->attack = 0;
    stats->armor = 0;
    stats->hp = 0;
    stats->vitality = 0;
    stats->luck = 0;
    if (BRQ_PLAYER->armor) {
        slot = brq_find_item(BRQ_PLAYER->armor | 0x300, 1);
        brq_add_equipment_stats(stats, slot, 1);
    }
}
