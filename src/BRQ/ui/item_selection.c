#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/brq_item_overlay.h"

/* 06076b70 */
void brq_clear_tile_rect(Uint16 left, Uint16 top, Uint16 right, Uint16 bottom)
{
    Uint16 x, y;

    for (y = top; y < bottom; y++) {
        for (x = left; x < right; x++) {
            ((Uint16 *)BAROQUE_LWRAM_TEXT_MAP)[(y << 6) + x] = 0;
        }
    }
}

/* 06076bbc */
void brq_find_item_cursor(Uint16 *result, Uint16 mode)
{
    Uint16 index;
    Uint16 low = 0;
    Uint16 high = 0;

    for (index = 0; index < 11; index++) {
        if (brq_item_selectable(index, mode)) {
            low = index;
            break;
        }
    }
    if (index == 11) {
        for (index = 0; index < 11; index++) {
            if (brq_item_selectable(index + 0x0a00, mode)) {
                low = index;
                high = 10;
                break;
            }
        }
        if (index == 11) {
            low = 255;
        }
    }
    *result = low | (high << 8);
}

/* 06076c4c */
Uint16 brq_update_item_selection(Uint16 *cursor, Uint16 mode)
{
    Uint16 row, page, i;

    row = *cursor & 255;
    page = *cursor >> 8;
    if (g_brq_pads[0].trigger == 0x4000 || g_brq_pads[0].analog_dir_trig == 4) {
        if (page) {
            aaa_play_sfx(0xaa09, 0, NULL);
            page = 0;
            row = 0;
            g_brq_overlay_state.state.item.frame = 0;
            g_brq_overlay_state.delay.byte = 0;
        }
    } else if (g_brq_pads[0].trigger == 0x8000 || g_brq_pads[0].analog_dir_trig == 8) {
        if (!page && BRQ_PLAYER->inventory[10].key) {
            aaa_play_sfx(0xaa09, 0, NULL);
            page = 10;
            row = 0;
            g_brq_overlay_state.state.item.frame = 0;
            g_brq_overlay_state.delay.byte = 0;
        }
    }
    i = 0;
    if ((g_brq_pads[0].held & 0x3000) || (g_brq_pads[0].analog_dir_held & 3)) {
        g_brq_overlay_state.delay.byte = 0;
        if (g_brq_overlay_state.state.item.frame & 127) {
            g_brq_overlay_state.state.item.frame--;
        } else {
            if ((g_brq_pads[0].held & 0x1000) || (g_brq_pads[0].analog_dir_held & 1)) {
                for (i = 0; i < 11; i++) {
                    if (!row) row = 10;
                    else row--;
                    if (brq_item_selectable((page << 8) + row, mode)) break;
                }
            } else if ((g_brq_pads[0].held & 0x2000) || (g_brq_pads[0].analog_dir_held & 2)) {
                for (i = 0; i < 11; i++) {
                    if (row == 10) row = 0;
                    else row++;
                    if (brq_item_selectable((page << 8) + row, mode)) break;
                }
            }
            if (!(g_brq_overlay_state.state.item.frame & 128)) {
                if (i < 11) aaa_play_sfx(0xaa09, 0, NULL);
                g_brq_overlay_state.state.item.frame = 0x83;
            }
        }
    } else {
        g_brq_overlay_state.state.item.frame = 0;
        if (!brq_item_selectable((page << 8) + row, mode)) {
            do {
                if (brq_item_selectable((page << 8) + i, mode)) {
                    row = i;
                    break;
                }
            } while (++i < 11);
        }
    }
    if (i == 11 || row > 10) {
        row = 255;
        i = 1;
    } else {
        i = 0;
    }
    *cursor = (page << 8) | row;
    brq_draw_inventory_page(*cursor, mode);
    return i;
}

/* 06076e70 */
Uint32 brq_item_selectable(Uint16 cursor, Uint16 mode)
{
    BrqInventorySlot *target, *source;

    target = brq_item_at_cursor(cursor);
    if (target && !target->key) {
        return 0;
    }
    source = brq_item_at_cursor(g_brq_item_cursor);
    if (mode & 0x4000) {
        return brq_check_attribute_action(source, target);
    }
    if (mode & 0x8000) {
        return brq_check_item_pair(source, target);
    }
    return 1;
}
