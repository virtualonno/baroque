#include "baroque/brq_internal.h"
#include "baroque/brq_items.h"
#include "baroque/brq_hud.h"

#define TRAP_ACTIVE 0x400

/* 06085b08 */
void brq_raise_stat_24_three(BrqObject *item, BrqObject *target)
{
    brq_spawn_stat_sparks(target);
    brq_object_stats(target)->attack_mod += 3;
    brq_draw_message(g_brq_msg_stat_24_gain, 3, 0);
    aaa_play_sfx(0xaa29, 0, target);
}

/* 06085b5c */
void brq_apply_stored_item(BrqObject *item, BrqObject *target)
{
    brq_convert_to_floor_item(target, brq_object_stats(item)->amount, 0);
    aaa_play_sfx(0x10d, 0, target);
}

/* 06085b9c */
void brq_apply_item_to_target(BrqObject *item, BrqObject *target)
{
    brq_show_target_hp(target);
}

/* 06085bb4 */
void brq_dispatch_thrown_trap(BrqObject *item, BrqObject *target)
{
    Uint16 index;
    BrqItemAction action;

    index = (brq_object_stats(item)->item & 255) - 1;
    action = g_brq_thrown_trap_actions[index];
    if (action) {
        action(item, target);
    }
    brq_release_object(item);
}

/* 06085c00 */
void brq_consume_on_target(BrqObject *item, BrqObject *target)
{
    brq_show_target_hp(target);
    brq_release_object(item);
}

/* 06085c28 */
void brq_update_floor_trap(BrqObject *item)
{
    BrqObjectStats *stats;
    BrqObject *target;
    BrqItemAction action;
    Uint16 index;
    BrqObject *saved;

    stats = brq_object_stats(item);
    target = brq_trace_actors(item, g_brq_objects, 2);
    if (target) {
        /* Vitals tick while occupied; other traps fire once per contact. */
        if (stats->item == 0xb01) {
            if (brq_trap_vitals(item, target) && !(item->flags & TRAP_ACTIVE)) {
                item->flags |= TRAP_ACTIVE;
                brq_trap_message(item, target);
            }
        } else if (!(item->flags & TRAP_ACTIVE)) {
            item->flags |= TRAP_ACTIVE;
            saved = g_brq_contact_item;
            g_brq_contact_item = 0;
            index = (stats->item & 255) - 1;
            action = g_brq_floor_trap_actions[index];
            if (action) {
                action(item, target);
            }
            if (!g_brq_contact_item) {
                g_brq_contact_item = saved;
                aaa_play_sfx(0xaa45, 0, target);
            }
        }
    } else if (item->flags & TRAP_ACTIVE) {
        item->flags &= ~TRAP_ACTIVE;
        item->state = 0;
        if (!--stats->amount) {
            brq_spawn_effect(item, brq_start_rising_flash);
            brq_draw_message(g_brq_msg_trap_depleted, 0, brq_item_message_text((BrqInventorySlot *)&stats->flags));
            brq_release_object(item);
        }
    }
}

/* 06085d64 */
void brq_trap_damage_room(BrqObject *item, BrqObject *target, Fixed32 radius)
{
    BrqObject *other = g_brq_objects;
    Uint16 room = brq_object_room(target);

    do {
        if (other != target && brq_object_has_shape(other) && room == brq_object_room(other)) {
            if (!radius) {
                if (room == 0xffff) {
                    if (brq_ground_distance(target, other) < BRQ_TRAP_RADIUS) {
                        brq_apply_hit(item, other, 0, 0xff000000, 0);
                    }
                } else {
                    brq_apply_hit(item, other, 0, 0xff000000, 0);
                }
            } else if (brq_ground_distance(target, other) < radius) {
                brq_apply_hit(item, other, 0, 0xff000000, 0);
            }
        }
        other++;
    } while (other < &g_brq_objects[15]);
}

/* 06085e28 */
void brq_trap_damage_nearby(BrqObject *item, BrqObject *target, Uint16 power, Uint16 flags)
{
    Uint16 effects[8] = { 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x100 };
    BrqObject *other = g_brq_objects;

    if (flags != 0x7f00) {
        brq_set_object_effect(item, power, flags);
    }
    do {
        if (other != target && brq_object_has_shape(other) &&
            brq_ground_distance(target, other) < BRQ_TRAP_RADIUS) {
            if (flags == 0x7f00) {
                brq_set_object_effect(item, power, effects[(brq_rng_next() >> 8) & 7]);
            }
            brq_apply_hit(item, other, 0, 0xff000000, 0);
        }
        other++;
    } while (other < &g_brq_objects[15]);
}

/* 06085f3c */
void brq_trap_strike(BrqObject *item, BrqObject *target)
{
    brq_trap_message(item, target);
    brq_emit_hit_scatter(item);
    brq_set_object_effect(item, 65, 1);
    brq_apply_hit(item, target, 0, 0xff000000, 0);
}

/* 06085f90 */
void brq_trap_blast(BrqObject *item, BrqObject *target)
{
    brq_trap_message(item, target);
    brq_spawn_effect_pair(item);
    brq_set_object_effect(item, 70, 1);
    brq_trap_damage_room(item, target, BRQ_TRAP_RADIUS);
    brq_spoil_nearby_items(target, BRQ_TRAP_RADIUS);
}

