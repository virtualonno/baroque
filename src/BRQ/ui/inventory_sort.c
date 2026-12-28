#include "baroque/brq_internal.h"
#include "baroque/brq_vram.h"
#include "baroque/bright.h"
#include "baroque/brq_items.h"
#include "baroque/brq_hud.h"

/* The two inventory columns encode their starting slot in the high
 * byte and the row within that column in the low byte. */

#define SORT_BUFFER BRQ_LWRAM_SORT_BUFFER_PTR

/* 060752e4 */
void brq_remove_selection(void)
{
    Uint16 i, index;
    BrqInventorySlot *slot, *selected;

    index = (g_brq_item_cursor & 255) + (g_brq_item_cursor >> 8);
    selected = &g_brq_inventory_slots[index];
    slot = selected;
    while (slot != &g_brq_inventory_slots[BRQ_INVENTORY_SLOTS - 1]) {
        for (i = 0; i < sizeof(*slot); i++) {
            ((Uint8 *)slot)[i] = ((Uint8 *)(slot + 1))[i];
        }
        slot++;
    }
    for (i = 0; i < sizeof(*slot); i++) {
        ((Uint8 *)slot)[i] = 0;
    }
    if (!selected->key) {
        if (!index) {
            i = 0xffff;
        } else {
            i = index - 1;
        }
    } else {
        i = index;
    }
    if (i == 0xffff) {
        g_brq_item_cursor = 0;
    } else if (i < 10) {
        g_brq_item_cursor = i;
    } else {
        g_brq_item_cursor = 0xa00 | (i - 10);
    }
}

/* 06075394 */
void brq_sort_inventory(void)
{
    BrqInventorySlot *slot, *best, *other;
    Uint16 index, i, j;
    Uint32 best_flag, other_flag;
    Uint16 first, second, key;

    aaa_play_sfx(0xaa43, 0, NULL);
    slot = g_brq_inventory_slots;
    other = SORT_BUFFER;
    for (i = 0; i < sizeof(g_brq_inventory_slots); i++) {
        ((Uint8 *)other)[i] = ((Uint8 *)slot)[i];
        ((Uint8 *)slot)[i] = 0;
    }

    /* Select one occupied slot per pass, leaving ties in their original order. */
    slot = g_brq_inventory_slots;
    do {
        best = NULL;
        other = SORT_BUFFER;
        do {
            if ((key = other->key) != 0) {
                if (!best) {
                    goto select_slot;
                } else {
                    best_flag = other_flag = 0;
                    if (best->flags & 1)
                        best_flag = 1;
                    if (other->flags & 1)
                        other_flag = 1;
                    if ((!best_flag && other_flag) || ((best_flag & other_flag) && key < best->key)) {
select_slot:
                        best = other;
                    } else if (!(best_flag | other_flag)) {
                        if (best->flags & BRQ_ITEM_IDENTIFIED)
                            best_flag = 1;
                        if (other->flags & BRQ_ITEM_IDENTIFIED)
                            other_flag = 1;
                        first = best->key & 0xff00;
                        second = other->key & 0xff00;
                        if (second < first)
                            best = other;
                        else if ((best_flag & other_flag) && other->key < best->key)
                            best = other;
                        else if (second == first && !best_flag && other_flag)
                            best = other;
                    }
                }
            }
            other++;
        } while (other < SORT_BUFFER + BRQ_INVENTORY_SLOTS);
        if (!best || !best->key)
            break;
        for (i = 0; i < sizeof(*slot); i++)
            ((Uint8 *)slot)[i] = ((Uint8 *)best)[i];
        best->key = 0;
        slot++;
    } while (slot < g_brq_inventory_slots + BRQ_INVENTORY_SLOTS);

    /* Merge identified stacks, leaving the excess in the later slot. */
    index = 0;
    slot = g_brq_inventory_slots;
    do {
        if ((slot->key & 0xff00) == 0xc00 && (slot->flags & BRQ_ITEM_IDENTIFIED) &&
            slot != &g_brq_inventory_slots[BRQ_INVENTORY_SLOTS - 1]) {
            other = slot + 1;
            j = index + 1;
            do {
                if ((other->flags & BRQ_ITEM_IDENTIFIED) && slot->key == other->key &&
                    other->parasite == slot->parasite) {
                    slot->level += other->level;
                    if (slot->level > 99) {
                        other->level = slot->level - 99;
                        slot->level = 99;
                        break;
                    }
                    brq_remove_inventory_item(j, 0);
                } else {
                    j++;
                    other++;
                }
            } while (other < g_brq_inventory_slots + BRQ_INVENTORY_SLOTS);
        }
        index++;
        slot++;
    } while (slot < g_brq_inventory_slots + BRQ_INVENTORY_SLOTS);
}
