#include "baroque/cpk_movie.h"

#define SET_TOGGLE(index, value, flag) \
    if (value ? !settings[index] : settings[index]) { \
        settings[index] = value; \
        change = g_cpk_option_selection | flag; \
    }

#define UPDATE_VOLUME(index, y, volume) \
    g_cpk_option_glyph[0] = 0xa2 + old; \
    cpk_text_print_buf(g_cpk_option_glyph, g_cpk_option_glyph_normal, 16, 0, 0, 0, 0); \
    g_cpk_option_glyph[0] = 0xa2 + settings[index]; \
    cpk_text_print_buf(g_cpk_option_glyph, g_cpk_option_glyph_selected, 16, 0, 0, 0, 1); \
    x = 160 + old * 20; \
    cpk_dma_queue_push(1, (Uint32)g_cpk_option_glyph_normal, VDP2_VRAM_BASE + y * 512 + x, 0, 16, 16); \
    x = 160 + settings[index] * 20; \
    cpk_dma_queue_push(1, (Uint32)g_cpk_option_glyph_selected, VDP2_VRAM_BASE + y * 512 + x, 0, 16, 16); \
    volume = settings[index]; \
    aaa_audio_apply_volumes(1)

/* Edit the six persistent option rows in work RAM (0x06001034), live-updating
 * BGM/SFX volumes and opening the button-layout task on row 5. */
void cpk_options_task(CpkTaskSlot *task)
{
    Uint16 *settings, *buttons;
    Uint16 old, change, previous, first, second, x, row;
    Uint8 *str, **strings;

    old = 0;
    if (!(task->state & 1)) {
        task->state = 1;
        cpk_vdp2_fade_colormix(4, -4);
        if (g_cpk_reset_requested)
            return;
        cpk_vram_fill_rect8(0, 0, 352, 512, 0);
        cpk_draw_record_frame(24, 48, 38, 19);
        task->work.bytes[0] = 0;
        task->work.bytes[1] = 0;
        task->work.bytes[4] = 0;
        cpk_draw_options(g_cpk_option_selection);
        cpk_vdp2_fade_colormix(4, 4);
        return;
    }
    if (cpk_menu_repeat_tick(task))
        return;
    settings = CPK_WORK_RAM_SETTINGS;
    if ((g_cpk_pad_pressed & 0xe00) && g_cpk_option_selection == 5) {
        aaa_play_sfx(0xaa05, 0, NULL);
        task->fn = cpk_button_config_task;
        task->work.bytes[0] = 0xff;
        task->state = 0;
        return;
    }
    if (g_cpk_pad_pressed & 0x100) {
        aaa_play_sfx(0xaa06, 0, NULL);
        g_aaa_mono_bgm = settings[4];
        buttons = g_cpk_button_layouts[g_cpk_button_selection];
        settings[9] = g_cpk_button_selection;
        settings[10] = *buttons++;
        settings[11] = *buttons++;
        settings[12] = *buttons++;
        settings[13] = *buttons++;
        settings[14] = *buttons++;
        task->fn = cpk_main_menu_task;
        task->work.bytes[0] = 0xff;
        task->state = 0;
        return;
    }
    change = 0;
    if (g_cpk_pad_held & 0x4000) {
        switch (g_cpk_option_selection) {
        case CPK_MENU_OPTION_SYSTEM: SET_TOGGLE(3, 0, 0x80); break;
        case CPK_MENU_OPTION_SOUND: SET_TOGGLE(4, 0, 0x80); break;
        case CPK_MENU_OPTION_BGM_VOLUME:
            if (settings[5]) {
                old = settings[5];
                settings[5]--;
                change = g_cpk_option_selection | 0x80;
            }
            break;
        case CPK_MENU_OPTION_EFFECT_VOLUME:
            if (settings[6]) {
                old = settings[6];
                settings[6]--;
                change = g_cpk_option_selection | 0x80;
            }
            break;
        case CPK_MENU_OPTION_BRIGHTNESS: SET_TOGGLE(7, 0, 0x80); break;
        }
    } else if (g_cpk_pad_held & 0x8000) {
        switch (g_cpk_option_selection) {
        case CPK_MENU_OPTION_SYSTEM: SET_TOGGLE(3, 1, 0x90); break;
        case CPK_MENU_OPTION_SOUND: SET_TOGGLE(4, 1, 0x90); break;
        case CPK_MENU_OPTION_BGM_VOLUME:
            if (settings[5] != 7) {
                old = settings[5];
                settings[5]++;
                change = g_cpk_option_selection | 0x80;
            }
            break;
        case CPK_MENU_OPTION_EFFECT_VOLUME:
            if (settings[6] != 7) {
                old = settings[6];
                settings[6]++;
                change = g_cpk_option_selection | 0x80;
            }
            break;
        case CPK_MENU_OPTION_BRIGHTNESS: SET_TOGGLE(7, 1, 0x90); break;
        }
    }
    previous = g_cpk_option_selection;
    if (g_cpk_pad_held & 0x1000) {
        if (g_cpk_option_selection)
            g_cpk_option_selection--;
        else
            g_cpk_option_selection = 5;
    } else if (g_cpk_pad_held & 0x2000) {
        if (g_cpk_option_selection != 5)
            g_cpk_option_selection++;
        else
            g_cpk_option_selection = 0;
    }
    if (previous != g_cpk_option_selection) {
        cpk_draw_options(previous | (g_cpk_option_selection << 4) | 0x80);
        if (!task->work.bytes[1]) {
            aaa_play_sfx(0xaa09, 0, NULL);
            task->work.bytes[0] = 16;
            task->work.bytes[1] = 1;
        } else {
            task->work.bytes[0] = 8;
        }
    }
    if (!change)
        return;
    switch (change & 7) {
    case CPK_MENU_OPTION_SYSTEM:
    case CPK_MENU_OPTION_SOUND:
    case CPK_MENU_OPTION_BRIGHTNESS:
        if (!(change & 16)) {
            first = 1;
            second = 0;
        } else {
            first = 0;
            second = 1;
        }
        strings = &g_cpk_menu_text;
        row = change & 7;
        str = *strings + g_cpk_option_values[row * 2];
        cpk_text_print_buf(str, g_cpk_option_value_buffer, 64, 0, 0, 0, first);
        str = *strings + g_cpk_option_values[row * 2 + 1];
        cpk_text_print_buf(str, g_cpk_option_value_buffer + 1024, 64, 0, 0, 0, second);
        cpk_dma_queue_push(1, (Uint32)g_cpk_option_value_buffer, VDP2_VRAM_BASE + 160 + (56 + row * 24) * 512, 0, 64, 16);
        cpk_dma_queue_push(1, (Uint32)(g_cpk_option_value_buffer + 1024), VDP2_VRAM_BASE + 248 + (56 + row * 24) * 512, 0, 64, 16);
        break;
    case CPK_MENU_OPTION_BGM_VOLUME:
        UPDATE_VOLUME(5, 104, g_aaa_bgm_enabled);
        break;
    case CPK_MENU_OPTION_EFFECT_VOLUME:
        UPDATE_VOLUME(6, 128, g_aaa_effects_volume);
        break;
    }
    if (!task->work.bytes[1]) {
        aaa_play_sfx(0xaa24, 0, NULL);
        task->work.bytes[0] = 16;
        task->work.bytes[1] = 1;
    } else {
        task->work.bytes[0] = 8;
    }
}

