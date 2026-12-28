#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

void brq_trap_scatter_inventory(BrqObject *item, BrqObject *target)
{
    Uint16 remaining, index, i;
    BrqInventorySlot *slot, *copy;
    Bool dropped;

    brq_trap_message(item, target);
    if (target == g_brq_objects) {
        dropped = FALSE;
        remaining = brq_random_range(3, 5);
        do {
            index = brq_count_active_items();
            if (!index)
                break;
            index = brq_random_range(0, index - 1);
            i = 0;
            do {
                slot = &g_brq_inventory_slots[index];
                if (slot->key && (Uint16)brq_can_take_item(slot)) {
                    target = brq_find_object_slot(15, 65);
                    if (target) {
                        copy = (BrqInventorySlot *)&brq_object_stats(target)->flags;
                        for (i = 0; i < sizeof(*copy); i++)
                            ((Uint8 *)copy)[i] = ((Uint8 *)slot)[i];
                        if (copy->flags & 1) {
                            if (copy->key == 0x119 || copy->key == 0x30f) {
                                copy->level = 0;
                            } else if (copy->key == 0x11a || copy->key == 0x312 || copy->key == 0x40d) {
                                aaa_play_sfx(0x11c, 0, NULL);
                                brq_draw_message(g_brq_msg_inventory_tick, 0,
                                    (Uint32)BRQ_MENU_TEXT(*brq_item_info(copy->key)->name));
                                brq_remove_inventory_item(index, 0);
                                brq_release_object(target);
                                break;
                            }
                        }
                        copy->flags &= ~255;
                        copy->kill_count = 0;
                        brq_remove_inventory_item(index, 0);
                        target->state = 1;
                        target->param = 2;
                        brq_init_floor_item(target);
                        target->update = brq_setup_item_launch;
                        dropped = TRUE;
                        break;
                    }
                }
                if (++index >= BRQ_INVENTORY_SLOTS)
                    index = 0;
            } while (++i < BRQ_INVENTORY_SLOTS);
        } while (--remaining);
        brq_refresh_equipment();
        g_brq_item_cursor = 0;
        if (dropped)
            aaa_play_sfx(0xaa1e, 0, NULL);
        else
            brq_draw_message(g_brq_msg_scatter_inventory, 0, 0);
    } else {
        brq_spawn_effect(item, brq_start_rising_flash);
    }
}
