#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/bright.h"
#include "baroque/brq_hud.h"

/* The menu dispatch table at 06091ec4 is indexed by the low byte of
 * the class 0x0c key minus one. Numbered actions use the key suffix.
 * HP costs leave at least one point; the charge is spent separately. */

void brq_identify_next_item(void)
{
    BrqInventorySlot *slot;

    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    slot = g_brq_inventory_slots;
    do {
        if (!slot->key)
            break;
        if (!(slot->flags & BRQ_ITEM_IDENTIFIED)) {
            void (*identify)(BrqInventorySlot *) = brq_identify_item;
            Uint8 *active = &g_brq_item_script_result;
            Uint16 *timer = &g_brq_item_cycle_delay;

            identify(slot);
            *active = 1;
            *timer = 100;
            return;
        }
    } while (++slot < g_brq_inventory_slots + BRQ_INVENTORY_SLOTS);
    g_brq_item_script_result = 0;
    g_brq_item_cycle_delay = 1;
}

/* 0607d14c */
void brq_show_identification_end(void)
{
    brq_show_item_message(0x2aa);
}
