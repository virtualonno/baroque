#include "baroque/brq_internal.h"
#include "baroque/brq_fade.h"

/* 06059c2c */
void brq_setup_game_planes(void)
{
    SclConfig cfg;
    Uint16 i;

    text_init();
    brq_init_hud();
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
    cfg.dispenbl = 1;
    for (i = 0; i < 4; i++)
        cfg.plate_addr[i] = 0x25e48000;
    SCL_SetConfig(4, &cfg);
    SCL_SetReduction(3, 0);
    SCL_SetWindowScale(3, FIXED_ONE, FIXED_ONE);
    SCL_SetPosition(5, 0, 0);
    SCL_SetPriority(1, 7);
    SCL_SetPriority(4, 6);
    SCL_DisableColMix(15);
    SCL_DisableColOffset(79);
    SCL_DisableWindow(0x800f, 1);
    if (!g_brq_stage_key) {
        SCL_Open();
        g_scl_vdp2_regs.cyca0l = 0x5577;
        g_scl_vdp2_regs.cyca0u = 0x46ff;
        g_scl_vdp2_regs.cyca1l = 0xffff;
        g_scl_vdp2_regs.cyca1u = 0xffff;
        g_scl_vdp2_regs.cycb0l = 0x213;
        g_scl_vdp2_regs.cycb0u = 0xffff;
        g_scl_vdp2_regs.cycb1l = 0xffff;
        g_scl_vdp2_regs.cycb1u = 0xffff;
        SCL_Close();
    } else {
        SCL_SetCycleTable();
    }
}

/* 06059db4 */
void brq_show_first_frame(void)
{
    SPR_2OpenCommand();
    SPR_2SysClip(255, 351, 223);
    SPR_2UserClip(254, 0, 0, 351, 223);
    SPR_2LocalCoord(253, 176, 112);
    brq_dispatch_frame();
    brq_update_visible_tiles((Vec3Fx *)&g_brq_player_object->x, &g_brq_player_object->angles);
    aaa_end_3d_frame();
    SPR_2CloseCommand();
    PER_WaitVblank();
    SCL_DisplayFrame();
    g_brq_overlay_state.update = brq_fade_in_step;
    g_brq_overlay_state.state.level = 0xff00;
    SCL_SetColOffsetA(0xff00, 0xff00, 0xff00);
    SCL_SetColOffset(79, 0);
}
