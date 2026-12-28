#include "baroque/brq_items.h"

void brq_read_accessory_stats(BrqEquipStats *stats)
{
    BrqInventorySlot *slot;
    BrqItemInfo *info;
    Uint16 bonus;

    stats->power = 0;
    stats->defense = 0;
    stats->flags = 0;
    stats->resist = 0;
    stats->attack = 0;
    stats->armor = 0;
    stats->hp = 0;
    stats->vitality = 0;
    stats->luck = 0;
    if (!BRQ_PLAYER->accessory)
        return;
    slot = brq_find_item(BRQ_PLAYER->accessory | 0x400, 1);
    info = brq_item_info(BRQ_PLAYER->accessory | 0x400);
    if (BRQ_PLAYER->accessory != BRQ_ACCESSORY_MAXIMUM)
        stats->resist |= *(SaturnUint32Alias *)info->targets >> 16;
    switch (BRQ_PLAYER->accessory) {
    case BRQ_ACCESSORY_ATTACK:
        stats->attack += slot->level;
        break;
    case BRQ_ACCESSORY_ARMOR:
        stats->armor += slot->level;
        break;
    case BRQ_ACCESSORY_LUCK:
        stats->luck += slot->level;
        break;
    case BRQ_ACCESSORY_ALL_STATS:
        stats->hp += slot->level;
        stats->vitality += slot->level;
        stats->attack += slot->level;
        stats->armor += slot->level;
        break;
    case BRQ_ACCESSORY_MAXIMUM:
        bonus = info->targets[1];
        if (g_brq_player_work[0x10bc / 4] == 0x001d0013 && BRQ_PLAYER->accessory == BRQ_ACCESSORY_MAXIMUM)
            bonus += bonus;
        stats->hp += bonus;
        stats->vitality += bonus;
        stats->attack += bonus;
        stats->armor += bonus;
        stats->luck += bonus;
        break;
    }
}
