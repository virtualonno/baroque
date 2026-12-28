/* Title loop, SCU VBlank/Timer0 interrupts, and Cinepak movie playback. */

#include "saturn/types.h"
#include "saturn/hw.h"
#include "baroque/cpk_movie.h"

static Uint16 g_cpk_title_state;
static CdcStatus g_cpk_cd_status;
static Uint32 g_cpk_random_seed;
static Uint8 g_cpk_pcm_work[0x9024];
static const char *g_cpk_movie_name;
static Uint16 g_cpk_back_color;
static Uint8 g_cpk_movie_work[0x41d0];
static Uint8 g_cpk_frame_buffer[0x52800];
static Sint32 g_cpk_first_movie_frame;

Sint32 g_cpk_file_size __attribute__((section(".b0"))) = 0;
Uint32 g_cpk_overlay_reset_state __attribute__((section(".b0"))) = 0;
Uint32 g_cpk_playback_reset_state __attribute__((section(".b0"))) = 0;
Uint16 g_cpk_line_gap __attribute__((section(".b0"))) = 0;
Uint16 g_cpk_dma_queue_count __attribute__((section(".b0"))) = 0;
Uint32 g_cpk_menu_scroll_x __attribute__((section(".b0"))) = 0;
Uint16 g_cpk_movie_skip_pressed __attribute__((section(".b0"))) = 0;
Uint16 g_cpk_palette_flush_enabled __attribute__((section(".b0"))) = 0;
static Uint32 g_cpk_palette_flush_reserved __attribute__((section(".b0"))) = 0;
Uint8 *g_cpk_bitmap_source __attribute__((section(".b0"))) = 0;
Uint16 g_cpk_text_left __attribute__((section(".b0"))) = 0;
Uint8 g_cpk_peripheral_work[0x18] __attribute__((section(".b1"))) = { 0 };
Uint8 *g_cpk_read_cursor __attribute__((section(".b1"))) = 0;
GfsHandle *g_cpk_preload_file __attribute__((section(".b1"))) = 0;
Uint16 g_cpk_read_active __attribute__((section(".b1"))) = 0;
Uint16 g_cpk_text_top __attribute__((section(".b2"))) = 0;
CpkVdp1Cmd *g_cpk_command_cursor __attribute__((section(".b2"))) = 0;
Sint32 g_cpk_bytes_read __attribute__((section(".b2"))) = 0;
GfsHandle *g_cpk_read_file __attribute__((section(".b2"))) = 0;
Sint16 g_cpk_char_spacing __attribute__((section(".b2"))) = 0;
CpkSclConfig g_cpk_screen_config __attribute__((section(".b3"))) = { 0 };
CpkTaskSlot g_cpk_tasks[8] __attribute__((section(".b4"))) = { 0 };
Uint16 g_cpk_text_x __attribute__((section(".b4"))) = 0;

/* Reset overlay state, scan backup RAM, handle pending movie requests,
 * run the title/attract loop, and write the next overlay ID to 0x06003FFE. */
