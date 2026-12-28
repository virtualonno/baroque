#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

/* 06081cc0 */
void brq_add_equipment_progress(Uint16 amount)
{
    BrqInventorySlot *slot;

    slot = brq_find_item(BRQ_PLAYER->equipped | 0x100, 1);
    slot->progress += amount;
    if (slot->progress > 150) {
        brq_draw_message(g_brq_msg_equipment_progress, 0, 0x21c7d6);
        slot->progress -= 150;
        if (++slot->level > 99) {
            slot->level = 99;
        }
    }
}

void brq_tick_inventory(void)
{
    BrqInventorySlot *slot, *copy;
    BrqItemTick *tick;
    Uint16 index, i, saved;

    if (g_brq_objects->flags & 0x1000)
        return;
    index = 0;
    slot = g_brq_inventory_slots;
    do {
        if (slot->flags & 2) {
            if (slot->key == 0x11a || slot->key == 0x312 || slot->key == 0x40d) {
                brq_draw_message(g_brq_msg_inventory_tick, 0, (Uint32)BRQ_MENU_TEXT(*brq_item_info(slot->key)->name));
                brq_remove_inventory_item(index, 0);
                brq_refresh_equipment();
                aaa_play_sfx(0x11c, 0, NULL);
            }
        } else if (slot->flags & 4) {
            slot->flags &= ~4;
            copy = g_brq_inventory_slots;
            do {
                if (!copy->key) {
                    for (i = 0; i < sizeof(*copy); i++)
                        ((Uint8 *)copy)[i] = ((Uint8 *)slot)[i];
                    copy->parasite = 0;
                    copy->flags &= ~255;
                    copy->kill_count = 0;
                    i = copy->key & 0xff00;
                    if (i == 0x100 || i == 0x300) {
                        saved = copy->tick_timer;
                        for (i = 0; i < 8; i++)
                            ((SaturnUint32Alias *)&copy->progress)[i] = 0;
                        copy->tick_timer = saved;
                        copy->level = 0;
                    }
                    brq_draw_message(g_brq_msg_item_copy, 0, brq_item_message_text(copy));
                    break;
                }
                copy++;
            } while (copy < &g_brq_inventory_slots[BRQ_INVENTORY_SLOTS]);
        } else if (slot->flags & 8) {
            slot->flags &= ~8;
            if (slot->key == 0xd01) {
                brq_initialize_item(slot, slot->level);
                slot->flags |= BRQ_ITEM_IDENTIFIED;
                brq_draw_message(g_brq_msg_slot_timer, 0, brq_item_message_text(slot));
            } else if (slot->key == 0x119) {
                if (++slot->level > 99)
                    slot->level = 99;
                brq_refresh_equipment();
                brq_draw_message(g_brq_msg_equipment_progress, 0, (Uint32)BRQ_MENU_TEXT(0x806));
            } else if (slot->key == 0x30f) {
                if (++slot->level > 99)
                    slot->level = 99;
                brq_refresh_equipment();
                brq_draw_message(g_brq_msg_equipment_progress, 0, (Uint32)BRQ_MENU_TEXT(0xb3e));
            }
        }
        if (slot->key && slot->key != 0xd18 && slot->key != 0xd16 &&
            (slot->attributes & 0x200000)) {
            if (slot->tick_timer) {
                slot->tick_timer--;
            } else {
                brq_draw_message(g_brq_msg_slot_update, 0, brq_item_message_text(slot));
                brq_remove_inventory_item(index, 0);
                brq_refresh_equipment();
                aaa_play_sfx(0xaa16, 0, NULL);
            }
        }
        index++;
        slot++;
    } while (slot < &g_brq_inventory_slots[BRQ_INVENTORY_SLOTS]);

    slot = g_brq_inventory_slots;
    do {
        for (tick = g_brq_item_ticks; tick->key; tick++) {
            if (slot->key == tick->key) {
                tick->update(slot);
                break;
            }
        }
        slot++;
    } while (slot < &g_brq_inventory_slots[BRQ_INVENTORY_SLOTS]);
}
