#include "baroque/brq_internal.h"
#include "baroque/brq_hud.h"
#include "baroque/sys.h"

void brq_add_experience(Uint16 amount);
void brq_level_up(void);

/* 060633ac */
void brq_award_experience(BrqObject *object)
{
    Uint16 amount;

    if (!(g_brq_objects->flags & 0x1000) && brq_object_type(object) <= 26) {
        amount = brq_type_info(object)->experience;
        if (BRQ_PLAYER->accessory == 6)
            amount += 20;
        if (BRQ_PLAYER->exp_boost_timer)
            amount *= 2;
        if (BRQ_PLAYER->armor == 15)
            amount /= 2;
        brq_add_experience(amount);
    }
}

/* 06063438 */
void brq_add_experience(Uint16 amount)
{
    Uint16 gained;

    BRQ_PLAYER->score += amount;
    gained = 0;
    while (BRQ_PLAYER->level < 99 && BRQ_PLAYER->score >= BRQ_PLAYER->next_level_score) {
        brq_level_up();
        brq_flash_gauges();
        gained = 1;
    }
    if (gained && BRQ_PLAYER->condition == 19)
        brq_scan_sweeping_effects();
}

/* 060634c8 */
void brq_level_up(void)
{
    Uint16 gain;

    aaa_play_sfx(0x12b, 0, NULL);
    if (++BRQ_PLAYER->level > 99)
        BRQ_PLAYER->level = 99;
    BRQ_PLAYER->next_level_score = brq_experience_threshold(BRQ_PLAYER->level);
    gain = brq_random_range(0, 0xffff);
    gain = 5 + ((gain >> 12) & 3) - ((gain & 0x30) >> 4);
    BRQ_PLAYER->max_hp += gain;
    if (!g_brq_overlay_state.update)
        brq_gain_hp(gain);
    else
        brq_change_hp(g_brq_objects, gain);
    if (!(BRQ_PLAYER->level & 1)) {
        BRQ_PLAYER->extra_strength++;
        BRQ_PLAYER->extra_endurance++;
        if (++BRQ_PLAYER->recovery_rate > 64)
            BRQ_PLAYER->recovery_rate = 64;
    }
    brq_refresh_equipment();
}
