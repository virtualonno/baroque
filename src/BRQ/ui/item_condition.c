#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/bright.h"

/* Only the first applicable status is displayed. Mode 2 reports resistance. */
#define APPLY_STATUS_MESSAGE(bit, offset, index) \
    column = text_draw_string(BRQ_MENU_TEXT(offset), 3, 18, 0, 0); \
    if (BRQ_PLAYER->resistance[index] == 10 && !mode) { \
        mode = 2; \
    } else { \
        mask = (bit); \
        extra = 0; \
    }

/* 060780b4 */
Bool brq_show_item_condition(Uint32 requested, Uint16 extra, Uint16 mode)
{
    Uint16 column;
    Uint32 mask;

    if (mode == BRQ_ITEM_CONDITION_REMOVE) {
        mask = g_brq_objects->flags & requested;
        if (!(BRQ_PLAYER->flags & 4))
            extra = 0;
    } else {
        mask = requested;
    }
    if (mask || extra) {
        column = 0;
        brq_refresh_equipment();
        brq_clear_tile_rect(1, 12, 23, 26);
        text_reset_glyph_cursor(62);
        if (mask & BRQ_STATUS_EFFECT_02) {
            APPLY_STATUS_MESSAGE(BRQ_STATUS_EFFECT_02, 0x66, 1);
        } else if (mask & BRQ_STATUS_EFFECT_04) {
            APPLY_STATUS_MESSAGE(BRQ_STATUS_EFFECT_04, 0x6c, 2);
        } else if (mask & BRQ_STATUS_EFFECT_20) {
            APPLY_STATUS_MESSAGE(BRQ_STATUS_EFFECT_20, 0x76, 5);
        } else if (mask & BRQ_STATUS_EFFECT_40) {
            APPLY_STATUS_MESSAGE(BRQ_STATUS_EFFECT_40, 0x7c, 6);
        } else if (mask & BRQ_STATUS_EFFECT_01) {
            APPLY_STATUS_MESSAGE(BRQ_STATUS_EFFECT_01, 0x62, 0);
        } else if (mask & BRQ_STATUS_EFFECT_08) {
            APPLY_STATUS_MESSAGE(BRQ_STATUS_EFFECT_08, 0x70, 3);
        } else if (mask & BRQ_STATUS_EFFECT_10) {
            APPLY_STATUS_MESSAGE(BRQ_STATUS_EFFECT_10, 0x82, 4);
        } else if (extra) {
            column = text_draw_string(BRQ_MENU_TEXT(0x92), 3, 18, 0, 0);
            if (((BRQ_PLAYER->armor && BRQ_PLAYER->armor == 17) ||
                 (BRQ_PLAYER->accessory && BRQ_PLAYER->accessory == 11) ||
                 BRQ_PLAYER->status_guard_timer || g_brq_protection_timer) && !mode) {
                mode = BRQ_ITEM_CONDITION_RESISTANCE;
            } else {
                mask = 0;
            }
        }
        switch (mode) {
        case BRQ_ITEM_CONDITION_APPLY:
            if (extra)
                BRQ_PLAYER->flags |= 4;
            brq_apply_status(g_brq_objects, mask);
            brq_draw_item_condition(mask, extra, column);
            break;
        case BRQ_ITEM_CONDITION_REMOVE:
            aaa_play_sfx(0xaa2b, 0, NULL);
            if (extra)
                BRQ_PLAYER->flags &= ~4;
            brq_clear_status(g_brq_objects, mask);
            text_draw_string(BRQ_MENU_TEXT(0x250), column, 18, 0, 0);
            break;
        case BRQ_ITEM_CONDITION_RESISTANCE:
            text_draw_string(BRQ_MENU_TEXT(0x302), column, 18, 0, 0);
            mask = 0;
            break;
        }
        text_flush_vram();
    }
    return mask;
}

void brq_draw_item_condition(Uint32 mask, Uint16 extra, Uint16 column)
{
    switch (mask) {
    case BRQ_STATUS_EFFECT_01:
    case BRQ_STATUS_EFFECT_02:
    case BRQ_STATUS_EFFECT_20:
    case BRQ_STATUS_EFFECT_40:
        text_draw_string(BRQ_MENU_TEXT(0x2f8), column, 18, 0, 0);
        break;
    case BRQ_STATUS_EFFECT_04:
        text_draw_string(BRQ_MENU_TEXT(0x2fc), column, 18, 0, 0);
        break;
    case BRQ_STATUS_EFFECT_08:
        break;
    case BRQ_STATUS_EFFECT_10:
        text_draw_string(BRQ_MENU_TEXT(0x286), column, 18, 0, 0);
        if (BRQ_PLAYER->strength) {
            brq_set_message_number(1);
            column = text_draw_string(BRQ_MENU_TEXT(0x12), 3, 20, 0, 0);
            column = text_draw_string(BRQ_MENU_TEXT(0x52), column, 20, 0, 0);
            text_draw_string(BRQ_MENU_TEXT(0x42), column, 20, 0, 0);
        }
        if (BRQ_PLAYER->endurance) {
            brq_set_message_number(1);
            column = text_draw_string(BRQ_MENU_TEXT(0x16), 3, 22, 0, 0);
            column = text_draw_string(BRQ_MENU_TEXT(0x52), column, 22, 0, 0);
            text_draw_string(BRQ_MENU_TEXT(0x42), column, 22, 0, 0);
        }
        break;
    }
    if (extra)
        text_draw_string(BRQ_MENU_TEXT(0x286), column, 18, 0, 0);
}
