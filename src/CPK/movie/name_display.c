#include "baroque/cpk_movie.h"

void cpk_draw_name_options(CpkTaskSlot *task, Uint16 selected)
{
    Uint16 x[4] = {48, 128, 192, 256};
    Uint32 labels[4] = {0, 0x29c, 0x2a0, 0x2a4};
    Uint32 first[3] = {0x28c, 0x292, 0x286};
    Uint16 i;
    Uint16 color;
    Uint8 *str;

    for (i = 0; i < 4; i++) {
        cpk_text_set_box(x[i] - 48, 0, 20, 0, 0);
        if (i == selected) color = 1;
        else color = 0;
        if (i)
            str = g_cpk_menu_text + labels[i];
        else
            str = g_cpk_menu_text + first[task->work.bytes[2]];
        do {
            str = cpk_text_step_buffer(g_cpk_text_font, str, g_cpk_name_page_buffer, 256, color);
        } while (str);
        cpk_dma_queue_push(1, (Uint32)g_cpk_name_page_buffer,
                           VDP2_VRAM_BASE + 48 + (*(SaturnSint16Alias *)&g_cpk_menu_scroll_y + 64) * 512,
                           0, 256, 16);
    }
}

void cpk_name_display_task(CpkTaskSlot *task)
{
    Uint16 i, color;
    Uint8 *str;

    if (!(task->state & 1)) {
        task->state = 1;
        if (!task->work.bytes[0]) {
            g_cpk_save_name[0] = g_cpk_save_name[1] = g_cpk_save_name[2] = g_cpk_save_name[3] = g_cpk_save_name[4] = 0;
        } else {
            cpk_backup_copy_bytes(g_cpk_save_name, CPK_FIRST_SAVE_NAME + g_cpk_save_slot * 4380, 6);
            /* The original scans for the next free position but resets the
             * cursor to zero below, even for an existing name. */
            for (i = 4; i; i--) {
                if (g_cpk_save_name[i]) {
                    if (i != 4)
                        i++;
                    break;
                }
            }
        }
        g_cpk_name_cursor = 0;
        task->work.bytes[0] = 0xff;
    }
    if (task->work.bytes[0] != g_cpk_name_cursor) {
        g_cpk_name_cursor &= 15;
        for (i = 0; i < 5; i++) {
            cpk_text_set_box(i * 16, 3, 1, 0, 0);
            if (i == g_cpk_name_cursor) color = 1;
            else color = 0;
            cpk_text_step_buffer(g_cpk_text_font, g_cpk_menu_text + 0x282, g_cpk_name_highlight_buffer, 80, color);
        }
        task->work.bytes[0] = g_cpk_name_cursor;
        cpk_text_set_box(0, 0, 20, 0, 0);
        str = g_cpk_save_name;
        do {
            str = cpk_text_step_buffer(g_cpk_text_font, str, g_cpk_name_highlight_buffer, 80, 0);
        } while (str);
        cpk_dma_queue_push(1, (Uint32)g_cpk_name_highlight_buffer,
                           VDP2_VRAM_BASE + 136 + (*(SaturnSint16Alias *)&g_cpk_menu_scroll_y + 24) * 512,
                           0, 80, 32);
    }
}