void cpk_overlay_entry(void)
{
    Uint16 menu_ret;

    menu_ret = CPK_MENU_RESULT_NONE;
    SPR_Initial();
    SPR_InitSlaveSH();
    CSH_InitMode(0);

    g_cpk_vblank_out_flag = 0;
    g_cpk_vblank_in_flag = 0;
    g_aaa_vblank_flag = 0;
    g_cpk_movie_id = CPK_MOVIE_ID_TITLE;
    g_cpk_palette_flush_enabled = 0;
    g_cpk_dma_queue_count = 0;
    g_cpk_movie_skip_pressed = 0;
    g_cpk_menu_scroll_x = 0;
    g_cpk_menu_scroll_y = 0;
    g_cpk_read_active = 0;
    g_cpk_preload_file = 0;
    g_cpk_overlay_reset_state = 0;
    g_cpk_overlay_reset_flags = 0;
    g_cpk_text_font = 0;
    g_cpk_menu_text = 0;
    g_cpk_option_selection = 0;
    g_cpk_button_selection = 0;

    DMA_ScuInit();
    cpk_spr_cmd_init();
    cpk_pal_clear();
    cpk_init_vdp_screen();
    cpk_setup_interrupts();
    cpk_gfs_init();
    cpk_mem_init();
    cpk_task_init();
    cpk_wait_display_frame();

    g_cpk_reset_requested = 0;
loop_init:
    cpk_read_backup_devices(0);
    cpk_apply_system_options();
    if ((g_cpk_backup_flags & 0x0600UL) == 0 && *(SaturnUint32Alias *)g_cpk_work_ram == 0) {
        g_cpk_backup_flags |= 0x0400UL;
        cpk_init_system_save();
    }
    if (cpk_handle_movie_request() != 0) {
        aaa_shutdown_overlay();
        cpk_disable_interrupts();
        g_cpk_work_ram->status = CPK_WORK_STATUS_RETURN_GAME;
        *(SaturnUint16Alias *)BAROQUE_OVERLAY_SEL_ADDR = BAROQUE_OVERLAY_BRQ;
        return;
    }
    if (g_cpk_reset_requested != 0) {
        goto loop_init;
    }

loop_main:
    g_cpk_title_state = CPK_TITLE_STATE_MOVIE;
    g_cpk_title_input_delay = 0;
    g_cpk_reset_requested = 0;
    if (g_cpk_work_ram->status == CPK_WORK_STATUS_MENU || g_cpk_work_ram->status == CPK_WORK_STATUS_BRIGHT_DONE) {
        g_cpk_title_state = CPK_TITLE_STATE_MENU;
        g_cpk_menu_selection = 6;
    } else {
        g_cpk_work_ram->status = CPK_WORK_STATUS_BOOT;
        cpk_show_title_splash();
    }
    switch (g_cpk_title_state) {
    case CPK_TITLE_STATE_MOVIE:
        cpk_play_movie(g_cpk_movie_id);
        cpk_init_vdp_screen();
        switch (g_cpk_movie_id) {
        case CPK_MOVIE_ID_TITLE:
            g_cpk_movie_id = CPK_MOVIE_ID_LOGO;
            break;
        case CPK_MOVIE_ID_LOGO:
            g_cpk_movie_id = CPK_MOVIE_ID_ENDING;
            break;
        case CPK_MOVIE_ID_ENDING:
            g_cpk_movie_id = CPK_MOVIE_ID_TITLE;
            break;
        }
        break;
    case CPK_TITLE_STATE_MENU:
        menu_ret = cpk_run_title_menu();
        cpk_init_vdp_screen();
        if (menu_ret == CPK_MENU_RESULT_SAVE) {
            g_cpk_movie_id = CPK_MOVIE_ID_GAME;
            cpk_play_movie(CPK_MOVIE_ID_GAME);
            g_cpk_movie_id = CPK_MOVIE_ID_TITLE;
        } else if (menu_ret == CPK_MENU_RESULT_EXIT) {
            cpk_write_backup_mask(2);
            g_cpk_title_state = CPK_TITLE_STATE_BACKUP;
        } else if (menu_ret == CPK_MENU_RESULT_LOAD) {
            g_cpk_title_state = CPK_TITLE_STATE_MENU;
        } else {
            g_cpk_title_state = CPK_TITLE_STATE_MOVIE;
        }
        break;
    }
    if (g_cpk_reset_requested != 0) {
        goto loop_main;
    }
    if (g_cpk_title_state == CPK_TITLE_STATE_MOVIE) {
        goto loop_main;
    }

    if (menu_ret != CPK_MENU_RESULT_NONE && (menu_ret == CPK_MENU_RESULT_SAVE || menu_ret == CPK_MENU_RESULT_LOAD)) {
        cpk_resume_backup();
    }
    aaa_shutdown_overlay();
    cpk_disable_interrupts();
    if (g_cpk_title_state == CPK_TITLE_STATE_BACKUP) {
        *(SaturnUint16Alias *)BAROQUE_OVERLAY_SEL_ADDR = BAROQUE_OVERLAY_BRIGHT;
        return;
    }
    if (g_cpk_work_ram->status != CPK_WORK_STATUS_RETURN_GAME) {
        g_cpk_work_ram->status = CPK_WORK_STATUS_ENTER_GAME;
    }
    *(SaturnUint16Alias *)BAROQUE_OVERLAY_SEL_ADDR = BAROQUE_OVERLAY_BRQ;
}

/* 0x0605830C */
void cpk_init_vdp_screen(void)
{
    Uint16 back_color;
    Uint32 vram_info;

    cpk_vram_fill32(VDP2_VRAM_U32, 0x80000000UL, 0x20000UL);
    cpk_spr_vram_init();
    cpk_init_display_state();
    cpk_set_color_ram_mode(CPK_COLOR_RAM_MODE_1);
    cpk_set_display_mode(CPK_DISPLAY_INTERLACE_OFF, CPK_DISPLAY_VERTICAL_224, CPK_DISPLAY_HORIZONTAL_352);
    cpk_init_vdp1_display(&vram_info);
    cpk_set_vdp1_mode(0, 3, 0);
    cpk_set_sprite_control(1, 1, 1);
    cpk_set_erase_window(0, 0, 0, 351, 223);
    cpk_set_frame_interval(CPK_MOVIE_FRAME_INTERVAL_DEFAULT);
    cpk_vdp2_setup_nbg0(1);
    cpk_set_surface_priority(0xFF00UL, 7);
    cpk_set_surface_priority(4, 6);
    cpk_set_cycle_pattern(g_cpk_cycle_pattern);
    back_color = 0;
    cpk_set_back_screen(0x25E7FFFEUL, 1, &back_color);
    cpk_set_color_offset(0, 0x0104, -255, -255, -255);
}

