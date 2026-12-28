#include "baroque/brq_items.h"

/* 06061538 */
Uint16 brq_random_item(void)
{
    return brq_roll_item_key(brq_roll_item_class());
}
