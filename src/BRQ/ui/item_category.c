#include "baroque/brq_item_overlay.h"

/* 06077d30 */
void brq_select_item_category(void)
{
    switch (g_brq_overlay_state.state.item.key & 0xff00) {
    case BRQ_ITEM_KIND_WEAPON:
    case BRQ_ITEM_KIND_CONSUMABLE:
    case BRQ_ITEM_KIND_ARMOR:
    case BRQ_ITEM_KIND_ACCESSORY:
        g_brq_item_use_mode = 0;
        break;
    case BRQ_ITEM_KIND_STATUS:
    case BRQ_ITEM_KIND_STATUS_ALT:
        g_brq_item_use_mode = 1;
        break;
    case BRQ_ITEM_KIND_ROOM:
        g_brq_item_use_mode = 2;
        break;
    case BRQ_ITEM_KIND_TRAP:
        g_brq_item_use_mode = 3;
        break;
    case BRQ_ITEM_KIND_ATTRIBUTE:
        aaa_play_sfx(0xaa05, 0, 0);
        g_brq_overlay_state.state.item.frame = 0;
        brq_find_item_cursor(&g_brq_overlay_state.work.item.cursor, 0x4000);
        g_brq_item_use_mode = 4;
        break;
    case BRQ_ITEM_KIND_SPECIAL:
        g_brq_item_use_mode = 5;
        break;
    case BRQ_ITEM_KIND_EVENT:
        g_brq_item_use_mode = 6;
        break;
    case BRQ_ITEM_KIND_CLASS:
        g_brq_item_use_mode = 7;
        break;
    case BRQ_ITEM_KIND_ATTRIBUTE_EMBEDDED:
        aaa_play_sfx(0xaa05, 0, 0);
        g_brq_overlay_state.state.item.frame = 0;
        brq_find_item_cursor(&g_brq_overlay_state.work.item.cursor, 0x8000);
        g_brq_item_use_mode = 8;
        break;
    case BRQ_ITEM_KIND_RELIC:
        g_brq_item_use_mode = 9;
        break;
    }
}
