#if !defined(BAROQUE_BRQ_ITEM_OVERLAY_H)
#define BAROQUE_BRQ_ITEM_OVERLAY_H

#include "baroque/brq_items.h"
#include "baroque/brq_hud.h"

extern PadState g_brq_pads[2];
extern Uint16 g_brq_pad_trigger;
extern Uint16 g_brq_cancel_button;
extern Uint8 g_brq_event_suspended;
extern void brq_find_item_cursor(Uint16 *result, Uint16 mode);
extern void brq_check_item_launch(void);
extern Uint16 brq_update_item_selection(Uint16 *cursor, Uint16 mode);
extern void brq_preview_inventory_item(Uint16 cursor, Uint16 mode);

#define BRQ_CONFIRM_INVENTORY_TARGET(status, first_stmt, second_stmt) \
    {                                                                 \
        Sint16 held;                                                  \
        held = g_brq_pads[0].held;                                    \
        held &= 0xf000;                                               \
        held |= g_brq_pads[0].analog_dir_held & 15;                   \
        if (!(status) && !held &&                                     \
            (g_brq_pads[0].trigger & (BRQ_PLAYER->buttons[1] | BRQ_PLAYER->buttons[0]))) { \
            g_brq_overlay_state.state.item.frame = 0;                 \
            (status) = g_brq_overlay_state.work.item.cursor & 255;    \
            if ((status) == 10) {                                     \
                g_brq_overlay_state.work.item.active = 0;             \
            } else {                                                  \
                (status) += g_brq_overlay_state.work.item.cursor >> 8; \
                g_brq_overlay_state.work.item.active = BRQ_PLAYER->inventory[(status)].key; \
            }                                                         \
            first_stmt;                                               \
            second_stmt;                                              \
        }                                                             \
    }

#endif