/* 0x06058410 */
void cpk_show_title_splash(void)
{
    g_cpk_menu_scroll_y = 0;
    cpk_vdp2_setup_nbg0(4);
    cpk_set_surface_ratio(0x0104, 0);

    g_cpk_bitmap_source = cpk_gfs_load_lz_file(61);
    cpk_bmp_parse_header(g_cpk_bitmap_source, &g_cpk_bitmap_info);
    g_cpk_image_buffer = cpk_mem_alloc((Uint32)(g_cpk_bitmap_info.width * g_cpk_bitmap_info.height) << 2);
    cpk_bmp_convert_pixels(g_cpk_bitmap_source, g_cpk_image_buffer, &g_cpk_bitmap_info, CPK_BITS_PER_PIXEL_4);
    cpk_vram_blit_2d((const Uint32 *)g_cpk_image_buffer, VDP2_VRAM_U8, g_cpk_bitmap_info.width, g_cpk_bitmap_info.height, CPK_BITS_PER_PIXEL_4);
    cpk_mem_free(&g_cpk_bitmap_source);
    cpk_mem_free(&g_cpk_image_buffer);

    cpk_task_init();
    cpk_run_tasks();
    cpk_vdp2_fade(0, 0x0104, 32);

    g_cpk_title_timer = 600;
    while (--g_cpk_title_timer != 0) {
        if (cpk_wait_vblank() != 0) {
            SYS_EXECDMP_VEC();
        }
        if (g_cpk_pad_pressed & 0x0800U) {
            aaa_play_sfx(0x0000AA8BUL, 0, 0);
            g_cpk_title_state = CPK_TITLE_STATE_MENU;
            break;
        }
    }

    cpk_vdp2_fade(0, 0x0104, -32);
    cpk_set_surface_priority(0x0100, 0);
    cpk_set_surface_priority(0xFF00UL, 0);
}

/* 0x06058588 */
void cpk_show_company_logos(void)
{
    Uint32 offsets[3];
    Uint32 total_off;
    Uint16 i;
    Uint16 wait;

    offsets[0] = 0;
    offsets[1] = 0x3472UL;
    offsets[2] = 0x3265UL;

    g_cpk_menu_scroll_y = 0;
    g_cpk_image_buffer = cpk_gfs_load_file(119);
    total_off = 0;
    for (i = 0; i < 3; i++) {
        total_off += offsets[i];
        cpk_load_lz_bmp_8bpp((Uint8 *)g_cpk_image_buffer + total_off);
        cpk_vdp2_fade(0, 0x0104, 32);
        wait = 59;
        do {
            if (cpk_wait_vblank() != 0) {
                SYS_EXECDMP_VEC();
            }
            wait--;
        } while (wait != 0);
        cpk_vdp2_fade(0, 0x0104, -32);
    }
    cpk_mem_free(&g_cpk_image_buffer);
    cpk_set_surface_priority(0x0100, 0);
    cpk_set_surface_priority(0xFF00UL, 0);
}

/* 0x0605866C */
void cpk_disable_interrupts(void)
{
    Uint32 sr;

    SYS_CHGSCUIM_VEC(0xFFFFFFFFUL, 0x00000008UL);
    SYS_CHGSCUIM_VEC(0xFFFFFFFFUL, 0x0000081BUL);
    SYS_SETSCUINT_VEC(64, NULL);
    SYS_SETSCUINT_VEC(65, NULL);
    SYS_SETSCUINT_VEC(66, NULL);
    SYS_SETSCUINT_VEC(67, NULL);
    SYS_SETSCUINT_VEC(68, NULL);
    SYS_CHGSCUIM_VEC(0xFFFFFFE4UL, 0);

    sr = sh2_get_sr();
    sr &= ~0x000000F0UL;
    sr |= 0x00000FF0UL;
    sh2_set_sr(sr);
}

/* 0x060586E0 */
Uint16 cpk_wait_vblank(void)
{
    cpk_wait_display_frame();
    if (g_cpk_reset_requested != 0) {
        cpk_set_color_offset(0, 4, -255, -255, -255);
        return 1;
    }
    return 0;
}

/* 0x0605871C */
void cpk_setup_interrupts(void)
{
    Uint32 sr;

    SYS_SETSCUINT_VEC(64, cpk_vblank_in_isr);
    SYS_SETSCUINT_VEC(65, cpk_vblank_out_isr);
    SYS_CHGSCUIM_VEC(0xFFFFFFFFUL, 3);
    SCU_IST &= ~3UL;
    while ((SCU_IST & 2UL) == 0) {
    }
    PER_Init(2, 1, 6, g_cpk_peripheral_work, 0);
    SYS_CHGSCUIM_VEC(0xFFFFFFFCUL, 0);
    cpk_set_frame_interval(CPK_MOVIE_FRAME_INTERVAL_DEFAULT);

    sr = sh2_get_sr();
    sr &= ~0x000000F0UL;
    sh2_set_sr(sr);
}

