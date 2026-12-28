#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/brq_save.h"

/* 0606155c */
Uint32 brq_apply_status(BrqObject *object, Uint32 mask)
{
    Uint32 result;

    if (object == g_brq_objects) {
        brq_refresh_equipment();
        if (!(BRQ_PLAYER->flags & 32)) {
            if ((mask & BRQ_STATUS_EFFECT_01) && BRQ_PLAYER->resistance[0] == 10) {
                brq_draw_message(g_brq_msg_status_applied, 0, (Uint32)BRQ_MENU_TEXT(0x62));
            }
            if ((mask & BRQ_STATUS_EFFECT_02) && BRQ_PLAYER->resistance[1] == 10) {
                brq_draw_message(g_brq_msg_status_applied, 0, (Uint32)BRQ_MENU_TEXT(0x66));
            }
            if ((mask & BRQ_STATUS_EFFECT_04) && BRQ_PLAYER->resistance[2] == 10) {
                brq_draw_message(g_brq_msg_status_applied, 0, (Uint32)BRQ_MENU_TEXT(0x6c));
            }
            if ((mask & BRQ_STATUS_EFFECT_08) && BRQ_PLAYER->resistance[3] == 10) {
                brq_draw_message(g_brq_msg_status_applied, 0, (Uint32)BRQ_MENU_TEXT(0x70));
            }
            if ((mask & BRQ_STATUS_EFFECT_10) && BRQ_PLAYER->resistance[4] == 10) {
                brq_draw_message(g_brq_msg_status_applied, 0, (Uint32)BRQ_MENU_TEXT(0x82));
            }
            if ((mask & BRQ_STATUS_EFFECT_20) && BRQ_PLAYER->resistance[5] == 10) {
                brq_draw_message(g_brq_msg_status_applied, 0, (Uint32)BRQ_MENU_TEXT(0x76));
            }
            if ((mask & BRQ_STATUS_EFFECT_40) && BRQ_PLAYER->resistance[6] == 10) {
                brq_draw_message(g_brq_msg_status_applied, 0, (Uint32)BRQ_MENU_TEXT(0x7c));
            }
        }
    } else if (brq_object_stats(object)->timer) {
        brq_show_status_guard(object);
        mask = 0;
    }
    result = 0;
    if (mask & BRQ_STATUS_EFFECT_01) {
        result |= brq_start_status_01(object);
    }
    if (mask & BRQ_STATUS_EFFECT_02) {
        result |= brq_start_status_02(object);
    }
    if (mask & BRQ_STATUS_EFFECT_04) {
        result |= brq_start_status_04(object);
    }
    if (mask & BRQ_STATUS_EFFECT_08) {
        result |= brq_start_status_08(object);
    }
    if (mask & BRQ_STATUS_EFFECT_10) {
        result |= brq_start_status_10(object);
    }
    if (mask & BRQ_STATUS_EFFECT_20) {
        result |= brq_start_status_20(object);
    }
    if (mask & BRQ_STATUS_EFFECT_40) {
        result |= brq_start_status_40(object);
    }
    if (object == g_brq_objects) {
        brq_status_lighting();
    }
    return result;
}

/* 060617ac */
Uint32 brq_start_status_01(BrqObject *object)
{
    Uint32 status;

    status = brq_roll_status_mask(object, 0x0100);
    if (status & 0x0100) {
        status <<= 16;
        object->flags |= status;
        if (object == g_brq_objects) {
            aaa_play_sfx(0xaa2c, 0, 0);
            BRQ_PLAYER->status_time[0] = 200;
            if (!(BRQ_PLAYER->flags & 32)) {
                brq_draw_message(g_brq_msg_insert_only, 0, (Uint32)BRQ_MENU_TEXT(0x62));
            }
        } else {
            aaa_play_sfx(0xaa2c, 0, object);
            brq_object_stats(object)->status_time[0] = 200;
            brq_draw_message(g_brq_msg_item_effect, 0, (Uint32)BRQ_MENU_TEXT(0x62));
        }
    }
    return status;
}

/* 06061858 */
Uint32 brq_start_status_02(BrqObject *object)
{
    Uint32 status;

    status = brq_roll_status_mask(object, 0x0200);
    if (status & 0x0200) {
        status <<= 16;
        object->flags |= status;
        if (object == g_brq_objects) {
            aaa_play_sfx(0xaa26, 0, 0);
            BRQ_PLAYER->status_time[1] = 300;
            if (!(BRQ_PLAYER->flags & 32)) {
                brq_draw_message(g_brq_msg_insert_only, 0, (Uint32)BRQ_MENU_TEXT(0x66));
            }
        } else {
            aaa_play_sfx(0xaa26, 0, object);
            brq_object_stats(object)->status_time[1] = 300;
            brq_draw_message(g_brq_msg_item_effect, 0, (Uint32)BRQ_MENU_TEXT(0x66));
        }
        g_brq_random_move_direction = BRQ_ACTOR_DIRECTION_NORTH;
    }
    return status;
}

