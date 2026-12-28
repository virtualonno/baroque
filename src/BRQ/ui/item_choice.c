#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/bright.h"

/* 06077300 */
Uint16 brq_last_attribute_row(BrqInventorySlot *slot)
{
    Uint16 count = 0;
    Uint32 mask;

    for (mask = 1; mask; mask <<= 1) {
        if (mask != 0x200000 && (slot->attributes & mask))
            count++;
    }
    return count ? count - 1 : 0;
}

/* 0607733c */
void brq_draw_item_choices(Uint16 choice)
{
    Uint16 index, group, i, attr;
    Uint8 **labels;
    BrqInventorySlot *slot;

    brq_draw_inventory_page(g_brq_item_cursor, 0);
    brq_clear_tile_rect(1, 12, 23, 26);
    text_reset_glyph_cursor(62);
    slot = brq_item_at_cursor(g_brq_item_cursor);
    brq_draw_item_name(slot, 4, 14, 0x1000);
    i = ((g_brq_selected_item_key & 0xff00) >> 8) - 1;
    labels = g_brq_inventory_commands_by_class[i];
    index = (g_brq_item_cursor & 255) + (g_brq_item_cursor >> 8);
    group = BRQ_PLAYER->inventory[index].key & 0xff00;
    for (i = 0; i < 3; i++) {
        attr = choice == i ? 0x1000 : 0;
        if (!i && (group == 0x100 || group == 0x200 || group == 0x300 || group == 0x400)) {
            if (BRQ_PLAYER->inventory[index].flags & 1)
                text_draw_string(labels[3], 6, 17, attr, 0);
            else
                text_draw_string(labels[0], 6, 17, attr, 0);
        } else {
            text_draw_string(labels[i], 6, 17 + 2 * i, attr, 0);
        }
    }
}
