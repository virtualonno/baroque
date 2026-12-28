#include "baroque/brq_fade.h"

/* 0x06059e8c */
void brq_fade_in_step(void)
{
    g_brq_overlay_state.state.level += 16;
    if (g_brq_overlay_state.state.level != 0) {
        SCL_SetColOffsetA(g_brq_overlay_state.state.level, g_brq_overlay_state.state.level, g_brq_overlay_state.state.level);
    } else {
        g_brq_overlay_state.update = NULL;
        SCL_DisableColOffset(0x4f);
    }
}

/* 0x06059ecc */
void brq_start_fade_out(void)
{
    g_brq_overlay_state.update = brq_fade_out_step;
    g_brq_overlay_state.state.level = 0;
    SCL_SetColOffsetA(0, 0, 0);
    SCL_SetColOffset(0x4f, 0);
}

/* 0x06059f08 */
void brq_fade_out_step(void)
{
    g_brq_overlay_state.state.level -= 16;
    if ((g_brq_overlay_state.state.level & 0xff) != 0) {
        SCL_SetColOffsetA(g_brq_overlay_state.state.level, g_brq_overlay_state.state.level, g_brq_overlay_state.state.level);
    } else {
        g_brq_overlay_state.update = NULL;
        BRQ_PLAYER->flags |= 0x4000;
        SCL_SetFrameInterval();
        SCL_DisableColOffset(0x4f);
    }
}
