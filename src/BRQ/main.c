#include "baroque/brq_save.h"
#include "baroque/brq_vram.h"
#include "baroque/brq_hud.h"
#include "baroque/brq_render.h"
#include "baroque/brq_input.h"
#include "baroque/brq_movie.h"
#include "baroque/audio.h"

PadState g_brq_pads[2] __attribute__((section(".b0"))) = { 0 };
Uint16 g_brq_floor_state __attribute__((section(".b0"))) = 0;
Uint16 g_brq_floor_result __attribute__((section(".b0"))) = 0;
BrqObject *g_brq_player_object __attribute__((section(".b0"))) = 0;
Uint16 g_brq_floor_music __attribute__((section(".b0"))) = 0;
BrqFixtureSet *g_brq_fixtures __attribute__((section(".b0"))) = 0;
Uint16 g_brq_game_frame_count __attribute__((section(".b0"))) = 0;

void brq_main(void)
{
    Uint16 music, mode;
    void *work;

    /* Initialize VDP1/VDP2, dual-SH2 renderer, audio/peripheral drivers, and 352x224 projection. */
    SPR_Initial();
    DMA_ScuInit();
    INT_InitScu();
    SCL_Vdp2Init();
    SCL_SetDisplayMode(BRQ_DISPLAY_NON_INTERLACE, BRQ_DISPLAY_224_LINES, BRQ_DISPLAY_352_PIXELS);
    SPR_Initial();
    SPR_InitSlaveSH();
    SPR_2Initial();
    aaa_init_3d_system();
    aaa_set_sound_work(g_brq_objects);
    aaa_set_sound_work_aux1(BRQ_PLAYER);
    aaa_set_sound_work_aux2(&g_brq_overlay_state);
    aaa_system_boot_audio();
    PER_InitPeripherals();
    aaa_audio_reset_all();
    SCL_SetColRamMode(0);
    SPR_2SetTvMode(0, 0, 0, 351, 223);
    brq_seed_rng_from_rtc();
    brq_load_player_state();
    aaa_set_screen_center(176, 112);
    aaa_set_clip_x(-176, 175);
    aaa_set_clip_y(-112, 111);
    aaa_set_proj_scale_y(-0x60000, 0x60000);
    if (BRQ_SAVE->options.wide_screen)
        aaa_set_proj_scale_x(-0xbb851, 0xbb851);
    else
        aaa_set_proj_scale_x(-0x8ca3d, 0x8ca3d);
    aaa_set_camera_offset(0, 0, -0x130d73);
    aaa_set_shading_mode(0);
    aaa_set_z_range(0, 0x2800000);
    aaa_set_fog_depth(0x2800000, 3);
    work = BRQ_SAVE;
    aaa_set_brightness_curve(((BrqSaveWork *)work)->data.brightness,
                             ((BrqSaveWork *)work)->data.brightness,
                             ((BrqSaveWork *)work)->data.brightness, 0x12666, 0, 76, 0x800000);
    BRQ_PLAYER->flags &= 0xfff00000;
    g_brq_equipment_effect_flags = 0;
    g_brq_floor_result = 0x400;
    g_brq_initial_sequence = 1;
    g_brq_floor_music = 0;
    g_brq_fixtures = BRQ_FIXTURE_ARENA_PTR;
    /* Per-floor loop: load stage assets, switch BGM on track changes, run floor loop until exit mask 0x300. */
    do {
        g_brq_selected_sequence = brq_select_work_data();
        if ((BRQ_PLAYER->floor & 0xff00) == 0x200) {
            if (BRQ_PLAYER->floor == 0x201) {
                if (brq_run_movie_sequence() != 0)
                    break;
                aaa_audio_enter_stage(BRQ_PLAYER->floor);
                g_aaa_vblank_flag = 1;
            }
            music = 0x31cd;
        } else {
            if (brq_run_movie_sequence() != 0)
                break;
            aaa_audio_enter_stage(BRQ_PLAYER->floor);
            g_aaa_vblank_flag = 1;
            music = 0;
            switch (BRQ_PLAYER->floor & 0xff00) {
            case BRQ_STAGE_SURFACE:
                music = 0x28cd;
                break;
            case BRQ_STAGE_TOWER:
                if (BRQ_PLAYER->progress_flags & 0x40000)
                    music = g_brq_floor_sounds[22];
                else if (BRQ_PLAYER->progress_flags & 0x20000)
                    music = g_brq_floor_sounds[21];
                else {
                    music = g_brq_floor_sounds[BRQ_PLAYER->floor & 255];
                    if (BRQ_PLAYER->floor == 0x102 && BRQ_PLAYER->run_count)
                        music = 0x2ccd;
                }
                break;
            case BRQ_STAGE_RETURN:
                break;
            }
        }
        if (g_brq_floor_music != music) {
            mode = g_brq_floor_music ? 4 : 0;
            g_brq_floor_music = music;
            aaa_play_sfx(g_brq_floor_music, mode, NULL);
        }
        /* Preserve floor RNG seed when re-entering the same floor (bit 29); otherwise snapshot current seed. */
        if (BRQ_PLAYER->flags & 0x20000000) {
            BRQ_PLAYER->flags &= ~0x20000000;
            brq_rng_set_seed(BRQ_PLAYER->floor_seed);
        } else {
            BRQ_PLAYER->floor_seed = brq_rng_get_seed();
        }
        brq_setup_floor();
        brq_run_game_loop();
        g_brq_floor_result = brq_floor_result();
        BRQ_PLAYER->flags &= 0xffff0000;
        g_brq_fixtures = BRQ_FIXTURE_ARENA_PTR;
    } while (!(g_brq_floor_result & 0x300));
    /* Hand off to the movie/title overlay; result bit 9 encodes an ending code and flushes backup RAM. */
    aaa_play_sfx(0, 0, NULL);
    g_aaa_vblank_flag = 0;
    aaa_audio_vblank_irq();
    BAROQUE_OVERLAY_SEL = BAROQUE_OVERLAY_CPK;
    if (g_brq_floor_result & 0x200) {
        work = BRQ_SAVE;
        ((BrqSaveWork *)work)->system.status = 32;
        if ((g_brq_floor_result & 255) == 255) {
            ((BrqSaveWork *)work)->system.exit_result = 0x200;
        } else {
            ((BrqSaveWork *)work)->system.exit_result = g_brq_floor_result & 255;
            if (g_brq_floor_result & 4)
                ((BrqSaveWork *)work)->system.exit_result |= BRQ_PLAYER->progress_flags & 0x100;
        }
        if (g_brq_floor_state != 0x200) {
            g_aaa_per_enabled = 0;
            work = BRQ_PLAYER;
            brq_save_options(work);
            brq_reset_save_records(work);
            brq_save_player(work);
        }
    }
    SPR_Initial();
    SPR_InitSlaveSH();
}
