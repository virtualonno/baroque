#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

void brq_set_item_use_mode(void)
{
    BrqInventorySlot *slot, *other;
    BrqItemInfo *info;

    g_brq_item_identified = g_brq_item_use_mode = g_brq_item_script_result = 0;
    slot = brq_item_at_cursor(g_brq_item_cursor);
    if (slot->flags & BRQ_ITEM_IDENTIFIED)
        g_brq_item_identified = 1;
    info = brq_item_info(g_brq_selected_item_key);
    g_brq_item_script_selection = (slot->key & 255) - 1;
    if (info->targets) {
        if (slot->script_result && BRQ_PLAYER->condition != 4) {
            g_brq_item_use_mode = 1;
            g_brq_item_script_result = slot->script_result - 1;
        }
    } else if (slot->key == 0x704) {
        g_brq_item_use_mode = 2;
        other = g_brq_inventory_slots;
        do {
            if (other != slot && other->key == 0x704 && other->level == slot->level) {
                g_brq_item_use_mode = 0;
                break;
            }
        } while (++other < g_brq_inventory_slots + BRQ_INVENTORY_SLOTS);
    } else if (slot->key == 0x705) {
        brq_refresh_equipment();
        if (BRQ_PLAYER->attack - BRQ_PLAYER->extra_strength < 30)
            g_brq_item_use_mode = 2;
    } else if (slot->key == 0x717) {
        g_brq_item_use_mode = 2;
    }
}
