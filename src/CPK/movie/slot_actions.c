#include "baroque/cpk_movie.h"

/* Slot-action task states cover selection, confirmation, and restore motion. */
enum {
    CPK_SLOT_ACTION_SELECT = 0,
    CPK_SLOT_ACTION_CONFIRM = 1,
    CPK_SLOT_ACTION_PROMPT = 2,
    CPK_SLOT_ACTION_DELETE = 3,
    CPK_SLOT_ACTION_RESTORE = 4
};

void cpk_begin_slot_action(CpkTaskSlot *task)
{
    if (!(task->state & 1)) {
        if (g_cpk_backup_flags & 0x40000000UL) {
            g_cpk_menu_result = CPK_MENU_RESULT_ERROR;
            task->fn = NULL;
            return;
        }
        task->state = 1;
        cpk_vdp2_fade_colormix(4, -4);
        cpk_vram_fill_rect8(0, 0, 352, 512, 0);
        g_cpk_menu_scroll_y = 0;
        cpk_text_print_vram(0x246, 136, 16, 20, 0, 0, 128);
        cpk_refresh_save_slots(0);
        cpk_wait_display_frame();
        cpk_vdp2_fade_colormix(4, 4);
    }
    switch (cpk_update_slot_cursor()) {
    case CPK_SLOT_CURSOR_SAVE:
        g_cpk_menu_result = CPK_MENU_RESULT_LOAD;
        task->fn = NULL;
        break;
    case CPK_SLOT_CURSOR_RETURN:
        task->state = 0;
        task->fn = cpk_main_menu_task;
        task->work.bytes[0] = 0xff;
        break;
    }
}

#define DELETE_PROMPT(yes, no) \
    str = g_cpk_menu_text + 0x46a; \
    cpk_text_print_buf(str, g_cpk_confirmation_buffer, 112, 0, 0, 0, yes); \
    str = g_cpk_menu_text + 0x46e; \
    cpk_text_print_buf(str, g_cpk_confirmation_buffer, 112, 64, 0, 0, no)

void cpk_slot_action_task(CpkTaskSlot *task)
{
    Uint16 masks[4] = {16, 32, 64, 128};
    Uint16 changed, result, delay;
    Uint8 *str;

    if (!(task->state & 1)) {
        task->state = 1;
        cpk_vdp2_fade_colormix(4, -4);
        cpk_vram_fill_rect8(0, 0, 352, 512, 0);
        g_cpk_menu_scroll_y = 0;
        cpk_text_print_vram(0x256, 136, 16, 20, 0, 0, 0);
        cpk_refresh_save_slots(0);
        cpk_wait_display_frame();
        cpk_vdp2_fade_colormix(4, 4);
        task->work.bytes[4] = 0;
    }
    changed = 0;
    switch (task->work.bytes[4]) {
    case CPK_SLOT_ACTION_SELECT:
        result = cpk_update_slot_cursor();
        switch (result) {
        case CPK_SLOT_CURSOR_SAVE:
            task->work.bytes[4] = CPK_SLOT_ACTION_CONFIRM;
            cpk_text_print_vram(0x454, 96, 224, 20, 0, 0, 0);
            DELETE_PROMPT(0, 1);
            cpk_dma_queue_push(1, (Uint32)g_cpk_confirmation_buffer, VDP2_VRAM_BASE + 272 * 512 + 128, 0, 112, 16);
            break;
        case CPK_SLOT_CURSOR_RETURN:
            task->state = 0;
            task->fn = cpk_main_menu_task;
            task->work.bytes[0] = 0xff;
            break;
        }
        break;
    case CPK_SLOT_ACTION_CONFIRM:
        g_cpk_menu_scroll_y += TO_FIXED(8);
        if (g_cpk_menu_scroll_y == TO_FIXED(128)) {
            task->work.bytes[4] = CPK_SLOT_ACTION_PROMPT;
            task->work.bytes[5] = 1;
        }
        break;
    case CPK_SLOT_ACTION_PROMPT:
        if (g_cpk_pad_pressed & 0x100) {
            aaa_play_sfx(0xaa06, 0, NULL);
            task->work.bytes[4] = CPK_SLOT_ACTION_DELETE;
            task->work.bytes[5] = 1;
        } else if (g_cpk_pad_pressed & 0xe00) {
            aaa_play_sfx(0xaa05, 0, NULL);
            task->work.bytes[4] = CPK_SLOT_ACTION_DELETE;
        } else if (g_cpk_pad_pressed & 0x4000) {
            if (task->work.bytes[5]) {
                task->work.bytes[5] = 0;
                changed++;
            }
        } else if (g_cpk_pad_pressed & 0x8000) {
            if (!task->work.bytes[5]) {
                task->work.bytes[5] = 1;
                changed++;
            }
        }
        break;
    case CPK_SLOT_ACTION_DELETE:
        if (!task->work.bytes[5]) {
            cpk_delete_save(masks[g_cpk_save_slot]);
            delay = 10;
            do {
                cpk_wait_vblank();
            } while (--delay);
            cpk_read_backup_devices(1);
            if (g_cpk_backup_flags & 15)
                g_cpk_menu_selection = 2;
            else
                g_cpk_menu_selection = 1;
            task->state = 0;
            task->fn = cpk_main_menu_task;
            task->work.bytes[0] = 0xff;
            return;
        }
        task->work.bytes[4] = CPK_SLOT_ACTION_RESTORE;
        break;
    case CPK_SLOT_ACTION_RESTORE:
        g_cpk_menu_scroll_y -= TO_FIXED(8);
        if (!g_cpk_menu_scroll_y)
            task->work.bytes[4] = CPK_SLOT_ACTION_SELECT;
        break;
    }
    if (changed) {
        aaa_play_sfx(0xaa09, 0, NULL);
        if (task->work.bytes[5]) {
            DELETE_PROMPT(0, 1);
        } else {
            DELETE_PROMPT(1, 0);
        }
        cpk_dma_queue_push(1, (Uint32)g_cpk_confirmation_buffer, VDP2_VRAM_BASE + 272 * 512 + 128, 0, 112, 16);
    }
}

#undef DELETE_PROMPT
