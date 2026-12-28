#include "baroque/brq_items.h"

Uint16 brq_read_weapon_stats(BrqEquipStats *stats, Uint16 mode)
{
    BrqInventorySlot *slot;
    BrqItemInfo *info;
    Uint16 key;

    stats->power = 0;
    stats->defense = 0;
    stats->flags = 0;
    stats->resist = 0;
    stats->attack = 0;
    stats->armor = 0;
    stats->hp = 0;
    stats->vitality = 0;
    stats->luck = 0;
    key = BRQ_PLAYER->equipped;
    if (!key || key == 0x201)
        return 0;
    if (mode == 0xffff && key == 20)
        return 0;
    if (BRQ_PLAYER->equipped == 0x1313) {
        slot = g_brq_inventory_slots;
        if (BRQ_PLAYER->flags & 2) {
            do {
                if ((slot->flags & 1) && slot->key == 0x113) {
                    info = brq_item_info(slot->key);
                    stats->flags |= *(SaturnUint32Alias *)info->targets >> 16;
                    stats->power += info->targets[2];
                    stats->defense += info->targets[3];
                    stats->attack += slot->level;
                    brq_copy_inventory_flags(stats, slot);
                }
                slot++;
            } while (slot < &g_brq_inventory_slots[BRQ_INVENTORY_SLOTS]);
            stats->power >>= 1;
            stats->defense >>= 1;
            stats->attack >>= 1;
        } else {
            do {
                if ((slot->flags & 1) && slot->key == 0x113) {
                    info = brq_item_info(slot->key);
                    stats->flags |= *(SaturnUint32Alias *)info->targets >> 16;
                    stats->power += info->targets[2];
                    stats->defense += info->targets[3];
                    stats->attack += slot->level;
                    brq_copy_inventory_flags(stats, slot);
                }
                slot++;
            } while (slot < &g_brq_inventory_slots[BRQ_INVENTORY_SLOTS]);
        }
        return 0;
    }
    slot = brq_find_item(BRQ_PLAYER->equipped | 0x100, 1);
    return brq_add_weapon_stats(stats, slot, 1);
}

Uint16 brq_add_weapon_stats(BrqEquipStats *stats, BrqInventorySlot *slot, Uint16 mode)
{
    BrqItemInfo *info;
    Uint16 result = 0;
    Uint16 third;

    info = brq_item_info(slot->key);
    stats->power += info->targets[2];
    stats->defense += info->targets[3];
    stats->flags |= *(SaturnUint32Alias *)info->targets >> 16;
    if (mode)
        brq_copy_inventory_flags(stats, slot);
    stats->attack += slot->level;
    switch (slot->key & 255) {
    case BRQ_WEAPON_BONUS_HP:
        stats->hp += info->targets[5];
        break;
    case BRQ_WEAPON_BONUS_VITALITY:
        stats->vitality += info->targets[5];
        break;
    case BRQ_WEAPON_BONUS_ARMOR:
        stats->armor += info->targets[5];
        break;
    case BRQ_WEAPON_BONUS_LUCK:
        stats->luck += info->targets[5];
        break;
    case BRQ_WEAPON_LOW_HEALTH:
        third = (Sint16)BRQ_PLAYER->hp_limit / 3;
        if (BRQ_PLAYER->hp < third) {
            stats->power += stats->power >> 1;
            stats->attack += stats->attack >> 1;
        } else if (BRQ_PLAYER->hp < third * 2) {
            stats->power += stats->power / 10U << 1;
            stats->attack += (Uint32)(stats->attack / 10) << 1;
        }
        break;
    case BRQ_WEAPON_RANDOM_FLAG:
        if (!brq_random_range(0, 49))
            stats->flags |= 0x100;
        break;
    case BRQ_WEAPON_POWER_QUADRUPLE:
        if ((BRQ_PLAYER->flags & 2) && !brq_random_range(0, 7)) {
            stats->power <<= 2;
            stats->attack = (Uint32)stats->attack << 2;
            result |= 0x8000;
        }
        break;
    case BRQ_WEAPON_SPECIAL:
        if (g_brq_player_work[0x10bc / 4] == 0x001d0013 && BRQ_PLAYER->accessory == BRQ_ACCESSORY_MAXIMUM) {
            stats->power += stats->power;
            stats->attack += stats->attack;
            stats->defense += stats->defense;
        }
        break;
    }
    return result;
}
