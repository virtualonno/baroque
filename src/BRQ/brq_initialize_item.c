#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

#define ITEM_LEVELS(info) ((info)->levels)

void brq_initialize_item(void *destination, Uint16 key)
{
    Uint16 group, roll, value, i;
    Uint32 flags;
    BrqItemInfo *info;
    BrqInventorySlot *slot;

    /* Roll identification and weighted level/modifier; class 0xE00 items are always identified. */
    group = brq_item_weight_group();
    info = brq_item_info(key);
    if ((key & 0xff00) == BRQ_ITEM_CLASS_IDENTIFIED) {
        flags = BRQ_ITEM_IDENTIFIED;
        value = 0;
    } else {
        flags = 0;
        roll = brq_random_range(0, 255);
        if (roll < info->weights[group + 4])
            flags = BRQ_ITEM_IDENTIFIED;
        if (ITEM_LEVELS(info)) {
            roll = brq_random_range(0, 15);
            i = 0;
            value = ITEM_LEVELS(info)[i].value;
            while (roll >= ITEM_LEVELS(info)[i].weight) {
                roll -= ITEM_LEVELS(info)[i].weight;
                i++;
                value = ITEM_LEVELS(info)[i].value;
            }
        } else {
            value = 0;
        }
        switch (key & 0xff00) {
        case BRQ_ITEM_CLASS_WEAPON:
        case BRQ_ITEM_CLASS_ARMOR:
        case BRQ_ITEM_CLASS_ACCESSORY:
            flags |= *(SaturnUint32Alias *)info->targets;
            break;
        case BRQ_ITEM_CLASS_CONSUMABLE:
        case BRQ_ITEM_CLASS_STATUS:
            flags |= value;
            value = 0;
            if (key != 0x503 && key != 0x604 && !(BRQ_PLAYER->progress_flags & 0x20000) &&
                (BRQ_PLAYER->floor == 0x10a || BRQ_PLAYER->floor == 0x10b ||
                 BRQ_PLAYER->floor == 0x10c || BRQ_PLAYER->floor == 0x10d)) {
                if (BRQ_PLAYER->flags & 0x400000)
                    flags |= 0x1000;
                else
                    flags &= ~0x1000;
            }
            break;
        }
    }

    /* Destination may be either a floor BrqObject (write into its stats block) or a direct BrqInventorySlot. */
    if ((Uint32)destination >= (Uint32)g_brq_objects &&
        (Uint32)destination < (Uint32)(g_brq_objects + BRQ_OBJECT_COUNT))
        slot = (BrqInventorySlot *)&brq_object_stats(destination)->flags;
    else
        slot = destination;
    slot->flags = flags;
    slot->key = key;
    slot->level = value;
    for (i = 0; i < 8; i++)
        ((SaturnUint32Alias *)&slot->progress)[i] = 0;
    slot->kill_count = 0;
    slot->tick_timer = brq_random_range(64, 192);
    /* Populate class-specific runtime state: parasite odds, timed counters, and random attribute rolls (0xD18). */
    switch (key & 0xff00) {
    case BRQ_ITEM_CLASS_WEAPON:
        if (brq_random_range(0, 255) < info->targets[6])
            slot->parasite = 11;
        if ((key & 255) == 27)
            slot->progress = brq_random_range(60, 900);
        break;
    case BRQ_ITEM_CLASS_ARMOR:
        if (brq_random_range(0, 255) < info->targets[4])
            slot->parasite = 11;
        break;
    case BRQ_ITEM_CLASS_ACCESSORY:
        if (brq_random_range(0, 255) < info->targets[2])
            slot->parasite = 11;
        break;
    case BRQ_ITEM_CLASS_SCRIPT:
        switch (key & 255) {
        case BRQ_SCRIPT_ITEM_TIMER_A:
            slot->progress = brq_random_range(60, 600);
            break;
        case BRQ_SCRIPT_ITEM_TIMER_B:
            slot->progress = brq_random_range(60, 600);
            break;
        case BRQ_SCRIPT_ITEM_TIMER_C:
            slot->progress = brq_random_range(60, 600);
            break;
        }
        roll = brq_random_range(0, 15);
        if (info->targets && roll < info->targets[0])
            slot->script_result = roll + 1;
        else
            slot->script_result = 0;
        break;
    case BRQ_ITEM_CLASS_ATTRIBUTE:
        slot->attributes = brq_attribute_key_mask(key);
        switch (key & 255) {
        case BRQ_ATTRIBUTE_HP:
            slot->hp_bonus = value;
            break;
        case BRQ_ATTRIBUTE_VITALITY:
            slot->vitality_bonus = value;
            break;
        case BRQ_ATTRIBUTE_ATTACK:
            slot->attack_bonus = value;
            break;
        case BRQ_ATTRIBUTE_DEFENSE:
            slot->defense_bonus = value;
            break;
        case BRQ_ATTRIBUTE_LUCK:
            slot->luck_bonus = value;
            break;
        case BRQ_ATTRIBUTE_STORED:
            brq_initialize_item(slot, 0xd00 | brq_random_range(2, 17));
            slot->stored_attribute = slot->key;
            slot->key = 0xd18;
            break;
        }
        break;
    }
}
