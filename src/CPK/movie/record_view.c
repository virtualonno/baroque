#include "records.h"

/* Record-view task states describe the two scroll directions and teardown. */
enum {
    CPK_RECORD_VIEW_DRAW = 0,
    CPK_RECORD_VIEW_INPUT = 1,
    CPK_RECORD_VIEW_SCROLL_DOWN = 2,
    CPK_RECORD_VIEW_DRAW_DOWN = 3,
    CPK_RECORD_VIEW_SETTLE_DOWN = 4,
    CPK_RECORD_VIEW_EXIT = 5,
    CPK_RECORD_VIEW_CLOSED = 6,
    CPK_RECORD_VIEW_SCROLL_UP = 20,
    CPK_RECORD_VIEW_DRAW_UP = 21,
    CPK_RECORD_VIEW_SETTLE_UP = 22,
    CPK_RECORD_VIEW_DONE = 0xFF
};

#define RECORD_STATE task->work.bytes[0]
#define RECORD_PAGE task->work.bytes[1]
#define FIRST_RANK task->work.bytes[2]
#define RECORD_FADE task->work.halves[2]

/* Drive the 50-entry ranking table viewer: 10 rows per vertical scroll page,
 * with left/right toggling between score/floor and play-time columns. */
void cpk_record_view_task(CpkTaskSlot *task)
{
    CpkRecordTable *table;
    Uint8 *archive, *buffer;

    if (!(task->state & 1)) {
        task->state = 1;
        cpk_vdp2_fade(0, 0x104, -32);
        archive = cpk_gfs_load_file(133);
        if (g_cpk_reset_requested)
            return;
        g_cpk_texture_cursor = 0x25c08000;
        g_cpk_sprite_char_index = 0;
        cpk_spr_load_archive(archive);
        cpk_mem_free(&archive);
        RECORD_STATE = CPK_RECORD_VIEW_DRAW;
        RECORD_PAGE = 0;
        table = CPK_RECORD_TABLE;
        if (!table->selected)
            FIRST_RANK = 1;
        else if (table->selected <= 10)
            FIRST_RANK = 1;
        else if (table->selected <= 20)
            FIRST_RANK = 11;
        else if (table->selected <= 30)
            FIRST_RANK = 21;
        else if (table->selected <= 40)
            FIRST_RANK = 31;
        else
            FIRST_RANK = 41;
        task->work.bytes[8] = 0;
        task->work.bytes[9] = 8;
        task->spr.pmod = 160;
        task->spr.colr = 0;
        task->spr.scale = 100;
        task->spr.flags = 1;
        task->spr.char_id = 3;
        cpk_vram_fill_rect8(0, 0, 352, 512, 0);
        g_cpk_menu_scroll_y = 0;
        cpk_draw_prompt_sprites(task);
        buffer = cpk_mem_calloc(80 * 160);
        g_cpk_record_score_buffer = buffer;
        buffer = cpk_mem_calloc(80 * 160);
        g_cpk_record_time_buffer = buffer;
        cpk_set_window(0, 0, 4, 4, 24, 32, 340, 200);
        return;
    }
    switch (RECORD_STATE) {
    case CPK_RECORD_VIEW_DRAW:
        cpk_draw_record_page(FIRST_RANK, RECORD_PAGE);
        cpk_vdp2_fade(0, 0x104, 32);
        cpk_draw_prompt_sprites(task);
        RECORD_STATE = CPK_RECORD_VIEW_INPUT;
        return;
    case CPK_RECORD_VIEW_INPUT:
        if (g_cpk_pad_pressed & 0x100) {
            RECORD_STATE = CPK_RECORD_VIEW_EXIT;
            break;
        }
        if (g_cpk_pad_pressed & 0x4000) {
            if (RECORD_PAGE) {
                aaa_play_sfx(0xaa09, 0, NULL);
                RECORD_PAGE--;
                cpk_dma_queue_push(1, (Uint32)g_cpk_record_score_buffer, VDP2_VRAM_BASE + 39 * 512 + 240, 0, 80, 160);
            }
        } else if (g_cpk_pad_pressed & 0x8000) {
            if (!RECORD_PAGE) {
                aaa_play_sfx(0xaa09, 0, NULL);
                RECORD_PAGE++;
                cpk_dma_queue_push(1, (Uint32)g_cpk_record_time_buffer, VDP2_VRAM_BASE + 39 * 512 + 240, 0, 80, 160);
            }
        }
        if (g_cpk_pad_pressed & 0x1000) {
            if (FIRST_RANK != 1) {
                FIRST_RANK -= 10;
                RECORD_FADE = 0;
                RECORD_STATE = CPK_RECORD_VIEW_SCROLL_UP;
                aaa_play_sfx(0xaa0a, 0, NULL);
            }
        } else if (g_cpk_pad_pressed & 0x2000) {
            if (FIRST_RANK != 41) {
                FIRST_RANK += 10;
                RECORD_FADE = 0;
                RECORD_STATE = CPK_RECORD_VIEW_SCROLL_DOWN;
                aaa_play_sfx(0xaa0a, 0, NULL);
            }
        }
        break;
    case CPK_RECORD_VIEW_SCROLL_DOWN:
        cpk_set_surface_ratio(4, task->work.bytes[4]);
        if (RECORD_FADE < 0x1f00)
            RECORD_FADE += 0x180;
        g_cpk_menu_scroll_y += TO_FIXED(8);
        if (g_cpk_menu_scroll_y == TO_FIXED(256))
            RECORD_STATE = CPK_RECORD_VIEW_DRAW_DOWN;
        break;
    case CPK_RECORD_VIEW_DRAW_DOWN:
        cpk_draw_record_page(FIRST_RANK, RECORD_PAGE);
        RECORD_STATE = CPK_RECORD_VIEW_SETTLE_DOWN;
        g_cpk_menu_scroll_y = TO_FIXED(256);
        break;
    case CPK_RECORD_VIEW_SETTLE_DOWN:
        cpk_set_surface_ratio(4, task->work.bytes[4]);
        if ((Sint32)g_cpk_menu_scroll_y > TO_FIXED(320) && ((Sint16)RECORD_FADE & 0xff00))
            RECORD_FADE -= 0x200;
        g_cpk_menu_scroll_y = (g_cpk_menu_scroll_y + TO_FIXED(8)) & TO_FIXED(511);
        if (!g_cpk_menu_scroll_y)
            RECORD_STATE = CPK_RECORD_VIEW_INPUT;
        break;
    case CPK_RECORD_VIEW_SCROLL_UP:
        cpk_set_surface_ratio(4, task->work.bytes[4]);
        if (RECORD_FADE < 0x1f00)
            RECORD_FADE += 0x180;
        g_cpk_menu_scroll_y -= TO_FIXED(8);
        if (g_cpk_menu_scroll_y == -TO_FIXED(256))
            RECORD_STATE = CPK_RECORD_VIEW_DRAW_UP;
        break;
    case CPK_RECORD_VIEW_DRAW_UP:
        cpk_draw_record_page(FIRST_RANK, RECORD_PAGE);
        RECORD_STATE = CPK_RECORD_VIEW_SETTLE_UP;
        g_cpk_menu_scroll_y = TO_FIXED(256);
        break;
    case CPK_RECORD_VIEW_SETTLE_UP:
        cpk_set_surface_ratio(4, task->work.bytes[4]);
        if ((Sint32)g_cpk_menu_scroll_y < TO_FIXED(160) && ((Sint16)RECORD_FADE & 0xff00))
            RECORD_FADE -= 0x200;
        g_cpk_menu_scroll_y -= TO_FIXED(8);
        if (!g_cpk_menu_scroll_y)
            RECORD_STATE = CPK_RECORD_VIEW_INPUT;
        break;
    case CPK_RECORD_VIEW_EXIT:
        aaa_play_sfx(0xaa06, 0, NULL);
        cpk_mem_free((Uint8 **)&g_cpk_record_score_buffer);
        cpk_mem_free((Uint8 **)&g_cpk_record_time_buffer);
        cpk_vdp2_fade(0, 0x104, -32);
        archive = cpk_gfs_load_file(g_cpk_menu_archives[g_cpk_menu_archive_index]);
        if (g_cpk_reset_requested)
            return;
        cpk_spr_vram_init();
        cpk_spr_load_archive(archive);
        cpk_mem_free(&archive);
        cpk_vram_fill_rect8(0, 0, 352, 512, 0);
        RECORD_STATE++;
        return;
    case CPK_RECORD_VIEW_CLOSED:
        cpk_vdp2_fade(0, 0x104, 32);
        cpk_set_window(0, 0, 0, 0, 0, 0, 352, 240);
        task->fn = cpk_main_menu_task;
        RECORD_STATE = CPK_RECORD_VIEW_DONE;
        task->state = 0;
        return;
    }
    cpk_draw_prompt_sprites(task);
}

#undef RECORD_STATE
#undef RECORD_PAGE
#undef FIRST_RANK
#undef RECORD_FADE
