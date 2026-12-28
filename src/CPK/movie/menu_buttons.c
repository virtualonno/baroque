#include "baroque/cpk_movie.h"

#define BUTTON_ROW task->work.bytes[4]

void cpk_button_config_task(CpkTaskSlot *task)
{
    Uint16 changed, i, button, row, y;
    Uint8 *buffer;

    if (!(task->state & 1)) {
        task->state = 1;
        cpk_vdp2_fade_colormix(4, -4);
        if (g_cpk_reset_requested)
            return;
        g_cpk_menu_scroll_y = 0;
        cpk_vram_fill_rect8(0, 0, 352, 256, 0);
        cpk_draw_record_frame(48, 56, 32, 15);
        task->work.bytes[0] = 0;
        task->work.bytes[1] = 0;
        BUTTON_ROW = 0;
        buffer = cpk_mem_calloc(112 * 16);
        g_cpk_button_label_normal = buffer;
        buffer = cpk_mem_calloc(112 * 16);
        g_cpk_button_label_selected = buffer;
        buffer = cpk_mem_calloc(48 * 100);
        g_cpk_button_glyph_buffer = buffer;
        cpk_draw_button_config(g_cpk_button_selection);
        cpk_vdp2_fade_colormix(4, 4);
        return;
    }
    if (g_cpk_pad_pressed & 0x800) {
        aaa_play_sfx(0xaa06, 0, NULL);
        cpk_mem_free((Uint8 **)&g_cpk_button_label_normal);
        cpk_mem_free((Uint8 **)&g_cpk_button_label_selected);
        cpk_mem_free((Uint8 **)&g_cpk_button_glyph_buffer);
        task->fn = cpk_options_task;
        task->work.bytes[0] = 0xff;
        task->state = 0;
        return;
    }
    if (cpk_menu_repeat_tick(task))
        return;
    if (!BUTTON_ROW) {
        changed = 0;
        if (g_cpk_pad_pressed & 0x4000) {
            g_cpk_button_selection = (g_cpk_button_selection - 1) & 3;
            changed++;
        } else if (g_cpk_pad_pressed & 0x8000) {
            g_cpk_button_selection = (g_cpk_button_selection + 1) & 3;
            changed++;
        }
        if (changed) {
            aaa_play_sfx(0xaa24, 0, NULL);
            cpk_draw_button_config(g_cpk_button_selection | 0x80);
            return;
        }
    }
    if (g_cpk_button_selection != 3)
        return;
    /* Reuse the change counter to remember which row to unhighlight. */
    changed = BUTTON_ROW;
    if (g_cpk_pad_held & 0x1000) {
        if (BUTTON_ROW)
            BUTTON_ROW--;
    } else if (g_cpk_pad_held & 0x2000) {
        if (BUTTON_ROW != 5)
            BUTTON_ROW++;
    }
    if (changed != BUTTON_ROW) {
        if (changed) {
            cpk_text_print_buf(g_cpk_menu_text + g_cpk_button_label_offsets[changed - 1], g_cpk_button_label_normal, 112, 0, 0, 0, 0);
            y = (changed - 1) * 20 + 68;
            cpk_dma_queue_push(1, (Uint32)g_cpk_button_label_normal, VDP2_VRAM_BASE + 64 + y * 512, 0, 112, 16);
        } else {
            cpk_text_print_vram(0x4ee, 144, 32, 20, 0, 0, 0);
        }
        if (BUTTON_ROW) {
            cpk_text_print_buf(g_cpk_menu_text + g_cpk_button_label_offsets[BUTTON_ROW - 1], g_cpk_button_label_selected, 112, 0, 0, 0, 1);
            y = (BUTTON_ROW - 1) * 20 + 68;
            cpk_dma_queue_push(1, (Uint32)g_cpk_button_label_selected, VDP2_VRAM_BASE + 64 + y * 512, 0, 112, 16);
        } else {
            cpk_text_print_vram(0x4ee, 144, 32, 20, 0, 0, 1);
        }
        if (!task->work.bytes[1]) {
            aaa_play_sfx(0xaa09, 0, NULL);
            task->work.bytes[0] = 16;
            task->work.bytes[1] = 1;
        } else {
            task->work.bytes[0] = 8;
        }
        return;
    }
    if (!BUTTON_ROW)
        return;
    button = g_cpk_pad_pressed & 0x770;
    switch (button) {
    case CPK_TITLE_BUTTON_Z: case CPK_TITLE_BUTTON_Y: case CPK_TITLE_BUTTON_X:
    case CPK_TITLE_BUTTON_B: case CPK_TITLE_BUTTON_C: case CPK_TITLE_BUTTON_A:
        break;
    default: return;
    }
    changed = 0;
    row = BUTTON_ROW - 1;
    for (i = 0; i < 6; i++) {
        if (g_cpk_custom_buttons[i] == button) {
            if (i == 2 && g_cpk_custom_buttons[2] == g_cpk_custom_buttons[3]) {
                g_cpk_custom_buttons[2] = g_cpk_custom_buttons[3] = g_cpk_custom_buttons[row];
                g_cpk_custom_buttons[row] = button;
                changed++;
                break;
            }
            if (g_cpk_custom_buttons[2] == g_cpk_custom_buttons[3] && g_cpk_custom_buttons[2] == button) {
                g_cpk_custom_buttons[i] = g_cpk_custom_buttons[2];
                g_cpk_custom_buttons[2] = g_cpk_custom_buttons[3] = button;
                changed++;
                break;
            }
            if (i != 2 && i != 3 && (row == 2 || row == 3) && g_cpk_custom_buttons[2] == g_cpk_custom_buttons[3]) {
                g_cpk_custom_buttons[i] = g_cpk_custom_buttons[2];
                g_cpk_custom_buttons[2] = g_cpk_custom_buttons[3] = button;
                changed++;
                break;
            }
            if ((i == 2 && row == 3) || (i == 3 && row == 2))
                break;
            g_cpk_custom_buttons[i] = g_cpk_custom_buttons[row];
            g_cpk_custom_buttons[row] = button;
            changed++;
        }
    }
    if (!changed)
        g_cpk_custom_buttons[BUTTON_ROW - 1] = button;
    aaa_play_sfx(0xaa0a, 0, NULL);
    cpk_draw_button_config(g_cpk_button_selection | 0xc0);
}

