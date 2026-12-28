#include "baroque/brq_vram.h"
#include "baroque/brq_internal.h"
#include "baroque/brq_hud.h"
#include "baroque/sys.h"
#include "baroque/audio.h"

/* 0605979c */
void brq_run_game_loop(void)
{
    Uint16 *tiles;

    if (!(g_brq_stage_key & 0xff00))
        SPR_2SetTvMode(0, 0, 0, 351, 223);
    else
        SPR_2SetTvMode(0x8000, 0, 0, 351, 223);
    if ((BRQ_PLAYER->floor & 0xff00) == 0x100 && (BRQ_PLAYER->progress_flags & 0x40000))
        aaa_set_fog_depth(640 * FIXED_ONE, 128);
    else
        aaa_set_fog_depth(640 * FIXED_ONE, 3);
    PER_IntInit(0x8003);
    do {
        brq_poll_pads();
        SPR_2OpenCommand();
        SPR_2SysClip(255, 351, 223);
        SPR_2UserClip(254, 0, 0, 351, 223);
        SPR_2LocalCoord(253, 176, 112);
        brq_dispatch_frame();
        brq_tick_text();
        brq_update_palettes();
        brq_update_visible_tiles((Vec3Fx *)&g_brq_player_object->x, &g_brq_player_object->angles);
        while (DMA_CpuResult1() == 2) {}
        aaa_end_3d_frame();
        SPR_2CloseCommand();
        brq_sync_frame();
        if (g_brq_pads[0].trigger & 0x800) {
            aaa_audio_duck_bgm();
            tiles = BRQ_LWRAM_HUD_MAP_AT_U16(0x86UL);
            *tiles++ = 0x24d0;
            *tiles++ = 0x24d1;
            *tiles++ = 0x24e0;
            *tiles++ = 0x24e1;
            *tiles++ = 0x24f0;
            brq_flush_hud();
            do {
                brq_poll_pads();
                brq_sync_frame();
            } while (!(g_brq_pads[0].trigger & 0x800));
            aaa_audio_restore_bgm();
            tiles = BRQ_LWRAM_HUD_MAP_AT_U16(0x86UL);
            *tiles++ = 0;
            *tiles++ = 0;
            *tiles++ = 0;
            *tiles++ = 0;
            *tiles++ = 0;
            brq_flush_hud();
            brq_sync_frame();
        }
        if (g_brq_objects->flags & 0x1000) {
            g_brq_event_pc = NULL;
            g_brq_event_suspended = 1;
        }
        while (g_brq_overlay_state.update || g_brq_event_pc) {
            if (BRQ_PLAYER->flags & 0x8000)
                break;
            brq_poll_pads();
            brq_event_script_update();
            if (g_brq_overlay_state.update)
                g_brq_overlay_state.update();
            brq_sync_frame();
        }
        g_brq_game_frame_count++;
        if (g_brq_impact_cooldown)
            g_brq_impact_cooldown--;
    } while (!(BRQ_PLAYER->flags & 0xc000));
}
