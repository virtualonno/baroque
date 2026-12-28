#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/brq_player.h"

/* 060819b0 */
void brq_change_hp(BrqObject *object, Sint16 delta)
{
    Uint16 value;
    BrqObjectStats *stats;
    BrqTypeInfo *info;

    if (object == g_brq_objects) {
        switch ((Uint16)delta) {
        case BRQ_HALVE_VALUE:
            BRQ_PLAYER->hp >>= 1;
            if (BRQ_PLAYER->hp == 0) {
                BRQ_PLAYER->hp = 1;
            }
            break;
        case BRQ_INVERT_VALUE:
            brq_refresh_equipment();
            value = BRQ_PLAYER->hp_limit - BRQ_PLAYER->hp;
            if (value == 0) {
                value = 1;
            }
            if (!(BRQ_PLAYER->flags & 0x20)) {
                if (value > BRQ_PLAYER->hp) {
                    brq_draw_message(g_brq_msg_hp_gain, value - BRQ_PLAYER->hp, 0);
                } else if (value < BRQ_PLAYER->hp) {
                    brq_draw_message(g_brq_msg_hp_loss, BRQ_PLAYER->hp - value, 0);
                } else {
                    value++;
                    brq_draw_message(g_brq_msg_hp_gain, 1, 0);
                }
            }
            BRQ_PLAYER->hp = value;
            break;
        default:
            BRQ_PLAYER->hp += delta;
            break;
        }
        brq_refresh_equipment();
        if (BRQ_PLAYER->hp <= 33) {
            if (!(g_brq_equipment_effect_flags & 2)) {
                g_brq_equipment_effect_flags &= ~3;
                g_brq_equipment_effect_flags |= 2;
                aaa_play_sfx(0xaa02, 0, 0);
            }
        } else {
            if (!(g_brq_equipment_effect_flags & 1)) {
                g_brq_equipment_effect_flags &= ~3;
                g_brq_equipment_effect_flags |= 1;
                aaa_play_sfx(0xaa00, 0, 0);
            }
        }
    } else if (brq_object_type(object) <= 26) {
        stats = brq_object_stats(object);
        info = brq_type_info(object);
        switch ((Uint16)delta) {
        case BRQ_HALVE_VALUE:
            stats->hp >>= 1;
            if (stats->hp == 0) {
                stats->hp = 1;
            }
            break;
        case BRQ_INVERT_VALUE:
            value = info->hp - stats->hp;
            if (value == 0) {
                value = 1;
            }
            if (value > stats->hp) {
                brq_draw_message(g_brq_msg_hp_gain, value - stats->hp, 0);
            } else if (value < stats->hp) {
                brq_draw_message(g_brq_msg_hp_loss, stats->hp - value, 0);
            } else {
                value++;
                brq_draw_message(g_brq_msg_hp_gain, 1, 0);
            }
            stats->hp = value;
            break;
        default:
            stats->hp += delta;
            break;
        }
        if (stats->hp > info->hp) {
            stats->hp = info->hp;
        } else if (stats->hp < 0) {
            stats->hp = 0;
        }
    }
}

/* 06081bdc */
void brq_change_vitality(Sint16 delta)
{
    Uint16 value;

    switch ((Uint16)delta) {
    case BRQ_HALVE_VALUE:
        BRQ_PLAYER->vitality >>= 1;
        if (BRQ_PLAYER->vitality == 0) {
            BRQ_PLAYER->vitality = 1;
        }
        break;
    case BRQ_INVERT_VALUE:
        brq_refresh_equipment();
        value = BRQ_PLAYER->vitality_limit - BRQ_PLAYER->vitality;
        if (value == 0) {
            value = 1;
        }
        if (!(BRQ_PLAYER->flags & 0x20)) {
            if (value > BRQ_PLAYER->vitality) {
                brq_draw_message(g_brq_msg_vitality_gain, value - BRQ_PLAYER->vitality, 0);
            } else if (value < BRQ_PLAYER->vitality) {
                brq_draw_message(g_brq_msg_vitality_loss, BRQ_PLAYER->vitality - value, 0);
            } else {
                value++;
                brq_draw_message(g_brq_msg_vitality_gain, 1, 0);
            }
        }
        BRQ_PLAYER->vitality = value;
        break;
    default:
        BRQ_PLAYER->vitality += delta;
        break;
    }
    brq_refresh_equipment();
    if (delta > 0) {
        g_brq_vitality_accumulator = 0;
    }
}
