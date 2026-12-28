#include "baroque/brq_vram.h"
#include "baroque/brq_internal.h"
#include "baroque/brq_movie.h"
#include "baroque/brq_fade.h"

Uint16 g_brq_movie_waiting __attribute__((section(".b0"))) = 0;
Uint16 g_brq_movie_done __attribute__((section(".b0"))) = 0;
Uint16 g_brq_movie_wait_flag __attribute__((section(".b0"))) = 0;
Uint16 g_brq_movie_script_yield __attribute__((section(".b0"))) = 0;
Uint32 *g_brq_movie_script_pc __attribute__((section(".b0"))) = 0;
Uint8 *g_brq_sequence_destination __attribute__((section(".b1"))) = 0;
Uint8 g_brq_movie_file_open __attribute__((section(".b1"))) = 0;
Uint16 g_brq_movie_delay __attribute__((section(".b1"))) = 0;
void (*g_brq_sequence_callback)(void) __attribute__((section(".b1"))) = 0;
Uint16 g_brq_sequence_started __attribute__((section(".b1"))) = 0;
Uint16 g_brq_initial_sequence __attribute__((section(".b1"))) = 0;
GfsHandle *g_brq_movie_file __attribute__((section(".b1"))) = 0;
LoadListEntry *g_brq_sequence_cursor __attribute__((section(".b1"))) = 0;
void (*g_brq_movie_wait_callback)(void) __attribute__((section(".b1"))) = 0;
Sint16 g_brq_movie_fade_offset __attribute__((section(".b1"))) = 0;
Sint32 g_brq_sequence_bytes_read __attribute__((section(".b1"))) = 0;
Uint32 g_brq_selected_sequence __attribute__((section(".b1"))) = 0;
Sint32 g_brq_sequence_file_size __attribute__((section(".b1"))) = 0;
Uint16 g_brq_movie_choice __attribute__((section(".b1"))) = 0;
Uint16 g_brq_sequence_phase __attribute__((section(".b1"))) = 0;

/* 0x0605a2bc */
void brq_movie_noop(void)
{
}

/* 0605a2c8 */
Uint16 brq_run_movie_sequence(void)
{
    g_brq_movie_done = 0;
    g_brq_movie_choice = BRQ_MOVIE_CHOICE_TOP;
    g_brq_movie_file_open = 0;
    g_brq_sequence_phase = BRQ_SEQUENCE_PHASE_OPEN;
    g_brq_sequence_started = 0;
    g_brq_movie_waiting = 0;
    g_brq_movie_wait_callback = g_brq_sequence_callback = NULL;

    if (g_brq_initial_sequence) {
        if (g_brq_floor_state == 0x40)
            g_brq_movie_script_pc = g_brq_movie_intro_choice_script;
        else
            g_brq_movie_script_pc = g_brq_movie_intro_script;
    } else {
        g_brq_movie_script_pc = g_brq_movie_choice_script;
    }

    g_brq_overlay_state.update = brq_movie_noop;
    PER_IntInit(0x8003);
    while (!g_brq_movie_done) {
        PER_WaitVblank();
        aaa_sound_update(0xffff);
        brq_poll_movie_pad();
        brq_script_update();
        brq_run_pre_callback();
        brq_run_post_callback();
        if ((g_brq_pads[0].held & 0x700) == 0x700 && (g_brq_pads[0].trigger & 0x800)) {
            g_brq_movie_done = 1;
            g_brq_movie_choice = BRQ_MOVIE_CHOICE_BOTTOM;
            BRQ_PLAYER->flags |= 0x8000;
            SCL_SetFrameInterval();
            PER_WaitVblank();
            if (g_brq_movie_file_open)
                GFS_Close(g_brq_movie_file);
        }
    }

    g_brq_initial_sequence = 0;
    CSH_Init();
    INT_SetScuFunc(brq_vblank_in, 0, 2);
    if (!g_brq_movie_choice && !(BRQ_PLAYER->flags & 0x8000))
        brq_init_fixture_sprites();
    g_brq_overlay_state.update = NULL;
    return g_brq_movie_choice;
}

/* 0x0605a498 */
void brq_run_post_callback(void)
{
    if (g_brq_movie_wait_callback != NULL) {
        g_brq_movie_wait_callback();
    }
}

/* 0x0605a4b8 */
void brq_run_pre_callback(void)
{
    if (g_brq_sequence_callback != NULL) {
        g_brq_sequence_callback();
    }
}

/* 0605a4d8 */
void brq_setup_movie_plane(void)
{
    SclConfig cfg;
    Uint16 i;

    SCL_DisableDisplay(15);
    text_init();
    SCL_SetColRam(16, BRQ_LWRAM_MOVIE_PAL_PTR, 16, 1);
    SCL_SetBack(0, 0);
    SCL_InitConfigTb(&cfg);
    cfg.dispenbl = 1;
    cfg.platesize = 0;
    cfg.bmpsize = 1;
    cfg.coltype = 1;
    cfg.datatype = 0;
    for (i = 0; i < 4; i++)
        cfg.plate_addr[i] = 0x25e40000;
    SCL_SetConfig(1, &cfg);
    SCL_SetPosition(1, 0, 0);
    SCL_SetPriority(1, 7);
    SCL_DisableColMix(15);
    SCL_DisableColOffset(15);
    SCL_DisableWindow(0x800f, 1);
    SCL_SetCycleTable();
    SPR_2OpenCommand();
    SPR_2CloseCommand();
    PER_WaitVblank();
    SCL_SetColOffsetA(0xff00, 0xff00, 0xff00);
    SCL_SetColOffset(65, 0);
    brq_refresh_equipment();
    brq_draw_movie_stats();
    g_brq_movie_fade_offset = -256;
}

/* 0x0605a61c */
void brq_poll_movie_pad(void)
{
    PerRecord *raw;

    raw = PER_GetRawPad(g_aaa_pad_work, 0);
    PER_DecodePad(raw, &g_brq_pads[0]);
    if (g_brq_pads[0].pad_id == BRQ_PAD_ID_DIGITAL || g_brq_pads[0].pad_id == BRQ_PAD_ID_ANALOG) {
        if (g_brq_pads[0].pad_id == BRQ_PAD_ID_ANALOG) {
            g_brq_pads[0].held = (g_brq_pads[0].analog_dir_held << 12) |
                                 (g_brq_pads[0].held & 0x0fff);
            g_brq_pads[0].trigger = (g_brq_pads[0].analog_dir_trig << 12) |
                                    (g_brq_pads[0].trigger & 0x0fff);
            g_brq_pads[0].release = (g_brq_pads[0].analog_dir_rel << 12) |
                                    (g_brq_pads[0].release & 0x0fff);
        }
    } else {
        g_brq_pads[0].held =
        g_brq_pads[0].trigger =
        g_brq_pads[0].release = 0;
    }
}
