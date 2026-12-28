#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"

/* 06084e38 */
void brq_roll_item_hit(BrqObject *item, BrqObject *target, Uint16 chance, Uint16 power)
{
    if (brq_random_range(0, 15) < chance) {
        brq_emit_hit_scatter(item);
        brq_set_object_effect(item, power, 1);
        brq_draw_message(g_brq_msg_hit_damage, brq_apply_hit(item, target, 0, 0xff000000, 0), 0);
        brq_release_object(item);
    } else {
        brq_item_hit(item, target);
    }
}

/* 06084ecc */
void brq_roll_weak_hit(BrqObject *item, BrqObject *target)
{
    brq_roll_item_hit(item, target, 2, 70);
}

/* 06084ee8 */
void brq_roll_medium_hit(BrqObject *item, BrqObject *target)
{
    brq_roll_item_hit(item, target, 6, 70);
}

/* 06084f04 */
void brq_roll_light_hit(BrqObject *item, BrqObject *target)
{
    brq_roll_item_hit(item, target, 4, 70);
}

/* 06084f20 */
void brq_roll_area_attack(BrqObject *item, BrqObject *target)
{
    Uint16 roll, room;
    BrqObject *other;

    roll = brq_random_range(0, 15);
    item->element_flags = 1;
    if (roll < 3) {
        item->attack = 100;
        brq_emit_hit_scatter(item);
        brq_draw_message(g_brq_msg_hit_damage, brq_apply_hit(item, target, 0, 0xff000000, 0), 0);
        brq_release_object(item);
    } else if (roll < 8) {
        item->attack = 100;
        brq_spawn_effect_pair(item);
        other = &g_brq_objects[1];
        do {
            if (other->update && !(other->flags & 0x1000) &&
                brq_ground_distance(item, other) < 130 * FIXED_ONE) {
                brq_apply_hit(item, target, 0, 0xff000000, 0);
            }
            other++;
        } while (other < &g_brq_objects[15]);
        brq_release_object(item);
    } else if (roll < 12) {
        item->attack = 100;
        brq_emit_hit_scatter(item);
        brq_spawn_effect_pair(item);
        brq_spawn_effect(target, brq_emit_particle_ring);
        aaa_play_sfx(0x126, 0, target);
        other = &g_brq_objects[1];
        room = brq_object_sector_room(item);
        if (room != 255) {
            do {
                if (other->update && !(other->flags & 0x1000) &&
                    room == brq_object_sector_room(other)) {
                    brq_apply_hit(item, other, 0, 0xff000000, 0);
                }
                other++;
            } while (other < &g_brq_objects[15]);
        } else {
            do {
                if (other->update && !(other->flags & 0x1000) &&
                    brq_object_sector_room(other) == 255 && brq_ground_distance(item, other) < 130 * FIXED_ONE) {
                    brq_apply_hit(item, other, 0, 0xff000000, 0);
                }
                other++;
            } while (other < &g_brq_objects[15]);
        }
        brq_release_object(item);
    } else {
        brq_item_hit(item, target);
    }
}

/* 06085104 */
void brq_roll_strong_hit(BrqObject *item, BrqObject *target)
{
    brq_roll_item_hit(item, target, 6, 75);
}

/* 06085120 */
void brq_roll_heavy_hit(BrqObject *item, BrqObject *target)
{
    brq_roll_item_hit(item, target, 10, 80);
}

/* 0608513c */
void brq_roll_heavy_hit_b(BrqObject *item, BrqObject *target)
{
    brq_roll_item_hit(item, target, 10, 80);
}

/* 06085158 */
void brq_roll_heavy_hit_c(BrqObject *item, BrqObject *target)
{
    brq_roll_item_hit(item, target, 10, 80);
}

/* 06085174 */
void brq_halve_target_hp(BrqObject *item, BrqObject *target)
{
    aaa_play_sfx(0xaa2a, 0x200, item);
    brq_change_hp(target, -(brq_object_stats(target)->hp / 2));
    brq_draw_message(g_brq_msg_hp_halved, 0, 0);
    brq_apply_hit(item, target, 0, 0xfd000000, 0);
    brq_release_object(item);
}

/* 060851fc */
void brq_consume_status_10(BrqObject *item, BrqObject *target)
{
    brq_apply_status(target, 0x10000000);
    brq_release_object(item);
}