/* 06085ff0 */
void brq_trap_room_blast(BrqObject *item, BrqObject *target)
{
    brq_trap_message(item, target);
    brq_emit_hit_scatter(item);
    brq_spawn_effect_pair(item);
    brq_spawn_effect(target, brq_emit_particle_ring);
    aaa_play_sfx(0x126, 0, target);
    brq_set_object_effect(item, 80, 1);
    brq_trap_damage_room(item, target, 0);
    brq_spoil_nearby_items(target, 0);
}

/* 06086070 */
void brq_trap_burst_01(BrqObject *item, BrqObject *target)
{
    brq_trap_message(item, target);
    brq_trap_damage_nearby(item, target, 77, 1);
}

/* 060860a4 */
void brq_trap_burst_02(BrqObject *item, BrqObject *target)
{
    brq_trap_message(item, target);
    brq_trap_damage_nearby(item, target, 77, 2);
}

/* 060860d8 */
void brq_trap_burst_04(BrqObject *item, BrqObject *target)
{
    brq_trap_message(item, target);
    brq_trap_damage_nearby(item, target, 77, 4);
}

/* 0608610c */
void brq_trap_status_02(BrqObject *item, BrqObject *target)
{
    if (item->effect_flags) {
        if (target->flags & 0x02000000) {
            brq_trap_message(item, target);
            brq_clear_status(target, 0x02000000);
        } else {
            if (!(item->flags & 0x100)) {
                brq_check_player_item_contact(item);
            }
            if (!g_brq_contact_item) {
                brq_trap_message(item, target);
            }
        }
    } else {
        brq_trap_message(item, target);
        brq_trap_damage_nearby(item, target, 0, 0x200);
    }
}

/* 060861a8 */
void brq_trap_status_08(BrqObject *item, BrqObject *target)
{
    if (item->effect_flags) {
        if (target->flags & 0x08000000) {
            brq_trap_message(item, target);
            brq_clear_status(target, 0x08000000);
        } else {
            if (!(item->flags & 0x100)) {
                brq_check_player_item_contact(item);
            }
            if (!g_brq_contact_item) {
                brq_trap_message(item, target);
            }
        }
    } else {
        brq_trap_message(item, target);
        brq_trap_damage_nearby(item, target, 0, 0x800);
    }
}

/* 06086244 */
void brq_trap_status_10(BrqObject *item, BrqObject *target)
{
    if (item->effect_flags) {
        if (target->flags & 0x10000000) {
            brq_trap_message(item, target);
            brq_clear_status(target, 0x10000000);
        } else {
            if (!(item->flags & 0x100)) {
                brq_check_player_item_contact(item);
            }
            if (!g_brq_contact_item) {
                brq_trap_message(item, target);
            }
        }
    } else {
        brq_trap_message(item, target);
        brq_trap_damage_nearby(item, target, 0, 0x1000);
    }
}

/* 060862e0 */
void brq_trap_knockback(BrqObject *item, BrqObject *target)
{
    brq_trap_message(item, target);
    if (item->effect_flags) {
        aaa_play_sfx(0xaa18, 0, item);
        brq_set_object_effect(item, 0, 0);
        brq_apply_hit(item, target, 40 * FIXED_ONE, target->heading | 0xfc000000, 0x800a0000);
    } else {
        aaa_play_sfx(0xaa18, 0, item);
        brq_set_object_effect(item, 0, 0);
        brq_apply_hit(item, target, 40 * FIXED_ONE,
                     (target->heading ^ 0x800000) | 0xfc000000, 0x800a0000);
    }
}

/* 0608637c */
void brq_trap_warp(BrqObject *item, BrqObject *target)
{
    Uint16 room;

    brq_trap_message(item, target);
    room = brq_pick_spawn_room(target, brq_object_sector_room(target));
    if (room != 0xffff) {
        if (target != g_brq_objects) {
            brq_spawn_effect(target, brq_start_large_flash);
        }
        if (target == g_brq_objects) {
            aaa_play_sfx(0xaaa6, 0, 0);
        } else {
            aaa_play_sfx(0xaaa6, 0, item);
        }
        brq_place_in_room(target, room);
        if (target == g_brq_objects) {
            brq_spawn_effect(target, brq_start_large_flash);
        }
    }
}

/* 0608641c */
Uint16 brq_trap_vitals(BrqObject *item, BrqObject *target)
{
    Uint16 changed;

    if (item->effect_flags) {
        if (target == g_brq_objects) {
            changed = 0;
            if (BRQ_PLAYER->hp > 1) {
                brq_gain_hp(-1);
                changed = 1;
            }
            if (BRQ_PLAYER->vitality > 1) {
                brq_gain_vitality(-1);
                changed = 1;
            }
            if (changed) {
                if (item->state) {
                    item->state--;
                } else {
                    aaa_play_sfx(0xaa2a, 0, 0);
                    item->state = 10;
                }
                return 1;
            }
        } else {
            brq_change_hp(target, -1);
        }
    } else if (target == g_brq_objects) {
        if (BRQ_PLAYER->hp < (Sint16)BRQ_PLAYER->hp_limit ||
            BRQ_PLAYER->vitality < (Sint16)BRQ_PLAYER->vitality_limit) {
            if (item->state) {
                item->state--;
            } else {
                aaa_play_sfx(0xaa29, 0, 0);
                item->state = 10;
            }
            brq_gain_hp(1);
            brq_gain_vitality(1);
            return 1;
        }
    } else {
        brq_change_hp(target, 1);
    }
    return 0;
}
