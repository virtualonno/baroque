#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/bright.h"

void brq_start_item_cycle(void)
{
    BrqInventorySlot *slot = g_brq_inventory_slots;
    Uint16 group;

    brq_restore_item_hp_and_vitality(3);
    do {
        group = slot->key & 0xff00;
        if ((group == 0x500 && slot->key != 0x503) ||
            (group == 0x600 && slot->key != 0x604) ||
            group == 0x100 || group == 0x300) {
            if (!(slot->flags & 0x2000)) {
                Uint16 *delay = &g_brq_item_cycle_delay;
                g_brq_item_use_mode = 4;
                *delay = 1;
                return;
            }
        }
    } while (++slot < g_brq_inventory_slots + BRQ_INVENTORY_SLOTS);
    aaa_play_sfx(0x121, 0, NULL);
    brq_show_item_message(0x29c);
    brq_remove_selection();
    g_brq_item_use_mode = 0;
    g_brq_item_cycle_delay = 100;
}

/* 0607a884 */
void brq_start_class_c_cycle(void)
{
    BrqInventorySlot *slot = g_brq_inventory_slots;

    brq_restore_item_hp_and_vitality(3);
    do {
        if ((slot->key & 0xff00) == 0xc00) {
            g_brq_overlay_state.work.next = g_brq_inventory_slots;
            brq_cycle_item_levels();
            g_brq_item_use_mode = 5;
            return;
        }
    } while (++slot < g_brq_inventory_slots + BRQ_INVENTORY_SLOTS);
    aaa_play_sfx(0x121, 0, 0);
    brq_show_item_message(0x29c);
    brq_remove_selection();
    g_brq_item_use_mode = 0;
}
