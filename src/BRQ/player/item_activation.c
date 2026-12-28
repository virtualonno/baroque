#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/bright.h"

/* 0607936c */
void brq_launch_selected_item(void)
{
    BrqInventorySlot *slot = brq_item_at_cursor(g_brq_item_cursor);
    BrqItemInfo *info = brq_item_info(g_brq_selected_item_key);
    BrqObject *item = brq_spawn_selected_item(brq_update_launched_item, g_brq_item_cursor);

    if (item) {
        item->x = g_brq_objects->x;
        item->y = 0;
        item->z = g_brq_objects->z;
        item->heading = g_brq_objects->angles.y;
        item->attack = info->targets[1];
        item->effect_flags = slot->key;
        item->sub_state = g_brq_item_script_result;
        brq_remove_selection();
    }
}