/* 0608522c */
void brq_roll_strong_hit_b(BrqObject *item, BrqObject *target)
{
    brq_roll_item_hit(item, target, 10, 75);
}

/* 06085248 */
void brq_heal_from_item(BrqObject *item, BrqObject *target)
{
    Uint16 amount;

    brq_spawn_stat_sparks(target);
    aaa_play_sfx(0xaa29, 0, 0);
    amount = brq_object_stats(item)->amount;
    brq_change_hp(target, amount);
    brq_draw_message(g_brq_msg_item_hit_amount, amount, 0);
    brq_release_object(item);
}

/* 060852bc */
void brq_lower_stat_26(BrqObject *item, BrqObject *target)
{
    brq_object_stats(target)->defense_mod -= 5;
    brq_draw_message(g_brq_msg_stat_26_loss, 5, 0);
    brq_release_object(item);
}

/* 06085300 */
void brq_roll_heavy_hit_d(BrqObject *item, BrqObject *target)
{
    brq_roll_item_hit(item, target, 10, 80);
}

/* 0608531c */
void brq_consume_item(BrqObject *item, BrqObject *target)
{
    Uint16 index;
    BrqItemAction action;

    index = (brq_object_stats(item)->item & 255) - 1;
    action = g_brq_target_item_actions[index];
    if (action) {
        action(item, target);
    }
    brq_release_object(item);
}

/* 06085368 */
void brq_heal_and_cure(BrqObject *item, BrqObject *target)
{
    brq_spawn_stat_sparks(target);
    brq_change_hp(target, 999);
    brq_draw_message(g_brq_msg_item_hit, 0, 0);
    brq_clear_status(target, 0x40000000);
    aaa_play_sfx(0xaa11, 0, target);
}

/* 060853c8 */
void brq_modify_stat_24(BrqObject *item, BrqObject *target)
{
    BrqObjectStats *source, *stats;

    source = brq_object_stats(item);
    stats = brq_object_stats(target);
    stats->attack_mod += source->amount;
    if (source->amount < 0) {
        brq_draw_message(g_brq_msg_stat_24_loss, 1, 0);
        aaa_play_sfx(0xaa2a, 0, target);
    } else {
        brq_spawn_stat_sparks(target);
        brq_draw_message(g_brq_msg_stat_24_gain, 1, 0);
        aaa_play_sfx(0xaa29, 0, target);
    }
}

/* 0608544c */
void brq_modify_stat_26(BrqObject *item, BrqObject *target)
{
    BrqObjectStats *source, *stats;

    source = brq_object_stats(item);
    stats = brq_object_stats(target);
    stats->defense_mod += source->amount;
    if (source->amount < 0) {
        brq_draw_message(g_brq_msg_stat_26_loss, 1, 0);
        aaa_play_sfx(0xaa2a, 0, target);
    } else {
        brq_spawn_stat_sparks(target);
        brq_draw_message(g_brq_msg_stat_26_gain, 1, 0);
        aaa_play_sfx(0xaa29, 0, target);
    }
}

/* 060854d0 */
void brq_modify_both(BrqObject *item, BrqObject *target)
{
    BrqObjectStats *source, *stats;

    brq_spawn_stat_sparks(target);
    source = brq_object_stats(item);
    stats = brq_object_stats(target);
    stats->attack_mod += source->amount;
    stats->defense_mod += source->amount;
    brq_draw_message(g_brq_msg_stat_24_gain, 1, 0);
    brq_draw_message(g_brq_msg_stat_26_gain, 1, 0);
    aaa_play_sfx(0xaa29, 0, target);
}

/* 06085554 */
void brq_raise_both(BrqObject *item, BrqObject *target)
{
    BrqObjectStats *stats;

    brq_spawn_stat_sparks(target);
    stats = brq_object_stats(target);
    stats->attack_mod += 1;
    stats->defense_mod += 1;
    brq_draw_message(g_brq_msg_stat_24_gain, 1, 0);
    brq_draw_message(g_brq_msg_stat_26_gain, 1, 0);
    aaa_play_sfx(0xaa29, 0, target);
}

/* 060855c4 */
void brq_lower_both(BrqObject *item, BrqObject *target)
{
    BrqObjectStats *stats;

    stats = brq_object_stats(target);
    stats->attack_mod--;
    stats->defense_mod--;
    brq_draw_message(g_brq_msg_stat_24_loss, 1, 0);
    brq_draw_message(g_brq_msg_stat_26_loss, 1, 0);
    aaa_play_sfx(0xaa2a, 0, target);
}