/* 0x060587B0 */
void cpk_vblank_in_isr(void)
{
    Uint32 saved_macl;
    Uint32 saved_mach;
    CpkDmaQueueEntry *ent;

    saved_macl = cpk_get_macl();
    saved_mach = cpk_get_mach();

    CPK_VblIn();
    aaa_audio_tick_sequences();
    cpk_tick_frame_interval();
    cpk_open_surface(CPK_DISPLAY_SURFACE_NBG0);
    cpk_set_scroll(g_cpk_menu_scroll_x, g_cpk_menu_scroll_y, 0);
    cpk_close_surface();

    if (g_cpk_palette_flush_enabled != 0) {
        cpk_pal_flush_vblank();
    }
    if (g_cpk_vblank_phase == 0) {
        aaa_sound_update(0xFFFFUL);
    }
    g_cpk_vblank_phase++;
    if (g_cpk_vblank_phase > 2) {
        g_cpk_vblank_phase = 0;
    }

    ent = g_cpk_dma_queue;
    while (g_cpk_dma_queue_count != 0) {
        switch (ent->type) {
        case CPK_BATCH_LINEAR:
            DMA_ScuCopy((Uint8 *)ent->dst, (const Uint8 *)ent->src, ent->size);
            break;
        case CPK_BATCH_STRIDED:
            while (ent->height != 0) {
                DMA_ScuCopy((Uint8 *)ent->dst, (const Uint8 *)ent->src, ent->width);
                ent->src += ent->width;
                ent->dst += 512;
                ent->height--;
            }
            break;
        }
        ent++;
        g_cpk_dma_queue_count--;
    }

    CDC_GetStatus(&g_cpk_cd_status);
    if (g_cpk_cd_status.status == CDC_STATUS_READ_ERROR) {
        SYS_EXECDMP_VEC();
    }
    g_cpk_vblank_in_flag = 1;

    cpk_set_mach(saved_mach);
    cpk_set_macl(saved_macl);
}

/* 0x06058938 */
void cpk_vblank_out_isr(void)
{
    Uint32 saved_macl;
    Uint32 saved_mach;

    saved_macl = cpk_get_macl();
    saved_mach = cpk_get_mach();

    cpk_pad_read();
    if ((g_cpk_title_work->status & 0x0020U) == 0 && (g_cpk_pad_pressed & 0x0800U)) {
        g_cpk_movie_skip_pressed = 0x0800U;
        if ((g_cpk_pad_held & 0x0700U) == 0x0700U) {
            g_cpk_reset_requested = 1;
        }
    }
    cpk_update_frame_buffer();
    if (g_aaa_vblank_flag != 0) {
        adxs_exec_server();
    }

    cpk_set_mach(saved_mach);
    cpk_set_macl(saved_macl);
}

/* 0x060589D0 */
void cpk_timer0_isr(void)
{
    Uint32 saved_macl;
    Uint32 saved_mach;

    saved_macl = cpk_get_macl();
    saved_mach = cpk_get_mach();
    g_cpk_vblank_out_flag = 1;
    cpk_set_mach(saved_mach);
    cpk_set_macl(saved_macl);
}

