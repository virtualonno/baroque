#include "baroque/brq_internal.h"
#include "baroque/bright.h"
#include "baroque/brq_items.h"
#include "baroque/brq_dungeon.h"
#include "baroque/brq_hud.h"

/* The menu dispatch table is indexed by the low byte of the class 0x0c key
 * minus one. Numbered actions use the key suffix. HP costs leave at least one
 * point; the charge is spent separately. */
void brq_remove_and_restore_cursor(void)
{
    brq_remove_selection();
    brq_restore_item_cursor(1);
}

/* 0607c304 */
void brq_adjust_item_cursor(void)
{
    brq_restore_item_cursor(1);
}

/* 0607c31c */
void brq_start_area_item(void)
{
    BrqInventorySlot *slot;
    Uint16 room, allowed;
    BrqObject *item;

    slot = brq_item_at_cursor(g_brq_item_cursor);
    room = brq_object_room(g_brq_objects);
    if (room != 0xffff) {
        allowed = brq_room_allowed(g_brq_objects, 255, brq_room(room));
    } else {
        allowed = 1;
    }
    if (slot->key == 0xa0d && !allowed) {
        brq_clear_tile_rect(1, 12, 23, 26);
        text_reset_glyph_cursor(62);
        text_draw_string(BRQ_MENU_TEXT(0x518), 3, 18, 0, 0);
        text_flush_vram();
        g_brq_item_use_mode = 2;
        g_brq_item_cycle_delay = 100;
    } else {
        item = brq_spawn_selected_item(brq_use_area_item, g_brq_item_cursor);
        if (item) {
            item->x = g_brq_objects[0].x;
            item->y = 0;
            item->z = g_brq_objects[0].z;
            item->heading = g_brq_objects[0].angles.y;
            g_brq_item_identified = 0;
            if (slot->flags & BRQ_ITEM_IDENTIFIED) {
                g_brq_item_identified = 1;
            }
            g_brq_item_use_mode = 1;
        } else {
            g_brq_item_use_mode = 0;
        }
    }
}

/* 0607c43c */
void brq_finish_area_item(void)
{
    brq_remove_selection();
}

/* 0607c454 */
void brq_place_selected_item(void)
{
    BrqObject *item;

    item = brq_spawn_selected_item(brq_update_thrown_item, g_brq_item_cursor);
    if (item) {
        item->x = g_brq_objects[0].x;
        item->y = -8 * FIXED_ONE;
        item->z = g_brq_objects[0].z;
        item->heading = g_brq_objects[0].angles.y;
        item->sub_state = 0x100;
        brq_set_velocity(64 * FIXED_ONE, 0, item->heading, item);
        if (brq_probe_horizontal(item) || brq_test_item_motion(item)) {
            brq_release_object(item);
            g_brq_item_use_mode = 0;
        } else {
            item->x += item->velocity.x;
            item->z += item->velocity.z;
            item->velocity.x = item->velocity.y = item->velocity.z = 0;
            g_brq_item_identified = 0;
            if (brq_item_at_cursor(g_brq_item_cursor)->flags & BRQ_ITEM_IDENTIFIED) {
                g_brq_item_identified = 1;
            }
            g_brq_item_use_mode = 1;
            return;
        }
    }
    brq_show_item_message(0x522);
    g_brq_item_use_mode = 0;
    g_brq_item_cycle_delay = 100;
}

/* 0607c558 */
void brq_finish_item_placement(void)
{
    brq_remove_selection();
}

/* 0607c570 */
void brq_act_on_player(BrqObject *item)
{
    brq_apply_item_action(item, g_brq_objects);
}

/* 0607c58c */
void brq_restore_item_vitals(Uint16 mask)
{
    if (mask & 1) {
        brq_change_hp(g_brq_objects, 10);
    }
    if (mask & 2) {
        brq_change_vitality(10);
    }
}

/* 0607c5cc */
void brq_prepare_item_action(void)
{
    BrqInventorySlot *slot;
    BrqObject *item;

    g_brq_item_identified = 0;
    slot = brq_item_at_cursor(g_brq_item_cursor);
    if (slot->flags & BRQ_ITEM_IDENTIFIED) {
        g_brq_item_identified = 1;
    }
    switch (slot->key) {
    case 0xc04:
    case 0xc0f:
    case 0xc10:
    case 0xc11:
    case 0xc18:
        item = brq_spawn_selected_item(brq_act_on_player, g_brq_item_cursor);
        if (item) {
            item->x = g_brq_objects[0].x;
            item->y = 0;
            item->z = g_brq_objects[0].z;
            item->heading = g_brq_objects[0].angles.y;
            g_brq_item_use_mode = 1;
        } else {
            g_brq_item_use_mode = 2;
            g_brq_item_identified = 1;
        }
        break;
    default:
        g_brq_item_use_mode = 0;
        break;
    }
}

/* 0607c6a0 */
void brq_run_item_action(void)
{
    BrqInventorySlot *slot = brq_item_at_cursor(g_brq_item_cursor);
    Uint16 index = (slot->key & 255) - 1;

    g_brq_selected_slot_actions[index](slot);
}

/* 0607c6dc */
void brq_spend_item_charge(void)
{
    BrqInventorySlot *slot = brq_item_at_cursor(g_brq_item_cursor);

    if (--slot->level == 0) {
        brq_remove_selection();
    }
}
