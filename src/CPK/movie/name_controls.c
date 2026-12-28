#include "baroque/cpk_movie.h"

#define KEY_X (40 + task->v_28 * 16)
#define KEY_Y (104 + task->v_2c * 16)
#define KEYBOARD_PAGE (TO_FIXED(256))

Uint16 cpk_update_name_controls(CpkTaskSlot *task)
{
    Uint16 previous;
    Uint8 *str;
    Sint32 page;
    Uint32 y, index;

    if (g_cpk_pad_pressed & 0x810) {
        if (task->v_28 == 3 && !task->work.bytes[3])
            return 0;
        aaa_play_sfx(0xaa09, 0, NULL);
        cpk_draw_name_options(task, 3);
        if (task->work.bytes[3]) {
            cpk_text_set_box(KEY_X, KEY_Y, 1, 0, 0);
            cpk_text_step_vram(g_cpk_text_font, &g_cpk_name_char_first, 0);
        }
        task->v_28 = 3;
        task->work.bytes[3] = 0;
        if (!task->work.bytes[1]) {
            task->work.bytes[0] = 14;
            task->work.bytes[1] = 1;
        } else {
            task->work.bytes[0] = 7;
        }
    }
    if (g_cpk_pad_pressed & 0x40) {
        if (g_cpk_name_cursor != 4) {
            aaa_play_sfx(0xaa24, 0, NULL);
            g_cpk_name_cursor++;
        }
        return 1;
    } else if (g_cpk_pad_pressed & 0x20) {
        if (g_cpk_name_cursor) {
            aaa_play_sfx(0xaa24, 0, NULL);
            g_cpk_name_cursor--;
        }
        return 1;
    }
    previous = task->work.bytes[2];
    if (g_cpk_pad_pressed & 0x80) {
        if (task->work.bytes[2] == 2)
            task->work.bytes[2] = 0;
        else
            task->work.bytes[2]++;
    } else if (g_cpk_pad_pressed & 8) {
        if (!task->work.bytes[2])
            task->work.bytes[2] = 2;
        else
            task->work.bytes[2]--;
    }
    if (previous == task->work.bytes[2])
        return 0;
    aaa_play_sfx(0xaa24, 0, NULL);
    task->work.words[1] = (Uint32)(g_cpk_menu_text + g_cpk_name_page_offsets[task->work.bytes[2]]);
    str = (Uint8 *)task->work.words[1];
    g_cpk_menu_scroll_y ^= KEYBOARD_PAGE;
    if (!task->work.bytes[3])
        cpk_draw_name_options(task, task->v_28);
    else
        cpk_draw_name_options(task, 0xff);
    g_cpk_menu_scroll_y ^= KEYBOARD_PAGE;
    page = ((Sint32)g_cpk_menu_scroll_y >> 16) ^ 256;
    cpk_vram_blit_2d((Uint32 *)g_cpk_name_highlight_buffer, (Uint8 *)VDP2_VRAM_BASE + 136 + (page + 24) * 512, 80, 32, CPK_BITMAP_MODE_8BPP);
    cpk_text_set_box(0, 0, 20, 0, 0);
    do {
        str = cpk_text_step_buffer(g_cpk_text_font, str, g_cpk_name_grid_buffer, 272, 0);
    } while (str);
    cpk_vram_blit_2d((Uint32 *)g_cpk_name_grid_buffer, (Uint8 *)VDP2_VRAM_BASE + 40 + (page + 104) * 512, 272, 96, CPK_BITMAP_MODE_8BPP);
    if (task->work.bytes[3]) {
        str = (Uint8 *)task->work.words[1];
        if (task->work.bytes[2] == 2 && task->v_2c == 5)
            task->v_2c = 4;
        index = task->v_2c * 18 + task->v_28;
        g_cpk_name_char_first = str[index];
        cpk_text_set_box(0, 0, 1, 0, 0);
        cpk_text_step_buffer(g_cpk_text_font, &g_cpk_name_char_first, g_cpk_option_glyph_selected, 16, 1);
        page = ((Sint32)g_cpk_menu_scroll_y >> 16) ^ 256;
        if (*(Sint8 *)&g_cpk_name_char_first) {
            y = KEY_Y;
            y += page;
            cpk_dma_queue_push(1, (Uint32)g_cpk_option_glyph_selected,
                               y * 512 + VDP2_VRAM_BASE + 40 + (task->v_28 * 16), 0, 16, 16);
        } else {
            y = KEY_Y;
            y += page;
            cpk_dma_queue_push(1, (Uint32)g_cpk_menu_tile,
                               y * 512 + VDP2_VRAM_BASE + 40 + (task->v_28 * 16), 0, 16, 16);
        }
    }
    cpk_wait_display_frame();
    g_cpk_menu_scroll_y ^= KEYBOARD_PAGE;
    return 1;
}

#undef KEY_X
#undef KEY_Y
#undef KEYBOARD_PAGE

Uint16 cpk_confirm_name(void)
{
    Uint16 i, sum;

    aaa_play_sfx(0xaa23, 0, NULL);
    if (g_cpk_name_cursor != 4) {
        if (g_cpk_name_cursor != 0) {
            g_cpk_save_name[--g_cpk_name_cursor] = 0;
        } else if (g_cpk_save_name[0]) {
            g_cpk_save_name[0] = 0;
            g_cpk_name_cursor |= 0x80;
        } else {
            sum = 0;
            for (i = 0; i < 5; i++)
                sum += g_cpk_save_name[i];
            if (!sum)
                return 1;
        }
    } else {
        if (g_cpk_save_name[g_cpk_name_cursor] == 0) {
            g_cpk_save_name[--g_cpk_name_cursor] = 0;
        } else {
            g_cpk_save_name[g_cpk_name_cursor] = 0;
            g_cpk_name_cursor |= 0x80;
        }
    }
    return 0;
}

/* Encode a number in the menu font, blanking leading zeroes unless bit
 * seven requests a fixed-width field. */
void cpk_format_number(Uint8 *dst, Sint32 value, Uint16 format)
{
    Uint32 divisor;
    Uint16 negative, started;
    Uint8 digit;

    switch (format & 0x7f) {
    case CPK_RECORD_NUMBER_ONES: divisor = 1; break;
    case CPK_RECORD_NUMBER_TENS:
        if (value > 100)
            value %= 100;
        divisor = 10;
        break;
    case CPK_RECORD_NUMBER_HUNDREDS: divisor = 100; break;
    case CPK_RECORD_NUMBER_THOUSANDS: divisor = 1000; break;
    case CPK_RECORD_NUMBER_CLOCK: divisor = 10000000; break;
    default: return;
    }
    if (value < 0) {
        negative = 1;
        value = -value;
    } else {
        negative = 0;
    }
    started = format & 0x80;
    while (divisor) {
        digit = value / divisor;
        if (started || divisor == 1) {
            started++;
            *dst++ = 0xa2 + digit;
        } else if (digit) {
            started = 1;
            *dst++ = 0xa2 + digit;
        } else {
            *dst++ = 0;
        }
        value %= divisor;
        divisor /= 10;
    }
    if (negative)
        dst[-2] = 0xf1;
}