/* 06061910 */
Uint32 brq_start_status_04(BrqObject *object)
{
    Uint32 status;

    status = brq_roll_status_mask(object, 0x0400);
    if (status & 0x0400) {
        status <<= 16;
        object->flags |= status;
        if (object == g_brq_objects) {
            aaa_play_sfx(0x110, 0, 0);
            BRQ_PLAYER->status_time[2] = 1200;
            if (!(BRQ_PLAYER->flags & 32)) {
                brq_draw_message(g_brq_msg_insert_only, 0, (Uint32)BRQ_MENU_TEXT(0x6c));
            }
        } else {
            aaa_play_sfx(0x110, 0, object);
            brq_object_stats(object)->status_time[2] = 1200;
            brq_spawn_status_marker(object, 1);
            brq_draw_message(g_brq_msg_item_effect, 0, (Uint32)BRQ_MENU_TEXT(0x6c));
        }
    }
    return status;
}

/* 060619c8 */
Uint32 brq_start_status_08(BrqObject *object)
{
    Uint32 status;

    status = brq_roll_status_mask(object, 0x0800);
    if (status & 0x0800) {
        status <<= 16;
        object->flags |= status;
        if (object == g_brq_objects) {
            aaa_play_sfx(0xaa28, 0, 0);
            BRQ_PLAYER->status_time[3] = 1000;
            if (!(BRQ_PLAYER->flags & 32)) {
                brq_draw_message(g_brq_msg_insert_only, 0, (Uint32)BRQ_MENU_TEXT(0x70));
            }
        } else {
            aaa_play_sfx(0xaa28, 0, object);
            brq_object_stats(object)->status_time[3] = 1000;
            brq_draw_message(g_brq_msg_item_effect, 0, (Uint32)BRQ_MENU_TEXT(0x70));
        }
    }
    return status;
}

/* 06061a74 */
Uint32 brq_start_status_10(BrqObject *object)
{
    Uint32 status;
    BrqObjectStats *stats;

    status = brq_roll_status_mask(object, 0x1000);
    if (status & 0x1000) {
        status <<= 16;
        object->flags |= status;
        if (object == g_brq_objects) {
            aaa_play_sfx(0xaa07, 0, 0);
            BRQ_PLAYER->strength--;
            BRQ_PLAYER->endurance--;
            brq_refresh_equipment();
            if (!(BRQ_PLAYER->flags & 32)) {
                brq_draw_message(g_brq_msg_insert_only, 0, (Uint32)BRQ_MENU_TEXT(0x82));
            }
        } else {
            aaa_play_sfx(0xaa07, 0, object);
            stats = brq_object_stats(object);
            stats->attack_mod--;
            stats->defense_mod--;
            brq_spawn_single_effect(object);
            brq_draw_message(g_brq_msg_item_effect, 0, (Uint32)BRQ_MENU_TEXT(0x82));
        }
    }
    return status;
}

/* 06061b4c */
Uint32 brq_start_status_20(BrqObject *object)
{
    Uint32 status;

    status = brq_roll_status_mask(object, 0x2000);
    if (status & 0x2000) {
        status <<= 16;
        object->flags |= status;
        if (object == g_brq_objects) {
            aaa_play_sfx(0xaa25, 0, 0);
            BRQ_PLAYER->status_time[4] = 1700;
            if (!(BRQ_PLAYER->flags & 32)) {
                brq_draw_message(g_brq_msg_insert_only, 0, (Uint32)BRQ_MENU_TEXT(0x76));
            }
        } else {
            aaa_play_sfx(0xaa25, 0, object);
            brq_object_stats(object)->status_time[5] = 1700;
            brq_draw_message(g_brq_msg_item_effect, 0, (Uint32)BRQ_MENU_TEXT(0x76));
        }
    }
    return status;
}

/* 06061bf8 */
Uint32 brq_start_status_40(BrqObject *object)
{
    Uint32 status;

    status = brq_roll_status_mask(object, 0x4000);
    if (status & 0x4000) {
        status <<= 16;
        object->flags |= status;
        if (object == g_brq_objects) {
            aaa_play_sfx(0x119, 0, 0);
            BRQ_PLAYER->status_time[5] = 400;
            if (!(BRQ_PLAYER->flags & 32)) {
                brq_draw_message(g_brq_msg_insert_only, 0, (Uint32)BRQ_MENU_TEXT(0x7c));
            }
        } else {
            aaa_play_sfx(0x119, 0, object);
            brq_object_stats(object)->status_time[6] = 400;
            brq_draw_message(g_brq_msg_item_effect, 0, (Uint32)BRQ_MENU_TEXT(0x7c));
        }
    }
    return status;
}

