#include "baroque/cpk_movie.h"

Uint8 *g_cpk_record_font __attribute__((section(".b0"))) = 0;
void (*g_cpk_menu_return_task)(CpkTaskSlot *) __attribute__((section(".b0"))) = 0;
Uint8 *g_cpk_record_score_buffer __attribute__((section(".b0"))) = 0;
Uint16 *g_cpk_backup_flag_cursor __attribute__((section(".b0"))) = 0;
Uint16 g_cpk_button_selection __attribute__((section(".b0"))) = 0;
Uint16 g_cpk_backup_slot_flags[4] __attribute__((section(".b1"))) = { 0 };
Uint16 g_cpk_system_save_errors __attribute__((section(".b1"))) = 0;
Uint16 g_cpk_option_selection __attribute__((section(".b1"))) = 0;
Uint8 *g_cpk_menu_text __attribute__((section(".b1"))) = 0;
Uint8 *g_cpk_record_time_buffer __attribute__((section(".b1"))) = 0;
Uint8 *g_cpk_text_font __attribute__((section(".b1"))) = 0;
Uint32 g_cpk_backup_flags __attribute__((section(".b1"))) = 0;
Uint16 g_cpk_menu_selection __attribute__((section(".b1"))) = 0;
Uint16 g_cpk_menu_archive_index __attribute__((section(".b1"))) = 0;

void cpk_menu_sprite_task(CpkTaskSlot *task)
{
    Uint16 i;

    if (!(task->state & 1)) {
        task->state = 1;
        task->v_2c = -4 * 65536;
        task->spr.pmod = 224;
        task->spr.colr = 256;
        task->spr.scale = 100;
        task->spr.flags = 1;
        task->work.bytes[0] = 0;
    }
    task->v_28 = 0;
    for (i = 0; i < 3; i++) {
        task->spr.char_id = i;
        cpk_submit_task_sprite(task);
        task->v_28 += 128 * 65536;
    }
}

/* A zero change draws the entire menu. Otherwise the two nibbles select
 * the highlighted and unhighlighted rows to replace through DMA. */
void cpk_draw_menu_labels(Uint16 change)
{
    Sint16 labels[7] = {0x246, 0x24e, 0x256, 0x25e, 0x264, 0x26e, 0x278};
    Uint16 i, y, color, current, previous;
    Uint8 *str;

    if (!change) {
        cpk_draw_record_frame(120, 32, 14, 19);
        y = 40;
        for (i = 0; i < 7; i++) {
            cpk_text_set_box(136, y, 5, 0, 0);
            str = g_cpk_menu_text + labels[i];
            if (g_cpk_menu_enabled[i]) {
                if (i == g_cpk_menu_selection) color = 1;
                else color = 0;
            }
            else
                color = 3;
            do {
                str = cpk_text_step_vram(g_cpk_text_font, str, color);
            } while (str);
            y += 20;
        }
    } else {
        current = change >> 4;
        previous = change & 15;
        y = 40 + current * 20;
        cpk_text_set_box(0, 0, 5, 0, 0);
        str = g_cpk_menu_text + labels[current];
        do {
            str = cpk_text_step_buffer(g_cpk_text_font, str, g_cpk_menu_label_selected, 80, 1);
        } while (str);
        cpk_dma_queue_push(1, (Uint32)g_cpk_menu_label_selected, VDP2_VRAM_BASE + 136 + y * 512, 0, 80, 16);
        y = 40 + previous * 20;
        cpk_text_set_box(0, 0, 5, 0, 0);
        str = g_cpk_menu_text + labels[previous];
        do {
            str = cpk_text_step_buffer(g_cpk_text_font, str, g_cpk_menu_label_normal, 80, 0);
        } while (str);
        cpk_dma_queue_push(1, (Uint32)g_cpk_menu_label_normal, VDP2_VRAM_BASE + 136 + y * 512, 0, 80, 16);
    }
}

/* Load the backup menu, run its tasks until a choice or cancellation,
 * then release both the source archives and the text surfaces. */
