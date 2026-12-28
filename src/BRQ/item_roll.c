#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

/* 0607ffd8 */
Uint16 brq_item_weight_group(void)
{
    Uint16 floor;

    if (!BRQ_PLAYER->run_count) {
        return 0;
    }
    floor = BRQ_PLAYER->floor & 255;
    if (floor <= 6) {
        return 1;
    }
    if (floor <= 12) {
        return 2;
    }
    return 3;
}

/* 06080014 */
Uint16 brq_roll_item_class(void)
{
    Uint16 *weight;
    Uint16 roll, key;

    weight = g_brq_item_weights[brq_item_weight_group()];
    roll = brq_random_range(0, 255);
    key = 0x100;
    while (roll >= *weight) {
        roll -= *weight++;
        key += 0x100;
    }
    if (key > 0xd00) {
        key = 0xd00;
    }
    return key;
}

/* 0608007c */
Uint16 brq_roll_item_key(Uint16 key)
{
    Uint16 group, roll, count, i, candidate;
    BrqItemInfo *info;
    Uint16 *weights;

    group = brq_item_weight_group();
    roll = brq_random_range(0, 255);
    count = g_brq_item_class_counts[key >> 8];
    for (i = 1; i <= count; i++) {
        candidate = key + i;
        info = brq_item_info(candidate);
        weights = info->weights;
        if (roll < weights[group]) {
            return candidate;
        }
        roll -= weights[group];
    }
    return key + 1;
}