/* 0x060589EC */
Uint16 cpk_handle_movie_request(void)
{
    CpkWorkRam *base;
    CpkWorkRam *wram;
    Uint16 ret;

    base = (CpkWorkRam *)BAROQUE_WORK_RAM_ADDR;
    ret = 0;
    wram = g_cpk_work_ram;
    switch ((Sint32)(wram->status & 0x007FU)) {
    case CPK_WORK_STATUS_BOOT:
        if (wram->flags != 0x4000U) {
            wram->flags = 0x4000U;
            cpk_show_company_logos();
        }
        break;
    case CPK_WORK_STATUS_PLAY_OPENING:
        if (g_cpk_backup_flags & 0x40000000UL) {
            ret = 1;
        } else if (wram->movie_req == CPK_MOVIE_REQ_NONE) {
            ret = 1;
        } else {
            wram->save_flags &= 1U;
            g_cpk_movie_id = CPK_MOVIE_ID_END01B;
            cpk_play_movie(CPK_MOVIE_ID_END01B);
            if (g_cpk_reset_requested != 0) {
                return 0;
            }
            ret = 1;
        }
        break;
    case CPK_WORK_STATUS_PLAY_EVENT:
        if (wram->movie_req == CPK_MOVIE_REQ_NONE) {
            ret = 1;
        } else {
            wram->save_flags &= 1U;
            switch (wram->movie_req & 0x02FFUL) {
            case CPK_MOVIE_REQ_END01A:
                g_cpk_movie_id = CPK_MOVIE_ID_END01A;
                break;
            case CPK_MOVIE_REQ_END01B:
                g_cpk_movie_id = CPK_MOVIE_ID_END01B;
                break;
            case CPK_MOVIE_REQ_END02B:
                if ((wram->movie_req & 0x0100UL) == 0) {
                    g_cpk_movie_id = CPK_MOVIE_ID_END02B2;
                } else {
                    g_cpk_movie_id = CPK_MOVIE_ID_END02B1;
                }
                break;
            case CPK_MOVIE_REQ_END03A:
                g_cpk_movie_id = CPK_MOVIE_ID_END03A;
                break;
            case CPK_MOVIE_REQ_END03B:
                g_cpk_movie_id = CPK_MOVIE_ID_END03B;
                break;
            case CPK_MOVIE_REQ_END03A_ALT:
                g_cpk_movie_id = CPK_MOVIE_ID_END03A;
                break;
            case CPK_MOVIE_REQ_END04:
                g_cpk_movie_id = CPK_MOVIE_ID_END04;
                break;
            case CPK_MOVIE_REQ_END04_ALT:
                g_cpk_movie_id = CPK_MOVIE_ID_END04;
                break;
            case CPK_MOVIE_REQ_ENDING:
                g_cpk_movie_id = CPK_MOVIE_ID_END;
                break;
            default:
                g_cpk_movie_id = CPK_MOVIE_ID_END02B1;
                break;
            }
            cpk_play_movie(g_cpk_movie_id);
            if (g_cpk_movie_id == CPK_MOVIE_ID_END04 || g_cpk_movie_id == CPK_MOVIE_ID_END) {
                if (g_cpk_movie_id != CPK_MOVIE_ID_END) {
                    cpk_play_movie(CPK_MOVIE_ID_END);
                }
                cpk_show_logo_bitmaps();
                base->status = CPK_WORK_STATUS_BOOT;
                cpk_read_backup_devices(0);
                cpk_apply_system_options();
                cpk_init_vdp_screen();
                g_cpk_work_ram->flags = 0x4000U;
                cpk_show_company_logos();
                g_cpk_movie_id = CPK_MOVIE_ID_TITLE;
                return 0;
            }
            if ((g_cpk_work_ram->seen_movies & g_cpk_work_ram->movie_req) != 0) {
                g_cpk_movie_id = CPK_MOVIE_ID_MULTILG;
                cpk_play_movie(CPK_MOVIE_ID_MULTILG);
            } else {
                g_cpk_work_ram->seen_movies |= g_cpk_work_ram->movie_req;
            }
            ret = 1;
        }
        break;
    }
    return ret;
}

/* 0x06058C20 */
Uint32 cpk_rand(void)
{
    Uint16 *p;
    Uint16 hi;
    Sint16 lo;
    Uint32 x;

    if (g_cpk_random_seed == 0) {
        g_cpk_random_seed = 0x2A6D365AUL;
    }
    x = g_cpk_random_seed;
    g_cpk_random_seed = (((x << 2) + x) << 3) + x;
    p = (Uint16 *)&g_cpk_random_seed;
    hi = p[0];
    lo = (Sint16)p[1];
    p[0] = (Uint16)lo;
    p[1] = hi;
    p[0] = hi;
    p[1] = (Uint16)lo;
    return g_cpk_random_seed >> 4;
}

void cpk_show_logo_bitmaps(void)
{
    Uint16 delay, skipped;

    g_cpk_menu_scroll_x = g_cpk_menu_scroll_y = 0;
    cpk_pal_clear();
    cpk_vdp2_setup_nbg0(1);
    cpk_vram_fill_rect8(0, 0, 400, 512, 0);
    cpk_spr_vram_init();
    g_cpk_image_buffer = cpk_gfs_load_file(86);
    cpk_load_lz_bmp_8bpp(g_cpk_image_buffer);
    cpk_vdp2_fade(0, 4, 6);
    if (g_cpk_reset_requested) {
        cpk_mem_free(&g_cpk_image_buffer);
        return;
    }
    skipped = 0;
    delay = 1799;
    do {
        if (cpk_wait_vblank())
            goto release;
        if (g_cpk_pad_pressed & 0x800) {
            skipped++;
            break;
        }
    } while (--delay);
    cpk_vdp2_fade(0, 4, -6);
    if (!(g_cpk_reset_requested || skipped)) {
        cpk_load_lz_bmp_8bpp((Uint8 *)g_cpk_image_buffer + 0x3406);
        cpk_vdp2_fade(0, 4, 6);
        if (g_cpk_reset_requested) {
            cpk_mem_free(&g_cpk_image_buffer);
            return;
        }
        do {
            if (cpk_wait_vblank())
                goto release;
        } while (!(g_cpk_pad_pressed & 0x800));
        cpk_vdp2_fade(0, 4, -6);
    }
release:
    cpk_mem_free(&g_cpk_image_buffer);
}