#undef BUTTON_ROW

void cpk_draw_button_config(Uint16 selection)
{
    Uint16 labels[4] = {0x4dc, 0x4e2, 0x4e8, 0x4ee};
    Uint16 layouts[4] = {0x524, 0x536, 0x548, 0x55a};
    Uint16 i, j, y;
    Uint32 *out;
    Uint8 *str;

    if (!(selection & 0x80)) {
        cpk_text_print_vram(labels[selection], 144, 32, 20, 0, 0, 1);
        y = 68;
        for (i = 0; i < 5; i++) {
            cpk_text_print_vram(g_cpk_button_label_offsets[i], 64, y, 20, 0, 0, 0);
            y += 20;
        }
        cpk_text_print_vram(layouts[selection], 224, 68, 20, 0, 4, 0);
        cpk_text_print_vram(0x56c, 80, 184, 20, 0, 0, 2);
    } else {
        if (!(selection & 0x40))
            cpk_text_print_vram(labels[selection & 3], 144, 32, 20, 0, 0, 1);
        selection &= 3;
        if (selection == 3) {
            out = (Uint32 *)g_cpk_button_glyph_buffer;
            for (i = 0; i < 1200; i++)
                *out++ = 0;
            y = 0;
            for (i = 0; i < 5; i++) {
                cpk_text_set_box(16, y, 20, 0, 4);
                for (j = 0; j < 6; j++) {
                    if (g_cpk_custom_buttons[i] == g_cpk_button_masks[j])
                        cpk_text_step_buffer(g_cpk_text_font, g_cpk_button_glyphs + j, g_cpk_button_glyph_buffer, 48, 0);
                }
                y += 20;
            }
        } else {
            str = g_cpk_menu_text + layouts[selection];
            cpk_text_set_box(0, 0, 20, 0, 4);
            do {
                str = cpk_text_step_buffer(g_cpk_text_font, str, g_cpk_button_glyph_buffer, 48, 0);
            } while (str);
        }
        cpk_dma_queue_push(1, (Uint32)g_cpk_button_glyph_buffer, VDP2_VRAM_BASE + 68 * 512 + 224, 0, 48, 100);
    }
}
