#include "baroque/brq_internal.h"
#include "baroque/brq_item_overlay.h"

/* 0607d398 */
void brq_classify_attribute_pair(void)
{
    BrqInventorySlot *src = brq_item_at_cursor(g_brq_item_cursor);
    BrqInventorySlot *dst = brq_item_at_cursor(g_brq_overlay_state.work.item.cursor);

    if (!g_brq_overlay_state.work.item.active) {
        g_brq_item_script_result = 0;
    } else if ((dst->key & 0xff00) == 0x0d00) {
        switch (dst->key) {
        case 0x0d15:
            g_brq_item_script_result = 1;
            break;
        case 0x0d18:
            g_brq_item_script_result = 2;
            break;
        case 0x0d17:
            if (src->key == 0x0d18)
                g_brq_item_script_result = 3;
            else
                g_brq_item_script_result = 5;
            break;
        case 0x0d12:
            if (src->key == 0x0d16)
                g_brq_item_script_result = 5;
            else
                g_brq_item_script_result = 4;
            break;
        default:
            g_brq_item_script_result = 5;
            break;
        }
    } else if ((dst->key & 0xff00) == 0x0700) {
        switch (src->key) {
        case 0x0d13:
            g_brq_item_script_result = 6;
            break;
        case 0x0d14:
            g_brq_item_script_result = 7;
            break;
        default:
            g_brq_item_script_result = 8;
            break;
        }
    } else {
        g_brq_item_script_result = 8;
    }
}