/* Movie archive names, in the order used by the overlay's file table. */
const char g_cpk_movie_demo_file[] = "DEMO.CAK";
const char g_cpk_movie_end_file[] = "END.CAK";
const char g_cpk_movie_end04_file[] = "END04.CAK";
const char g_cpk_movie_end03b_file[] = "END03B.CAK";
const char g_cpk_movie_end03a_file[] = "END03A.CAK";
const char g_cpk_movie_end02b2_file[] = "END02B2.CAK";
const char g_cpk_movie_end02b1_file[] = "END02B1.CAK";
const char g_cpk_movie_end01b_file[] = "END01B.CAK";
const char g_cpk_movie_end01a_file[] = "END01A.CAK";
const char g_cpk_movie_multilg_file[] = "MULTILG.CAK";
const char g_cpk_movie_op01_file[] = "OP01.CAK";
const char g_cpk_movie_title02_file[] = "TITLE02.CAK";
const char g_cpk_movie_title01_file[] = "TITLE01.CAK";

/* 0x06058E48 */
void cpk_err_noop(void *obj, Sint32 err_code)
{
}

/* 0x06058E54 */
void cpk_movie_init_cinepak(void)
{
    Sint32 ch_tbl[2] = { 0, 0 };

    ch_tbl[0] = 14;
    ch_tbl[1] = 15;

    g_aaa_vblank_flag = 1;
    CPK_InitWithPcm();
    CPK_SetPcmWork(SCSP_CPK_PCM_WORK, 7, 2, ch_tbl, g_cpk_pcm_work, 0x9024);
    if (g_aaa_mono_bgm != 0) {
        CPK_SetPcmChannelPan(0, 0);
    } else {
        CPK_SetPcmChannelPan(-128, -128);
    }
    CPK_SetErrFunc(cpk_err_noop, NULL);
    CPK_SetErrFunc(cpk_err_noop, NULL);
}

/* 0x06058EF4 */
CpkHn cpk_movie_open_handle(GfsFile *stm)
{
    CpkCreatePara para;
    CpkHn hn;

    para.work_addr = (struct CpkWork *)g_cpk_movie_work;
    para.work_size = 0x41CC;
    para.buf_addr = VDP1_VRAM_CACHED_PTR;
    para.buf_size = 0x00080000L;
    para.pcm_addr = SCSP_CPK_PCM_BUF;
    para.pcm_size = 0x00010000L;

    hn = CPK_CreateStmMovie(&para, stm);
    if (hn == NULL) {
        return NULL;
    }
    CPK_SetTrModePcm(hn, 0);
    CPK_SetTrMode(hn, 2);
    CPK_SetLoadNum(hn, 10);
    CPK_SetColorDepth(hn, 24);
    CPK_SetDecodeAddr(hn, g_cpk_frame_buffer, 1408);
    CPK_SetStartTriggerSize(hn, 0x00073000L);
    CPK_SetPan(hn, g_cpk_pan_levels[g_cpk_pan_index]);
    SND_SetMasterVolume(12);
    return hn;
}

/* 0x06058FCC */
void cpk_blit_frame_2pass(Uint32 *src, Uint32 *dst, Sint32 w, Sint32 h)
{
    Uint32 *mid;
    Uint32 *end;
    Sint32 row_bytes;

    row_bytes = w * 4;
    mid = src + w * (h >> 1);
    end = src + w * h;

    g_cpk_vblank_out_flag = 0;
    while (g_cpk_vblank_out_flag == 0) {
    }
    g_cpk_vblank_in_flag = 0;

    VDP2_CYCA0_L = 0xEEEEEEEEUL;
    while (src < mid) {
        DMA_ScuCopy(dst, src, row_bytes);
        src += w;
        dst += 512;
    }
    VDP2_CYCA0_L = 0x44444444UL;

    while (g_cpk_vblank_in_flag == 0) {
    }

    VDP2_CYCB0_L = 0xEEEEEEEEUL;
    while (src < end) {
        DMA_ScuCopy(dst, src, row_bytes);
        src += w;
        dst += 512;
    }
    VDP2_CYCB0_L = 0x44444444UL;
}

/* 0x060590A8 */
void cpk_blit_frame_1pass(Uint32 *src, Uint32 *dst, Sint32 w, Sint32 h)
{
    Uint32 *mid;
    Uint32 *end;
    Sint32 row_bytes;

    row_bytes = w * 4;
    mid = src + w * (h >> 1);
    end = src + w * h;

    g_cpk_vblank_out_flag = 0;
    while (g_cpk_vblank_out_flag == 0) {
    }
    g_cpk_vblank_in_flag = 0;

    VDP2_CYCA0_L = 0xEEEEEEEEUL;
    while (src < mid) {
        DMA_ScuCopy(dst, src, row_bytes);
        src += w;
        dst += 512;
    }
    VDP2_CYCA0_L = 0x44444444UL;

    VDP2_CYCB0_L = 0xEEEEEEEEUL;
    while (src < end) {
        DMA_ScuCopy(dst, src, row_bytes);
        src += w;
        dst += 512;
    }
    VDP2_CYCB0_L = 0x44444444UL;
}

/* 0x0605917C */
void cpk_blit_movie_frame(Uint32 *src, Uint32 *dst, Sint32 w, Sint32 h)
{
    if (w * h <= 0xA200) {
        cpk_blit_frame_1pass(src, dst, w, h);
    } else {
        cpk_blit_frame_2pass(src, dst, w, h);
    }
}

