#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/audio.h"

void brq_tick_actor_status(BrqObject *object)
{
    Uint16 step, expired;
    BrqObjectStats *stats;
    BrqEntityRecord *effect;

    if (!brq_object_has_shape(object))
        return;
    /* Slot 0 is the player: status timers drain twice as fast under condition 22. */
    if (object == g_brq_objects) {
        step = 1;
        if (BRQ_PLAYER->condition == 22)
            step = 2;
        if (object->flags & 0x01000000) {
            BRQ_PLAYER->status_time[0] -= step;
            if ((Sint16)BRQ_PLAYER->status_time[0] <= 0) {
                BRQ_PLAYER->status_time[0] = 0;
                brq_clear_status(object, 0x01000000);
            }
        }
        if (object->flags & 0x02000000) {
            BRQ_PLAYER->status_time[1] -= step;
            if ((Sint16)BRQ_PLAYER->status_time[1] <= 0) {
                BRQ_PLAYER->status_time[1] = 0;
                brq_clear_status(object, 0x02000000);
            }
        }
        if (object->flags & 0x04000000) {
            BRQ_PLAYER->status_time[2] -= step;
            if ((Sint16)BRQ_PLAYER->status_time[2] <= 0) {
                BRQ_PLAYER->status_time[2] = 0;
                brq_clear_status(object, 0x04000000);
                brq_gain_hp(0);
            } else if (!(BRQ_PLAYER->status_time[2] & 63) && !BRQ_PLAYER->status_guard_timer && !g_brq_protection_timer) {
                brq_lose_hp(1);
                if (!BRQ_PLAYER->hp) {
                    object->flags |= 0x1000;
                    brq_finish_knockback(object);
                    if (object->flags & 0x1000)
                        return;
                }
            }
        }
        if (object->flags & 0x08000000) {
            BRQ_PLAYER->status_time[3] -= step;
            if ((Sint16)BRQ_PLAYER->status_time[3] <= 0) {
                BRQ_PLAYER->status_time[3] = 0;
                brq_clear_status(object, 0x08000000);
            }
        }
        if (object->flags & 0x20000000) {
            BRQ_PLAYER->status_time[4] -= step;
            if ((Sint16)BRQ_PLAYER->status_time[4] <= 0) {
                BRQ_PLAYER->status_time[4] = 0;
                brq_clear_status(object, 0x20000000);
            }
        }
        if (object->flags & 0x40000000) {
            BRQ_PLAYER->status_time[5] -= step;
            if ((Sint16)BRQ_PLAYER->status_time[5] <= 0) {
                BRQ_PLAYER->status_time[5] = 0;
                brq_clear_status(object, 0x40000000);
            }
        }
        /* Timed buffs chime every 16 ticks below 50 frames; status guard ends only when both timers hit 0. */
        if (BRQ_PLAYER->element_resist_timer) {
            BRQ_PLAYER->element_resist_timer--;
            if (BRQ_PLAYER->element_resist_timer < 50 && !((BRQ_PLAYER->element_resist_timer + 10) & 15))
                aaa_play_sfx(0xaab7, 0, NULL);
            if (!BRQ_PLAYER->element_resist_timer)
                brq_draw_message(g_brq_msg_status_expired, 0, (Uint32)BRQ_MENU_TEXT(0x26d6));
        }
        if (BRQ_PLAYER->exp_boost_timer) {
            BRQ_PLAYER->exp_boost_timer--;
            if (BRQ_PLAYER->exp_boost_timer < 50 && !((BRQ_PLAYER->exp_boost_timer + 10) & 15))
                aaa_play_sfx(0xaab7, 0, NULL);
            if (!BRQ_PLAYER->exp_boost_timer)
                brq_draw_message(g_brq_msg_status_expired, 0, (Uint32)BRQ_MENU_TEXT(0x270c));
        }
        expired = 0;
        if (BRQ_PLAYER->status_guard_timer && !--BRQ_PLAYER->status_guard_timer)
            expired++;
        if (g_brq_protection_timer && !--g_brq_protection_timer)
            expired++;
        if (expired && !BRQ_PLAYER->status_guard_timer && !g_brq_protection_timer) {
            brq_end_status_guard();
        } else if (BRQ_PLAYER->status_guard_timer || g_brq_protection_timer) {
            if (!BRQ_PLAYER->status_guard_timer)
                expired = g_brq_protection_timer;
            else if (!g_brq_protection_timer)
                expired = BRQ_PLAYER->status_guard_timer;
            else if (BRQ_PLAYER->status_guard_timer < g_brq_protection_timer)
                expired = BRQ_PLAYER->status_guard_timer;
            else
                expired = g_brq_protection_timer;
            if (expired < 50 && !((expired + 10) & 15))
                aaa_play_sfx(0xaab7, 0, NULL);
        }
        if (BRQ_PLAYER->silence_timer && !--BRQ_PLAYER->silence_timer) {
            aaa_audio_restore_bgm();
            brq_draw_message(g_brq_msg_status_tick, 0, 0);
        }
    } else if (object < &g_brq_objects[15]) {
        /* Enemy actor slots (1..14) tick per-actor status timers and periodic DoT / effect spawns. */
        stats = brq_object_stats(object);
        if (object->flags & 0x01000000) {
            if (stats->status_time[0]) {
                stats->status_time[0]--;
            } else {
                brq_clear_status(object, 0x01000000);
            }
        }
        if (object->flags & 0x02000000) {
            if (stats->status_time[1]) {
                stats->status_time[1]--;
            } else {
                brq_clear_status(object, 0x02000000);
            }
        }
        if (object->flags & 0x04000000) {
            if (stats->status_time[2]) {
                stats->status_time[2]--;
                if (!(stats->status_time[2] & 63) && stats->hp > 0) {
                    brq_change_hp(object, -1);
                    brq_spawn_status_marker(object, 0);
                    if (!stats->hp) {
                        object->flags |= 0x1000;
                        brq_start_lift_effect(object);
                    }
                }
            } else {
                brq_clear_status(object, 0x04000000);
            }
        }
        if (object->flags & 0x08000000) {
            if (stats->status_time[3]) {
                stats->status_time[3]--;
            } else {
                brq_clear_status(object, 0x08000000);
            }
        }
        if (object->flags & 0x20000000) {
            if (stats->status_time[5]) {
                stats->status_time[5]--;
                if (!(stats->status_time[5] & 63)) {
                    effect = brq_spawn_effect(object, g_brq_hit_effect_callbacks[6]);
                    if (effect)
                        effect->owner = object;
                }
            } else {
                brq_clear_status(object, 0x20000000);
            }
        }
        if (object->flags & 0x40000000) {
            if (stats->status_time[6]) {
                stats->status_time[6]--;
            } else {
                brq_clear_status(object, 0x40000000);
            }
        }
        if (stats->resistance_timer)
            stats->resistance_timer--;
        if (stats->timer)
            stats->timer--;
    }
}