Uint16 cpk_run_title_menu(void)
{
    Uint8 *archive, *buffer;
    CpkTaskSlot *tasks;
    CpkWorkRam *ram;

    ram = CPK_WORK_RAM;
    archive = cpk_gfs_load_file(g_cpk_menu_archives[g_cpk_menu_archive_index]);
    g_cpk_menu_scroll_x = g_cpk_menu_scroll_y = 0;
    cpk_pal_clear();
    cpk_vdp2_setup_nbg0(1);
    cpk_vram_fill_rect8(0, 0, 400, 512, 0);
    cpk_spr_vram_init();
    cpk_spr_load_archive(archive);
    cpk_mem_free(&archive);

    buffer = cpk_gfs_load_file(88);
    g_cpk_text_font = buffer;
    buffer = cpk_gfs_load_file(58);
    g_cpk_menu_text = buffer;
    ram->status = 0;
    cpk_task_init();
    tasks = g_cpk_tasks;
    tasks[0].fn = cpk_menu_sprite_task;
    cpk_run_tasks();
    cpk_pal_load_banks(g_cpk_menu_palette, 0, 3);
    cpk_draw_menu_labels(0);
    cpk_set_surface_priority(256, 1);
    cpk_set_surface_priority(4, 2);
    cpk_set_surface_priority(512, 3);

    buffer = cpk_mem_calloc(80 * 16);
    g_cpk_menu_label_selected = buffer;
    buffer = cpk_mem_calloc(80 * 16);
    g_cpk_menu_label_normal = buffer;
    buffer = cpk_mem_calloc(0x6600);
    g_cpk_name_grid_buffer = buffer;
    buffer = cpk_mem_calloc(80 * 32);
    g_cpk_name_highlight_buffer = buffer;
    buffer = cpk_mem_calloc(80 * 32);
    g_cpk_name_normal_buffer = buffer;
    buffer = cpk_mem_calloc(0x1000);
    g_cpk_name_page_buffer = buffer;
    buffer = cpk_mem_calloc(16 * 16);
    g_cpk_option_glyph_normal = buffer;
    buffer = cpk_mem_calloc(16 * 16);
    g_cpk_option_glyph_selected = buffer;
    buffer = cpk_mem_calloc(272 * 48);
    g_cpk_slot_text_buffer = buffer;
    buffer = cpk_mem_calloc(112 * 16);
    g_cpk_confirmation_buffer = buffer;
    buffer = cpk_mem_calloc(112 * 16);
    g_cpk_option_label_normal = buffer;
    buffer = cpk_mem_calloc(112 * 16);
    g_cpk_option_label_selected = buffer;
    buffer = cpk_mem_calloc(0x800);
    g_cpk_option_value_buffer = buffer;
    buffer = cpk_gfs_load_lz_file(132);
    g_cpk_record_font = buffer;
    cpk_vdp2_fade(0, 0x104, 32);
    tasks[1].fn = cpk_main_menu_task;
    ((Uint8 *)tasks[1].work.words)[0] = 0;
    g_cpk_menu_result = CPK_MENU_RESULT_NONE;

    while (1) {
        cpk_run_tasks();
        if (!cpk_wait_vblank()) {
            if (!g_cpk_menu_result)
                continue;
            switch (g_cpk_menu_result) {
            case CPK_MENU_RESULT_SAVE:
                cpk_prepare_game_save();
                break;
            case CPK_MENU_RESULT_LOAD:
                cpk_load_selected_save();
                break;
            case CPK_MENU_RESULT_CANCEL:
                g_cpk_menu_result = CPK_MENU_RESULT_NONE;
                break;
            case CPK_MENU_RESULT_EXIT:
                break;
            default:
                cpk_prepare_game_save();
                ram = CPK_WORK_RAM;
                ram->save_flags |= 0x200;
                g_cpk_menu_result = CPK_MENU_RESULT_SAVE;
                break;
            }
            cpk_vdp2_fade(0, 0x104, -32);
            break;
        }
        g_cpk_menu_result = CPK_MENU_RESULT_NONE;
        break;
    }
    cpk_mem_free((Uint8 **)&g_cpk_record_font);
    cpk_mem_free((Uint8 **)&g_cpk_menu_label_selected);
    cpk_mem_free((Uint8 **)&g_cpk_menu_label_normal);
    cpk_mem_free((Uint8 **)&g_cpk_name_grid_buffer);
    cpk_mem_free((Uint8 **)&g_cpk_name_highlight_buffer);
    cpk_mem_free((Uint8 **)&g_cpk_name_normal_buffer);
    cpk_mem_free((Uint8 **)&g_cpk_name_page_buffer);
    cpk_mem_free((Uint8 **)&g_cpk_option_glyph_normal);
    cpk_mem_free((Uint8 **)&g_cpk_option_glyph_selected);
    cpk_mem_free((Uint8 **)&g_cpk_slot_text_buffer);
    cpk_mem_free((Uint8 **)&g_cpk_confirmation_buffer);
    cpk_mem_free((Uint8 **)&g_cpk_option_label_normal);
    cpk_mem_free((Uint8 **)&g_cpk_option_label_selected);
    cpk_mem_free((Uint8 **)&g_cpk_option_value_buffer);
    cpk_mem_free((Uint8 **)&g_cpk_text_font);
    cpk_mem_free((Uint8 **)&g_cpk_menu_text);
    return g_cpk_menu_result;
}