/* 0x060591AC */
void cpk_play_movie(Uint16 movie_id)
{
    GfsFile *stm;
    CpkHn hn;

    stm = NULL;
    hn = NULL;
    g_cpk_vblank_out_flag = 0;
    g_cpk_vblank_in_flag = 0;
    cpk_vram_fill32(VDP2_VRAM_U32, 0x80000000UL, 0x20000UL);
    cpk_set_surface_priority(4, 0);
    cpk_set_surface_priority(0x0100, 0);
    cpk_spr_vram_init();
    cpk_set_color_ram_mode(CPK_COLOR_RAM_MODE_1);
    cpk_set_display_mode(CPK_DISPLAY_INTERLACE_OFF, CPK_DISPLAY_VERTICAL_224, CPK_DISPLAY_HORIZONTAL_352);
    cpk_set_window(CPK_DISPLAY_WINDOW_A, 0, CPK_DISPLAY_SURFACE_NBG0, 3, 2, 2, 349, 221);
    cpk_vdp2_setup_nbg0(4);
    cpk_set_surface_priority(4, 6);
    cpk_set_surface_priority(0x0100, 0);
    cpk_set_surface_priority(0xFF00UL, 0);
    cpk_set_cycle_pattern(g_cpk_cycle_pattern);
    g_cpk_back_color = 0;
    cpk_set_back_screen(0x25E7FFFEUL, 1, &g_cpk_back_color);

    INT_ChgMsk(0xFFFFFFFFUL, 0x00000008UL);
    INT_ChgMsk(0xFFFFFFFFUL, 0x00000010UL);
    SYS_SETSCUINT_VEC(67, cpk_timer0_isr);
    SCU_T0C = 114;
    SCU_T1MD = 0x0101UL;
    cpk_wait_vblank();
    cpk_movie_init_cinepak();
    cpk_gfs_noop();
    INT_ChgMsk(0xFFFFFFF7UL, 0);

    g_cpk_first_movie_frame = 1;
    g_cpk_movie_skip_pressed = 0;

    for (;;) {
        if (g_cpk_first_movie_frame != 0) {
            cpk_vram_fill32(VDP2_VRAM_U32, 0x80000000UL, 0x20000UL);
            g_cpk_movie_name = g_cpk_movie_names[movie_id];
            stm = cpk_gfs_open_name(g_cpk_movie_name);
            if (stm == NULL) {
                continue;
            }
            hn = cpk_movie_open_handle(stm);
            g_cpk_playback_reset_state = 0;
            g_cpk_playback_reset_aux = 0;
            g_cpk_movie_destination = 0x25E08000UL;
            g_cpk_menu_scroll_x = 0;
            g_cpk_menu_scroll_y = 0x00100000UL;
            cpk_wait_vblank();
            CPK_Start(hn);
            g_cpk_first_movie_frame = 0;
            cpk_set_color_offset(0, 4, 0, 0, 0);
        }
        CPK_Task(hn);
        if (CPK_IsDispTime(hn) == TRUE) {
            cpk_blit_movie_frame((Uint32 *)g_cpk_frame_buffer, (Uint32 *)g_cpk_movie_destination, 352, 224);
            CPK_CompleteDisp(hn);
        }
        if (CPK_GetPlayStatus(hn) == CPK_STAT_PLAY_END || g_cpk_movie_skip_pressed != 0 || g_cpk_reset_requested != 0) {
            g_aaa_vblank_flag = 0;
            cpk_wait_vblank();
            CPK_DestroyStmMovie(hn);
            cpk_gfs_close(stm);
            g_cpk_first_movie_frame = 1;
            break;
        }
    }

    cpk_vdp2_fade(0, 4, -32);
    cpk_set_window(CPK_DISPLAY_WINDOW_A, 0, CPK_DISPLAY_SURFACE_NBG0, 3, 0, 0, 351, 255);
    INT_ChgMsk(0xFFFFFFFFUL, 0x00000008UL);
    INT_ChgMsk(0xFFFFFFFFUL, 0x00000010UL);
    SYS_SETSCUINT_VEC(67, NULL);
    CPK_Finish();
    CSH_Init();
    SND_SetMasterVolume(15);
    cpk_pal_clear();
}

/* 0x060594C0 */
void cpk_task_init(void)
{
    Uint16 i;
    Uint16 j;
    CpkTaskSlot *slot;

    slot = g_cpk_tasks;
    for (i = 0; i < 8; i++) {
        slot->fn = NULL;
        slot->quad_pts = NULL;
        slot->spr.ctrl = 0;
        slot->state = 0;
        slot->v_28 = 0;
        slot->v_2c = 0;
        slot->v_30 = 0;
        slot->v_34 = 0;
        slot->v_38 = 0;
        slot->v_3c = 0;
        for (j = 0; j < 8; j++) {
            slot->work.words[j] = 0;
        }
        slot++;
    }
}

