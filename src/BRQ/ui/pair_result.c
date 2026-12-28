#include "baroque/brq_internal.h"
#include "baroque/brq_item_overlay.h"

void brq_resolve_attribute_pair(void)
{
    BrqInventorySlot *src = brq_item_at_cursor(g_brq_item_cursor);
    BrqInventorySlot *dst = brq_item_at_cursor(g_brq_overlay_state.work.item.cursor);
    Uint8 *identified = &g_brq_item_identified;

    *identified = 1;
    if (brq_check_item_pair(src, dst)) {
        if (dst && (dst->key & 0xff00) == 0x0d00) {
            src->flags |= BRQ_ITEM_IDENTIFIED;
            dst->flags |= BRQ_ITEM_IDENTIFIED;
        } else if (!(src->flags & BRQ_ITEM_IDENTIFIED)) {
            *identified = 0;
        }
        switch (src->key) {
        case 0x0d15:
            g_brq_item_script_selection = 2;
            break;
        case 0x0d12:
            if (dst->key == 0x0d16)
                g_brq_item_script_selection = 1;
            else
                g_brq_item_script_selection = 3;
            break;
        default:
            g_brq_item_script_selection = 1;
            break;
        }
    } else {
        g_brq_item_script_selection = 0;
    }
}
