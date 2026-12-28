#include "baroque/cpk_movie.h"

void cpk_menu_prompt_task(CpkTaskSlot *task)
{
    if (!(task->state & 1)) {
        task->state = 1;
        cpk_vdp2_fade_colormix(4, -4);
        cpk_vram_fill_rect8(0, 0, 352, 512, 0);
        g_cpk_menu_scroll_y = 0;
        cpk_text_print_vram(0x264, 136, 16, 20, 0, 0, 0);
        cpk_refresh_save_slots(task->work.bytes[0]);
        cpk_wait_display_frame();
        cpk_vdp2_fade_colormix(4, 4);
        task->work.bytes[0] = 0;
    }
    if (!task->work.bytes[0]) {
        switch (cpk_update_slot_cursor()) {
        case CPK_SLOT_CURSOR_SAVE:
            g_cpk_menu_return_task = cpk_save_game_task;
            task->fn = cpk_name_entry;
            task->state = 0;
            cpk_backup_copy_bytes(g_cpk_previous_name, CPK_FIRST_SAVE_NAME + g_cpk_save_slot * 4380, 6);
            break;
        case CPK_SLOT_CURSOR_RETURN:
            task->state = 0;
            task->fn = cpk_main_menu_task;
            task->work.bytes[0] = 0xff;
            break;
        }
    }
}

void cpk_draw_prompt_sprites(CpkTaskSlot *task)
{
    Uint16 i;

    task->spr.char_id = 3;
    task->v_2c = 24 << 16;
    for (i = 0; i < 4; i++) {
        task->v_28 = (Uint32)g_cpk_prompt_positions[i] << 16;
        cpk_submit_task_sprite(task);
        task->spr.char_id++;
    }
    switch (task->work.bytes[1]) {
    case 0:
        task->v_28 = 240 << 16;
        task->spr.char_id = 7;
        cpk_submit_task_sprite(task);
        task->v_28 = 280 << 16;
        task->spr.char_id++;
        cpk_submit_task_sprite(task);
        task->v_28 = 312 << 16;
        task->v_2c = 16 << 16;
        task->spr.char_id = 11;
        cpk_submit_task_sprite(task);
        break;
    case 1:
        task->v_28 = 244 << 16;
        task->spr.char_id = 9;
        cpk_submit_task_sprite(task);
        task->v_28 = 312 << 16;
        task->v_2c = 16 << 16;
        task->spr.char_id = 10;
        cpk_submit_task_sprite(task);
        break;
    }
    if (task->work.bytes[2] != 1) {
        task->v_28 = 32 << 16;
        task->v_2c = 16 << 16;
        task->spr.char_id = 12;
        cpk_submit_task_sprite(task);
    }
    if (task->work.bytes[2] != 41) {
        task->v_28 = 32 << 16;
        task->v_2c = 200 << 16;
        task->spr.char_id = 13;
        cpk_submit_task_sprite(task);
    }
}