void cpk_run_tasks(void)
{
    CpkTaskSlot *task;

    cpk_rand();
    cpk_spr_cmd_begin();
    g_cpk_task_index = 0;
    task = g_cpk_tasks;
    for (; g_cpk_task_index < 8; g_cpk_task_index++) {
        g_cpk_task_callback = task->fn;
        if (g_cpk_task_callback)
            g_cpk_task_callback(task);
        task++;
    }
    cpk_spr_cmd_flush();
}

/* 0x06059594: blink the prompt, then cycle the three menu choices. */
void cpk_title_input_task(CpkTaskSlot *task)
{
    Uint16 held;
    Uint8 *blink, *up_delay, *down_delay;

    if (!(task->state & 1)) {
        task->state = 1;
        task->v_28 = TO_FIXED(176);
        task->v_2c = TO_FIXED(190);
        task->spr.char_id = 0;
        task->spr.pmod = 192;
        task->spr.colr = 0;
        task->spr.scale = 100;
        task->spr.flags = 0;
        task->work.bytes[0] = 0;
        task->work.bytes[1] = 0;
        task->work.bytes[2] = 30;
        task->work.bytes[3] = 0;
    }

    if (!(task->state & 2)) {
        blink = &task->work.bytes[3];
        if (!--task->work.bytes[2]) {
            task->work.bytes[2] = 30;
            *blink ^= 1;
        }
        if (g_cpk_pad_pressed & 0x800) {
            task->state |= 2;
            g_cpk_title_input_delay = 384;
        }
    } else {
        g_cpk_title_timer = 600;
        held = 0;
        if (g_cpk_pad_held & 0x1000) {
            held++;
            up_delay = &task->work.bytes[1];
            if (*up_delay)
                (*up_delay)--;
            else {
                if (task->work.bytes[0])
                    task->work.bytes[0]--;
                else
                    task->work.bytes[0] = 2;
                *up_delay = 12;
            }
        }
        if (g_cpk_pad_held & 0x2000) {
            held++;
            down_delay = &task->work.bytes[1];
            if (*down_delay)
                (*down_delay)--;
            else {
                if (task->work.bytes[0] != 2)
                    task->work.bytes[0] = task->work.bytes[0] + 1;
                else
                    task->work.bytes[0] = 0;
                *down_delay = 12;
            }
        }
        if (!held)
            task->work.bytes[1] = 0;
        if (g_cpk_pad_held == 0xf00)
            g_cpk_title_input_delay = 192;
        else if (g_cpk_pad_pressed & 0x100) {
            task->state &= 0xfffe;
            task->work.bytes[2] = 30;
            task->work.bytes[3] = 0;
        } else if (g_cpk_pad_pressed & 0x800)
            g_cpk_title_input_delay = 384;
        task->spr.char_id = task->work.bytes[0] + 1;
    }
}

/* 0x06059758 */
void cpk_pad_read(void)
{
    union {
        CpkPerPort *cpk;
        PerRecord *raw;
    } per;
    union {
        Uint8 *bytes;
        PerPortInfo *raw;
    } sys;

    PER_GetData(&per.raw, &sys.raw);
    if (sys.bytes[1] != 0) {
        if (per.cpk->id == CPK_PAD_ID_DIGITAL) {
            g_cpk_pad_sample = (Uint16)(~per.cpk->buttons);
            g_cpk_pad_pressed = g_cpk_pad_held;
            g_cpk_pad_held = (Uint16)(~per.cpk->buttons);
            g_cpk_pad_pressed = (Uint16)((g_cpk_pad_pressed ^ g_cpk_pad_held) & g_cpk_pad_held);
            return;
        } else if (per.cpk->id == CPK_PAD_ID_ANALOG) {
            if (per.cpk->size == 6) {
                g_cpk_pad_sample = (Uint16)((~per.cpk->buttons) & 0x0FF8U);
                if (per.cpk->axis_x < 64) {
                    g_cpk_pad_sample |= 0x4000U;
                }
                if (per.cpk->axis_x > 192) {
                    g_cpk_pad_sample |= 0x8000U;
                }
                if (per.cpk->axis_y < 64) {
                    g_cpk_pad_sample |= 0x1000U;
                }
                if (per.cpk->axis_y > 192) {
                    g_cpk_pad_sample |= 0x2000U;
                }
                g_cpk_pad_pressed = g_cpk_pad_held;
                g_cpk_pad_held = g_cpk_pad_sample;
                g_cpk_pad_pressed = (Uint16)((g_cpk_pad_pressed ^ g_cpk_pad_held) & g_cpk_pad_held);
                return;
            }
        }
    }
    g_cpk_pad_sample = g_cpk_pad_pressed = g_cpk_pad_held =
        g_cpk_pad_aux_first = g_cpk_pad_aux_second =
        (g_cpk_pad_pressed = 0, 0);
}

#include "movie_data.inc"
