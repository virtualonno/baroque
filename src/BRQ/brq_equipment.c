#include "baroque/brq_items.h"

void brq_add_equipment_stats(BrqEquipStats *stats, BrqInventorySlot *slot, Uint16 mode)
{
    BrqItemInfo *info = brq_item_info(slot->key);

    stats->power += info->targets[2];
    stats->resist |= *(SaturnUint32Alias *)info->targets >> 16;
    if (mode)
        brq_add_equipment_bits(stats, slot);
    stats->armor += slot->level;
    switch (slot->key & 255) {
    case BRQ_ARMOR_BONUS_HP:
        stats->hp += info->targets[3];
        break;
    case BRQ_ARMOR_BONUS_VITALITY:
        stats->vitality += info->targets[3];
        break;
    case BRQ_ARMOR_BONUS_ATTACK:
        stats->attack += info->targets[3];
        break;
    case BRQ_ARMOR_BONUS_LUCK:
        stats->luck += info->targets[3];
        break;
    case BRQ_ARMOR_SPECIAL:
        if (g_brq_player_work[0x10bc / 4] == 0x001d0013 && BRQ_PLAYER->accessory == BRQ_ACCESSORY_MAXIMUM) {
            stats->power += stats->power;
            stats->armor += stats->armor;
        }
        break;
    }
    if ((slot->flags & 1) && BRQ_PLAYER->accessory == BRQ_ACCESSORY_DAMAGE_DOUBLE && (slot->key & 255) == BRQ_EQUIPPED_EFFECT_GUN) {
        stats->power += stats->power;
        stats->armor += stats->armor;
    }
}

void brq_add_equipment_bits(BrqEquipStats *stats, BrqInventorySlot *slot)
{
    if (!slot->attribute)
        return;
    if (slot->attributes & 0x200)
        stats->resist |= 0x100;
    if (slot->attributes & 0x400)
        stats->resist |= 0x200;
    if (slot->attributes & 0x800)
        stats->resist |= 0x400;
    if (slot->attributes & 0x1000)
        stats->resist |= 0x800;
    if (slot->attributes & 0x2000)
        stats->resist |= 0x1000;
    if (slot->attributes & 0x4000)
        stats->resist |= 0x2000;
    if (slot->attributes & 0x8000)
        stats->resist |= 0x4000;
}