#undef SET_TOGGLE
#undef UPDATE_VOLUME

#define OPTION_PAIR(setting, left, right, y) \
    if (!(setting)) { \
        first = 1; \
        second = 0; \
    } else { \
        second = 1; \
        first = 0; \
    } \
    cpk_text_print_vram(left, 160, y, 20, 0, 0, first); \
    cpk_text_print_vram(right, 248, y, 20, 0, 0, second)

void cpk_draw_options(Uint16 selection)
{
    Uint16 first, second, i, y;
    Uint16 *settings;
    Uint8 *str;

    if (selection & 0x80) {
        first = selection & 7;
        second = (selection & 0x70) >> 4;
        str = g_cpk_menu_text + g_cpk_option_labels[first];
        cpk_text_print_buf(str, g_cpk_option_label_normal, 112, 0, 0, 0, 0);
        str = g_cpk_menu_text + g_cpk_option_labels[second];
        cpk_text_print_buf(str, g_cpk_option_label_selected, 112, 0, 0, 0, 1);
        cpk_dma_queue_push(1, (Uint32)g_cpk_option_label_normal, VDP2_VRAM_BASE + 40 + (56 + first * 24) * 512, 0, 112, 16);
        cpk_dma_queue_push(1, (Uint32)g_cpk_option_label_selected, VDP2_VRAM_BASE + 40 + (56 + second * 24) * 512, 0, 112, 16);
    } else {
        settings = CPK_WORK_RAM_SETTINGS;
        g_cpk_menu_scroll_y = 0;
        cpk_text_print_vram(0x26e, 136, 16, 20, 0, 0, 0);
        y = 56;
        for (i = 0; i < 6; i++) {
            if (i != selection)
                cpk_text_print_vram(g_cpk_option_labels[i], 40, y, 20, 0, 0, 0);
            else
                cpk_text_print_vram(g_cpk_option_labels[i], 40, y, 20, 0, 0, 1);
            y += 24;
        }
        OPTION_PAIR(settings[3], 0x4b2, 0x4ba, 56);
        OPTION_PAIR(settings[4], 0x4c4, 0x4ca, 80);
        OPTION_PAIR(settings[7], 0x4d0, 0x4d6, 152);
        first = settings[5];
        second = settings[6];
        y = 160;
        for (i = 0; i < 8; i++) {
            g_cpk_option_glyph[0] = 0xa2 + i;
            cpk_text_set_box(y, 104, 1, 0, 0);
            if (i == first)
                cpk_text_step_vram(g_cpk_text_font, g_cpk_option_glyph, 1);
            else
                cpk_text_step_vram(g_cpk_text_font, g_cpk_option_glyph, 0);
            cpk_text_set_box(y, 128, 1, 0, 0);
            if (i == second)
                cpk_text_step_vram(g_cpk_text_font, g_cpk_option_glyph, 1);
            else
                cpk_text_step_vram(g_cpk_text_font, g_cpk_option_glyph, 0);
            y += 20;
        }
    }
}

#undef OPTION_PAIR