/* 06061ca4 */
void brq_clear_status(BrqObject *object, Uint32 mask)
{
    BrqObjectStats *stats;

    object->flags &= ~mask;
    if (object == g_brq_objects) {
        if (mask & BRQ_STATUS_EFFECT_01) {
            BRQ_PLAYER->status_time[0] = 0;
            if (!(BRQ_PLAYER->flags & 32)) {
                brq_draw_message(g_brq_msg_status_cleared, 0, (Uint32)BRQ_MENU_TEXT(0x62));
            }
        }
        if (mask & BRQ_STATUS_EFFECT_02) {
            BRQ_PLAYER->status_time[1] = 0;
            if (!(BRQ_PLAYER->flags & 32)) {
                brq_draw_message(g_brq_msg_status_cleared, 0, (Uint32)BRQ_MENU_TEXT(0x66));
            }
        }
        if (mask & BRQ_STATUS_EFFECT_04) {
            BRQ_PLAYER->status_time[2] = 0;
            if (!(BRQ_PLAYER->flags & 32)) {
                brq_draw_message(g_brq_msg_status_cleared, 0, (Uint32)BRQ_MENU_TEXT(0x6c));
            }
        }
        if (mask & BRQ_STATUS_EFFECT_08) {
            BRQ_PLAYER->status_time[3] = 0;
            if (!(BRQ_PLAYER->flags & 32)) {
                brq_draw_message(g_brq_msg_status_cleared, 0, (Uint32)BRQ_MENU_TEXT(0x70));
            }
        }
        if (mask & BRQ_STATUS_EFFECT_10) {
            if (BRQ_PLAYER->strength < BRQ_PLAYER->max_strength) {
                BRQ_PLAYER->strength = BRQ_PLAYER->max_strength;
            }
            if (BRQ_PLAYER->endurance < BRQ_PLAYER->max_endurance) {
                BRQ_PLAYER->endurance = BRQ_PLAYER->max_endurance;
            }
            if (!(BRQ_PLAYER->flags & 32)) {
                brq_draw_message(g_brq_msg_status_cleared, 0, (Uint32)BRQ_MENU_TEXT(0x82));
            }
        }
        if (mask & BRQ_STATUS_EFFECT_20) {
            BRQ_PLAYER->status_time[4] = 0;
            if (!(BRQ_PLAYER->flags & 32)) {
                brq_draw_message(g_brq_msg_status_cleared, 0, (Uint32)BRQ_MENU_TEXT(0x76));
            }
        }
        if (mask & BRQ_STATUS_EFFECT_40) {
            BRQ_PLAYER->status_time[5] = 0;
            if (!(BRQ_PLAYER->flags & 32)) {
                brq_draw_message(g_brq_msg_status_cleared, 0, (Uint32)BRQ_MENU_TEXT(0x7c));
            }
        }
        brq_status_lighting();
        brq_refresh_equipment();
    } else {
        stats = brq_object_stats(object);
        if (mask & BRQ_STATUS_EFFECT_01) {
            stats->status_time[0] = 0;
        }
        if (mask & BRQ_STATUS_EFFECT_02) {
            stats->status_time[1] = 0;
        }
        if (mask & BRQ_STATUS_EFFECT_04) {
            stats->status_time[2] = 0;
        }
        if (mask & BRQ_STATUS_EFFECT_08) {
            stats->status_time[3] = 0;
        }
        if (mask & BRQ_STATUS_EFFECT_10) {
            stats->status_time[4] = 0;
        }
        if (mask & BRQ_STATUS_EFFECT_20) {
            stats->status_time[5] = 0;
        }
        if (mask & BRQ_STATUS_EFFECT_40) {
            stats->status_time[6] = 0;
        }
    }
}

/* 06061ee0 */
void brq_status_lighting(void)
{
    BrqSaveWork *work = BRQ_SAVE;
    Fixed32 red, green, blue, maximum;
    Sint32 minimum;

    if (BRQ_PLAYER->status_time[2]) {
        green = work->data.brightness;
        red = MTH_Mul(green, 0xe666);
        blue = red;
    } else {
        green = blue = red = work->data.brightness;
    }
    if (BRQ_PLAYER->status_time[3]) {
        minimum = 230;
        maximum = 64 * FIXED_ONE;
    } else {
        minimum = 76;
        maximum = 128 * FIXED_ONE;
    }
    aaa_set_z_range(0, 640 * FIXED_ONE);
    aaa_set_brightness_curve(red, green, blue, 0x12666, 0, minimum, maximum);
    if (BRQ_PLAYER->status_time[3]) {
        aaa_set_z_range(0, 384 * FIXED_ONE);
    }
}