/* 0x0605E040 */
Uint16 cpk_menu_repeat_tick(CpkTaskSlot *task)
{
    if (task->work.bytes[0] != 0) {
        if (g_cpk_pad_held & 0xF000U) {
            task->work.bytes[0]--;
        } else {
            task->work.bytes[0] = 0;
            task->work.bytes[1] = 0;
        }
    } else if ((g_cpk_pad_held & 0xF000U) == 0) {
        task->work.bytes[1] = 0;
    }
    return task->work.bytes[0];
}

void cpk_menu_select_exit(CpkTaskSlot *task) {
    g_cpk_menu_result = CPK_MENU_RESULT_EXIT;
}

void cpk_main_menu_task(CpkTaskSlot *task)
{
    Uint16 initial, previous, change = 0;

    if (!(task->state & 1)) {
        task->state = 1;
        g_cpk_menu_return_task = cpk_main_menu_task;
        if (task->work.bytes[0]) {
            cpk_vdp2_fade_colormix(4, -4);
            cpk_vram_fill_rect8(0, 0, 352, 512, 0);
            g_cpk_menu_scroll_y = 0;
            cpk_draw_menu_labels(0);
            cpk_wait_display_frame();
            cpk_vdp2_fade_colormix(4, 4);
        }
        task->work.bytes[0] = 0;
        task->work.bytes[1] = 0;
    }
    if (g_cpk_pad_pressed & 0x0e00) {
        aaa_play_sfx(0xaa05, 0, NULL);
        task->fn = cpk_menu_actions[g_cpk_menu_selection];
        if (!task->fn) {
            g_cpk_menu_result = CPK_MENU_RESULT_ERROR;
            return;
        }
        task->state = 0;
        task->work.bytes[0] = 0;
        return;
    }
    if (g_cpk_pad_pressed & 0x100) {
        aaa_play_sfx(0xaa06, 0, NULL);
        g_cpk_menu_result = CPK_MENU_RESULT_CANCEL;
        task->fn = NULL;
        return;
    }
    if (cpk_menu_repeat_tick(task))
        return;
    initial = g_cpk_menu_selection;
    if (g_cpk_pad_held & 0x1000) {
        previous = g_cpk_menu_selection;
        for (;;) {
            if (g_cpk_menu_selection)
                g_cpk_menu_selection--;
            else
                g_cpk_menu_selection = 6;
            if (g_cpk_menu_enabled[g_cpk_menu_selection]) {
                change = previous | (g_cpk_menu_selection << 4);
                break;
            }
        }
    }
    if (g_cpk_pad_held & 0x2000) {
        previous = g_cpk_menu_selection;
        for (;;) {
            if (g_cpk_menu_selection != 6)
                g_cpk_menu_selection++;
            else
                g_cpk_menu_selection = 0;
            if (g_cpk_menu_enabled[g_cpk_menu_selection]) {
                change = previous | (g_cpk_menu_selection << 4);
                break;
            }
        }
    }
    if (initial != g_cpk_menu_selection) {
        cpk_draw_menu_labels(change);
        if (!task->work.bytes[1]) {
            aaa_play_sfx(0xaa09, 0, NULL);
            task->work.bytes[0] = 16;
            task->work.bytes[1] = 1;
        } else {
            task->work.bytes[0] = 8;
        }
    }
}

#include "menu_data.inc"
