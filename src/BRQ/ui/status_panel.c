#include "baroque/brq_internal.h"
#include "baroque/sys.h"
#include "baroque/brq_hud.h"
#include "baroque/brq_items.h"

/* 060749a4 */
void brq_tick_vitals(void)
{
    Uint16 recover, rate;

    if (g_brq_objects[0].flags & 0x1000) {
        return;
    }
    if (g_brq_floor_start_timer) {
        return;
    }
    g_brq_recovery_accumulator += BRQ_PLAYER->recovery_rate;
    if (g_brq_recovery_accumulator >= 64) {
        g_brq_recovery_accumulator -= 64;
        recover = 1;
    } else {
        recover = 0;
    }
    if (BRQ_PLAYER->accessory == 13) {
        if (recover) {
            brq_gain_vitality(1);
        }
    } else if (BRQ_PLAYER->vitality) {
        rate = 256;
        if (BRQ_PLAYER->armor == 12) {
            rate += rate >> 1;
        }
        if (BRQ_PLAYER->accessory == 1) {
            rate -= rate >> 2;
        }
        if (BRQ_PLAYER->condition == 2) {
            rate >>= 1;
        }
        if ((Sint16)rate < 0) {
            rate = 0;
        }
        g_brq_vitality_accumulator += rate;
        if ((Sint16)g_brq_vitality_accumulator >= 768) {
            g_brq_vitality_accumulator -= 768;
            brq_lose_vitality(1);
            brq_warn_low_vitality();
        }
    }
    if (BRQ_PLAYER->vitality) {
        if (recover && !(g_brq_objects[0].flags & 0x4000000)) {
            brq_gain_hp(1);
        }
    } else {
        g_brq_starvation_accumulator += 256;
        if (g_brq_starvation_accumulator >= 512) {
            g_brq_starvation_accumulator -= 512;
            brq_lose_hp(1);
            if (!BRQ_PLAYER->hp) {
                g_brq_objects[0].flags |= 0x1000;
                brq_finish_knockback(g_brq_objects);
            }
        }
    }
}

/* 06074b2c */
void brq_warn_low_vitality(void)
{
    if (!BRQ_PLAYER->vitality) {
        brq_draw_message(g_brq_msg_no_vitality, 0, 0);
    } else if (BRQ_PLAYER->vitality <= 33) {
        if (!(BRQ_PLAYER->flags & 0x10000)) {
            BRQ_PLAYER->flags |= 0x10000;
            brq_draw_message(g_brq_msg_low_vitality, 0, 0);
        }
    } else {
        BRQ_PLAYER->flags &= ~0x10000;
    }
}
