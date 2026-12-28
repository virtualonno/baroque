#include "baroque/brq_input.h"

/* 0x06059b98 */
void brq_sync_frame(void)
{
    aaa_audio_tick_heartbeat(g_brq_stage_key);
    aaa_audio_update_pcm_channels();
    aaa_sound_update(g_brq_stage_key);
    while (DMA_CpuAllResult() == 2) {
    }
    PER_WaitVblank();
    if ((g_brq_pads[0].held & 0x0700) == 0x0700 && (g_brq_pads[0].trigger & 0x0800)) {
        BRQ_PLAYER->flags |= 0x8000;
        SCL_SetFrameInterval();
        PER_WaitVblank();
    }
}
