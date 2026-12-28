/* The name editor uses a command strip above three pages of character keys.
 * Task 2 displays the five-character name independently of the cursor. */
#include "baroque/cpk_movie.h"

#define DELAY task->work.bytes[0]
#define REPEAT task->work.bytes[1]
#define PAGE task->work.bytes[2]
#define GRID task->work.bytes[3]
#define KEYS ((Uint8 *)task->work.words[1])
#define NAME_TASK g_cpk_tasks[2]
#define BACK_PAGE TO_FIXED(256)
#define RETURN_MENU() \
    do { \
        task->fn = g_cpk_menu_return_task; \
        task->state = 0; \
        DELAY = 0xff; \
        NAME_TASK.fn = NULL; \
    } while (0)
#define SELECT_COMMAND() \
    { \
        GRID = 0; \
        aaa_play_sfx(0xaa09, 0, NULL); \
        cpk_text_set_box(40 + old_x * 16, 104 + old_y * 16, 1, 0, 0); \
        cpk_text_step_vram(g_cpk_text_font, &g_cpk_name_char_first, 0); \
        if (x <= 4) \
            x = 0; \
        else if (x <= 8) \
            x = 1; \
        else if (x <= 12) \
            x = 2; \
        else \
            x = 3; \
        cpk_draw_name_options(task, x); \
        task->v_28 = x; \
        if (!REPEAT) { \
            DELAY = 14; \
            REPEAT = 1; \
        } else \
            DELAY = 7; \
    }

