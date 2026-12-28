#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/bright.h"
#include "baroque/brq_hud.h"
#include "baroque/audio.h"

/* 0607790c */
void brq_restore_item_display(void)
{
    aaa_audio_restore_bgm();
    SCL_DisableColMix(4);
    brq_setup_game_planes();
    BRQ_PLAYER->flags &= ~0x20UL;
}

/* 06077944 */
void brq_suspend_item_overlay(void)
{
    SCL_DisableDisplay(5);
    g_brq_overlay_state.update = brq_idle_item_overlay;
    g_brq_event_yield = 1;
}

/* 06077974 */
void brq_clear_item_action_byte(void)
{
    *(Uint8 *)&g_brq_item_cycle_delay = 0;
}