/* 0608562c */
void brq_raise_stat_24(BrqObject *item, BrqObject *target)
{
    brq_spawn_stat_sparks(target);
    brq_object_stats(target)->attack_mod += 1;
    brq_draw_message(g_brq_msg_stat_24_gain, 1, 0);
    aaa_play_sfx(0xaa29, 0, target);
}

/* 06085680 */
void brq_raise_stat_26(BrqObject *item, BrqObject *target)
{
    brq_spawn_stat_sparks(target);
    brq_object_stats(target)->defense_mod += 1;
    brq_draw_message(g_brq_msg_stat_26_gain, 1, 0);
    aaa_play_sfx(0xaa29, 0, target);
}

/* 060856d4 */
void brq_raise_both_b(BrqObject *item, BrqObject *target)
{
    BrqObjectStats *stats;

    brq_spawn_stat_sparks(target);
    stats = brq_object_stats(target);
    stats->attack_mod += 1;
    stats->defense_mod += 1;
    brq_draw_message(g_brq_msg_stat_24_gain, 1, 0);
    brq_draw_message(g_brq_msg_stat_26_gain, 1, 0);
    aaa_play_sfx(0xaa29, 0, target);
}

/* 06085744 */
void brq_raise_both_twice(BrqObject *item, BrqObject *target)
{
    BrqObjectStats *stats;

    brq_spawn_stat_sparks(target);
    stats = brq_object_stats(target);
    stats->attack_mod += 2;
    stats->defense_mod += 2;
    brq_draw_message(g_brq_msg_stat_24_gain, 2, 0);
    brq_draw_message(g_brq_msg_stat_26_gain, 2, 0);
    aaa_play_sfx(0xaa29, 0, target);
}

/* 060857b4 */
void brq_choose_status_02_20(BrqObject *item, BrqObject *target)
{
    if (brq_random_range(0, 1)) {
        brq_apply_status(target, 0x02000000);
    } else {
        brq_apply_status(target, 0x20000000);
    }
}

/* 060857f4 */
void brq_choose_status_04_01(BrqObject *item, BrqObject *target)
{
    if (brq_random_range(0, 1)) {
        brq_apply_status(target, 0x04000000);
    } else {
        brq_apply_status(target, BRQ_STATUS_EFFECT_01);
    }
}

/* 06085834 */
void brq_choose_status_08_20(BrqObject *item, BrqObject *target)
{
    if (brq_random_range(0, 1)) {
        brq_apply_status(target, 0x08000000);
    } else {
        brq_apply_status(target, 0x20000000);
    }
}

/* 06085874 */
void brq_inflict_status_40(BrqObject *item, BrqObject *target)
{
    brq_apply_status(target, 0x40000000);
}

/* 06085894 */
void brq_inflict_random_status(BrqObject *item, BrqObject *target)
{
    switch ((Uint16)brq_random_range(0, 6)) {
    case BRQ_STATUS_RANDOM_01: brq_apply_status(target, 0x01000000); break;
    case BRQ_STATUS_RANDOM_02: brq_apply_status(target, BRQ_STATUS_EFFECT_02); break;
    case BRQ_STATUS_RANDOM_04: brq_apply_status(target, BRQ_STATUS_EFFECT_04); break;
    case BRQ_STATUS_RANDOM_08: brq_apply_status(target, BRQ_STATUS_EFFECT_08); break;
    case BRQ_STATUS_RANDOM_10: brq_apply_status(target, BRQ_STATUS_EFFECT_10); break;
    case BRQ_STATUS_RANDOM_20: brq_apply_status(target, BRQ_STATUS_EFFECT_20); break;
    case BRQ_STATUS_RANDOM_40: brq_apply_status(target, BRQ_STATUS_EFFECT_40); break;
    }
}

/* 06085924 */
void brq_restore_hp(BrqObject *item, BrqObject *target)
{
    brq_spawn_stat_sparks(target);
    brq_change_hp(target, 999);
    brq_draw_message(g_brq_msg_full_heal, 0, 0);
    aaa_play_sfx(0xaa29, 0, target);
}

/* 06085974 */
void brq_invert_hp(BrqObject *item, BrqObject *target)
{
    brq_change_hp(target, -32767);
    aaa_play_sfx(0xaa1b, 0, target);
}