void cpk_name_entry(CpkTaskSlot *task)
{
    Uint16 x, y, old_x, old_y, i;
    Uint8 *str;
    Sint32 page;
    Uint32 index, dst, row;

    if (!(task->state & 1)) {
        task->state = 1;
        DELAY = 0;
        REPEAT = 0;
        cpk_vdp2_fade_colormix(4, -4);
        cpk_vram_fill_rect8(0, 0, 352, 512, 0);
        g_cpk_menu_scroll_y = 0;
        if (g_cpk_menu_return_task != cpk_main_menu_task)
            NAME_TASK.work.bytes[0] = 1;
        else
            NAME_TASK.work.bytes[0] = 0;
        NAME_TASK.fn = cpk_name_display_task;
        NAME_TASK.state = 0;
        cpk_name_display_task(&NAME_TASK);
        PAGE = 0;
        GRID = 1;
        cpk_draw_record_frame(32, 56, 36, 132);
        cpk_draw_name_options(task, 16);
        cpk_draw_record_frame(24, 96, 38, 142);

        /* Draw the keyboard, then highlight its first key. */
        do {
            cpk_text_set_box(0, 0, 20, 0, 0);
            str = g_cpk_menu_text + 0x2a8;
            do {
                do {
                    str = cpk_text_step_buffer(g_cpk_text_font, str, g_cpk_name_grid_buffer, 272, 0);
                } while (0U);
            } while (str);
        } while (0U);
        g_cpk_name_char_first = g_cpk_menu_text[0x2a8];
        cpk_text_set_box(0, 0, 1, 0, 0);
        cpk_text_step_buffer(g_cpk_text_font, &g_cpk_name_char_first, g_cpk_name_grid_buffer, 272, 1);
        cpk_vram_blit_2d((Uint32 *)g_cpk_name_grid_buffer, (Uint8 *)VDP2_VRAM_BASE + 40 + 104 * 512, 272, 96, CPK_BITMAP_MODE_8BPP);
        cpk_wait_display_frame();
        cpk_vdp2_fade_colormix(4, 4);
        task->work.words[1] = (Uint32)(g_cpk_menu_text + 0x2a8);
        task->v_28 = 0;
        task->v_2c = 0;
    }

    x = task->v_28;
    y = task->v_2c;
    old_x = x;
    old_y = y;
    if (DELAY) {
        if (g_cpk_pad_held & 0xf000)
            DELAY--;
        else {
            DELAY = 0;
            REPEAT = 0;
        }
    } else if (!(g_cpk_pad_held & 0xf000))
        REPEAT = 0;

    switch (GRID) {
    case 0: /* Command strip */
        if (cpk_update_name_controls(task))
            return;
        if (g_cpk_pad_pressed & 0xe00) {
            switch (x) {
            case 0:
                /* Prepare the next alphabet on the hidden page. */
                do {
                    if (g_cpk_pad_pressed & 0x800)
                        goto handle_move;
                    aaa_play_sfx(0xaa24, 0, NULL);
                    if (PAGE == 2)
                        PAGE = 0;
                    else
                        PAGE++;
                    task->work.words[1] = (Uint32)(g_cpk_menu_text + g_cpk_name_page_offsets[PAGE]);
                    str = KEYS;
                    g_cpk_menu_scroll_y ^= BACK_PAGE;
                    cpk_draw_name_options(task, x);
                    g_cpk_menu_scroll_y ^= BACK_PAGE;
                    page = ((Sint32)g_cpk_menu_scroll_y >> 16) ^ 256;
                    cpk_vram_blit_2d((Uint32 *)g_cpk_name_highlight_buffer, (Uint8 *)VDP2_VRAM_BASE + 136 + (page + 24) * 512,
                                     80, 32, CPK_BITMAP_MODE_8BPP);
                    cpk_text_set_box(0, 0, 20, 0, 0);
                    do {
                        str = cpk_text_step_buffer(g_cpk_text_font, str, g_cpk_name_grid_buffer, 272, 0);
                    } while (str);
                } while (0U);
                cpk_vram_blit_2d((Uint32 *)g_cpk_name_grid_buffer, (Uint8 *)VDP2_VRAM_BASE + 40 + (page + 104) * 512, 272,
                                 96, CPK_BITMAP_MODE_8BPP);
                cpk_wait_display_frame();
                g_cpk_menu_scroll_y ^= BACK_PAGE;
                return;
            case 1:
                if (g_cpk_pad_pressed & 0x800)
                    break;
                if (g_cpk_name_cursor != 4) {
                    aaa_play_sfx(0xaa24, 0, NULL);
                    g_cpk_name_cursor++;
                }
                break;
            case 2:
                if (g_cpk_pad_pressed & 0x800)
                    break;
                if (g_cpk_name_cursor) {
                    aaa_play_sfx(0xaa24, 0, NULL);
                    g_cpk_name_cursor--;
                }
                break;
            case 3:
                aaa_play_sfx(0xaa05, 0, NULL);
                for (i = 0; i < 5; i++) {
                    if (g_cpk_save_name[i]) {
                        if (g_cpk_menu_return_task == cpk_main_menu_task) {
                            task->fn = NULL;
                            g_cpk_menu_result = CPK_MENU_RESULT_SAVE;
                        } else {
                            task->fn = g_cpk_menu_return_task;
                            DELAY = 0;
                        }
                        NAME_TASK.fn = NULL;
                        return;
                    }
                }
                RETURN_MENU();
                return;
            }
        } else if (g_cpk_pad_pressed & 0x100) {
            if (cpk_confirm_name()) {
                RETURN_MENU();
                return;
            }
        }
    handle_move:
        if (DELAY)
            return;
        if (g_cpk_pad_held & 0x4000) {
            if (x)
                x--;
            else
                x = 3;
        }
        if (g_cpk_pad_held & 0x8000) {
            if (x != 3)
                x++;
            else
                x = 0;
        }
        if (g_cpk_pad_held & 0x3000) {
            aaa_play_sfx(0xaa09, 0, NULL);
            GRID = 1;
            aaa_play_sfx(0xaa09, 0, NULL);
            DELAY = 7;
            REPEAT = 1;
            cpk_draw_name_options(task, 16);
            switch (x) {
            case 0: x = 1; break;
            case 1: x = 6; break;
            case 2: x = 10; break;
            case 3: x = 14; break;
            }
            task->v_28 = x;
            if (g_cpk_pad_held & 0x2000)
                y = 0;
            else {
                if (PAGE == 2)
                    y = 4;
                else
                    y = 5;
            }
            task->v_2c = y;
            str = KEYS;
            index = y * 18 + x;
            g_cpk_name_char_first = str[index];
            cpk_text_set_box(40 + x * 16, 104 + y * 16, 1, 0, 0);
            if (*(Sint8 *)&g_cpk_name_char_first)
                cpk_text_step_vram(g_cpk_text_font, &g_cpk_name_char_first, 1);
            else {
                page = (Sint32)g_cpk_menu_scroll_y >> 16;
                row = 104 + y * 16;
                dst = (page + row) * 512 + VDP2_VRAM_BASE + 40 + x * 16;
                cpk_dma_queue_push(1, (Uint32)g_cpk_menu_tile, dst, 0, 16, 16);
            }
        } else if (old_x != x) {
            cpk_draw_name_options(task, x);
            if (!REPEAT) {
                aaa_play_sfx(0xaa09, 0, NULL);
                DELAY = 14;
                REPEAT = 1;
            } else
                DELAY = 7;
            task->v_28 = x;
        }
        break;
    case 1: /* Character grid: skip the two separator columns. */
        if (!DELAY) {
            if (g_cpk_pad_held & 0x4000) {
                if (x != 0) {
                    if (x == 6)
                        x = 4;
                    else if (x == 12)
                        x = 10;
                    else
                        x--;
                } else
                    x = 16;
            }
            if (g_cpk_pad_held & 0x8000) {
                if (x != 16) {
                    if (x == 4)
                        x = 6;
                    else if (x == 10)
                        x = 12;
                    else
                        x++;
                } else
                    x = 0;
            }
            if (g_cpk_pad_held & 0x1000) {
                if (y)
                    y--;
                else {
                    SELECT_COMMAND();
                    return;
                }
            }
            if (g_cpk_pad_held & 0x2000)
                y++;
            if (y > 5) {
                switch (PAGE) {
                case 0:
                    if (old_x == 10 && x == 12)
                        x = 0;
                    else if (old_x == 0 && x == 16)
                        x = 10;
                    else
                        x = old_x;
                    break;
                case 1:
                    if (old_x == 12 && x == 13)
                        x = 0;
                    else if (old_x == 0 && x == 16)
                        x = 12;
                    else
                        x = old_x;
                    break;
                default: x = old_x; break;
                }
                SELECT_COMMAND();
                return;
            }
            /* Erase the previous highlight and queue the new tile. */
            if (old_x != x || old_y != y) {
                str = KEYS;
                index = old_y * 18 + old_x;
                g_cpk_name_char_second = str[index];
                cpk_text_set_box(0, 0, 1, 0, 0);
                cpk_text_step_buffer(g_cpk_text_font, &g_cpk_name_char_second, g_cpk_option_glyph_normal, 16, 0);
                page = (Sint32)g_cpk_menu_scroll_y >> 16;
                row = 104 + old_y * 16;
                dst = (page + row) * 512 + VDP2_VRAM_BASE + 40 + old_x * 16;
                cpk_dma_queue_push(1, (Uint32)g_cpk_option_glyph_normal, dst, 0, 16, 16);

                str = KEYS;
                index = y * 18 + x;
                g_cpk_name_char_first = str[index];
                cpk_text_set_box(0, 0, 1, 0, 0);
                cpk_text_step_buffer(g_cpk_text_font, &g_cpk_name_char_first, g_cpk_option_glyph_selected, 16, 1);
                page = (Sint32)g_cpk_menu_scroll_y >> 16;
                if (*(Sint8 *)&g_cpk_name_char_first) {
                    row = 104 + y * 16;
                    dst = (page + row) * 512 + VDP2_VRAM_BASE + 40 + x * 16;
                    cpk_dma_queue_push(1, (Uint32)g_cpk_option_glyph_selected, dst, 0, 16, 16);
                } else {
                    row = 104 + y * 16;
                    dst = (page + row) * 512 + VDP2_VRAM_BASE + 40 + x * 16;
                    cpk_dma_queue_push(1, (Uint32)g_cpk_menu_tile, dst, 0, 16, 16);
                }
                if (!REPEAT) {
                    aaa_play_sfx(0xaa09, 0, NULL);
                    DELAY = 14;
                    REPEAT = 1;
                } else
                    DELAY = 7;
                task->v_28 = x;
                task->v_2c = y;
            }
        }
        if (cpk_update_name_controls(task))
            return;
        if (g_cpk_pad_pressed & 0x600) {
            aaa_play_sfx(0xaa0a, 0, NULL);
            str = KEYS;
            index = y * 18 + x;
            g_cpk_save_name[g_cpk_name_cursor] = str[index];
            if (g_cpk_name_cursor != 4)
                g_cpk_name_cursor++;
            else
                g_cpk_name_cursor |= 0x80;
        } else if (g_cpk_pad_pressed & 0x100) {
            if (cpk_confirm_name())
                RETURN_MENU();
        }
        break;
    }
}

#include "menu_art.inc"
