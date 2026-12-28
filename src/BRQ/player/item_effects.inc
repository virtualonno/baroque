/* Area, hit, use and floor-trap dispatch by item key. */
#include "baroque/brq_items.h"

extern void brq_radius_attack(BrqObject *item, BrqObject *target);
extern void brq_room_blast(BrqObject *item, BrqObject *target);
extern void brq_room_fire_attack(BrqObject *item, BrqObject *target);
extern void brq_room_element_b_attack(BrqObject *item, BrqObject *target);
extern void brq_room_element_c_attack(BrqObject *item, BrqObject *target);
extern void brq_room_paralysis(BrqObject *item, BrqObject *target);
extern void brq_room_confusion(BrqObject *item, BrqObject *target);
extern void brq_room_poison(BrqObject *item, BrqObject *target);
extern void brq_room_blindness(BrqObject *item, BrqObject *target);
extern void brq_room_weakness(BrqObject *item, BrqObject *target);
extern void brq_room_delusion(BrqObject *item, BrqObject *target);
extern void brq_room_slow(BrqObject *item, BrqObject *target);
extern void brq_gather_room(BrqObject *item, BrqObject *target);
extern void brq_start_pulse(BrqObject *item, BrqObject *target);
extern void brq_scatter_room(BrqObject *item, BrqObject *target);
extern void brq_scatter_actors(BrqObject *item, BrqObject *target);
extern void brq_siphon_room(BrqObject *item, BrqObject *target);
extern void brq_hide_alternate_actors(BrqObject *item, BrqObject *target);
extern void brq_heal_room(BrqObject *item, BrqObject *target);
extern void brq_convert_room_to_class_5(BrqObject *item, BrqObject *target);
extern void brq_convert_room_to_class_6(BrqObject *item, BrqObject *target);
extern void brq_mark_room_inventory(BrqObject *item, BrqObject *target);
extern void brq_drain_room(BrqObject *item, BrqObject *target);
extern void brq_mark_player_flag(BrqObject *item);
extern void brq_random_area_effect(BrqObject *item, BrqObject *target);
extern void brq_restore_vitality_and_hit_area(BrqObject *item, BrqObject *target);
extern void brq_restore_and_warp(BrqObject *item, BrqObject *target);
extern void brq_warp_random_room(BrqObject *item, BrqObject *target);
extern void brq_warp_to_floor_item(BrqObject *item, BrqObject *target);
extern void brq_warp_to_marked_exit(BrqObject *item, BrqObject *target);
extern void brq_hit_new_target(BrqObject *item, BrqObject *target);
extern void brq_apply_status_01(BrqObject *item, BrqObject *target);
extern void brq_apply_status_02(BrqObject *item, BrqObject *target);
extern void brq_apply_status_04(BrqObject *item, BrqObject *target);
extern void brq_apply_status_08(BrqObject *item, BrqObject *target);
extern void brq_apply_status_10(BrqObject *item, BrqObject *target);
extern void brq_apply_status_20(BrqObject *item, BrqObject *target);
extern void brq_apply_status_40(BrqObject *item, BrqObject *target);
extern void brq_convert_target_to_flesh(BrqObject *item, BrqObject *target);
extern void brq_start_item_timer(BrqObject *item, BrqObject *target);
extern void brq_reduce_to_one_hp(BrqObject *item, BrqObject *target);
extern void brq_launch_item(BrqObject *item, BrqObject *target);
extern void brq_use_target_action(BrqObject *item, BrqObject *target);
extern void brq_directed_hit(BrqObject *item, BrqObject *target);
extern void brq_start_delayed_hit(BrqObject *item, BrqObject *target);
extern void brq_hit_next_target(BrqObject *item, BrqObject *target);
extern void brq_start_spread_hit(BrqObject *item, BrqObject *target);
extern void brq_area_hit(BrqObject *item, BrqObject *target);
extern void brq_roll_item_failure(BrqObject *item, BrqObject *target);
extern void brq_roll_weak_hit(BrqObject *item, BrqObject *target);
extern void brq_roll_medium_hit(BrqObject *item, BrqObject *target);
extern void brq_roll_light_hit(BrqObject *item, BrqObject *target);
extern void brq_roll_area_attack(BrqObject *item, BrqObject *target);
extern void brq_roll_strong_hit(BrqObject *item, BrqObject *target);
extern void brq_roll_heavy_hit(BrqObject *item, BrqObject *target);
extern void brq_roll_heavy_hit_b(BrqObject *item, BrqObject *target);
extern void brq_roll_heavy_hit_c(BrqObject *item, BrqObject *target);
extern void brq_halve_target_hp(BrqObject *item, BrqObject *target);
extern void brq_consume_status_10(BrqObject *item, BrqObject *target);
extern void brq_roll_strong_hit_b(BrqObject *item, BrqObject *target);
extern void brq_lower_stat_26(BrqObject *item, BrqObject *target);
extern void brq_roll_heavy_hit_d(BrqObject *item, BrqObject *target);
extern void brq_heal_and_cure(BrqObject *item, BrqObject *target);
extern void brq_modify_stat_24(BrqObject *item, BrqObject *target);
extern void brq_modify_stat_26(BrqObject *item, BrqObject *target);
extern void brq_modify_both(BrqObject *item, BrqObject *target);
extern void brq_raise_both(BrqObject *item, BrqObject *target);
extern void brq_lower_both(BrqObject *item, BrqObject *target);
extern void brq_raise_stat_24(BrqObject *item, BrqObject *target);
extern void brq_raise_stat_26(BrqObject *item, BrqObject *target);
extern void brq_raise_both_b(BrqObject *item, BrqObject *target);
extern void brq_raise_both_twice(BrqObject *item, BrqObject *target);
extern void brq_choose_status_02_20(BrqObject *item, BrqObject *target);
extern void brq_choose_status_04_01(BrqObject *item, BrqObject *target);
extern void brq_choose_status_08_20(BrqObject *item, BrqObject *target);
extern void brq_inflict_status_40(BrqObject *item, BrqObject *target);
extern void brq_inflict_random_status(BrqObject *item, BrqObject *target);
extern void brq_restore_hp(BrqObject *item, BrqObject *target);
extern void brq_invert_hp(BrqObject *item, BrqObject *target);
extern void brq_duplicate_enemy(BrqObject *item, BrqObject *target);
extern void brq_raise_stat_24_three(BrqObject *item, BrqObject *target);
extern void brq_apply_stored_item(BrqObject *item, BrqObject *target);
extern void brq_apply_item_to_target(BrqObject *item, BrqObject *target);
extern void brq_consume_on_target(BrqObject *item, BrqObject *target);
extern void brq_trap_strike(BrqObject *item, BrqObject *target);
extern void brq_trap_blast(BrqObject *item, BrqObject *target);
extern void brq_trap_room_blast(BrqObject *item, BrqObject *target);
extern void brq_trap_burst_01(BrqObject *item, BrqObject *target);
extern void brq_trap_burst_02(BrqObject *item, BrqObject *target);
extern void brq_trap_burst_04(BrqObject *item, BrqObject *target);
extern void brq_trap_status_02(BrqObject *item, BrqObject *target);
extern void brq_trap_status_08(BrqObject *item, BrqObject *target);
extern void brq_trap_status_10(BrqObject *item, BrqObject *target);
extern void brq_trap_knockback(BrqObject *item, BrqObject *target);
extern void brq_trap_warp(BrqObject *item, BrqObject *target);
extern Uint16 brq_trap_vitals(BrqObject *item, BrqObject *target);
extern void brq_trap_all_status(BrqObject *item, BrqObject *target);
extern void brq_trap_toggle_item(BrqObject *item, BrqObject *target);
extern void brq_trap_equipment_level(BrqObject *item, BrqObject *target);
extern void brq_trap_transform_item(BrqObject *item, BrqObject *target);
extern void brq_trap_scatter_inventory(BrqObject *item, BrqObject *target);
extern void brq_trap_add_or_remove_item(BrqObject *item, BrqObject *target);
extern void brq_trap_remove_item(BrqObject *item, BrqObject *target);
extern void brq_reverse_floor_traps(BrqObject *item, BrqObject *target);
extern void brq_trap_raise_limit(BrqObject *item, BrqObject *target);
extern void brq_trap_status_20(BrqObject *item, BrqObject *target);

Uint16 g_brq_radius_attack_power = 70;
Uint16 g_brq_room_blast_power = 80;
Uint16 g_brq_room_fire_power = 89;
Uint16 g_brq_room_element_b_power = 89;
Uint16 g_brq_room_element_c_power = 89;
Sint16 g_brq_room_siphon_amount = 29;
Sint16 g_brq_room_heal_amount = 59;
Uint16 g_brq_mark_inventory_power = 180;

BrqItemAction g_brq_area_actions[25] = {
    brq_radius_attack, brq_room_blast,
    brq_room_fire_attack, brq_room_element_b_attack,
    brq_room_element_c_attack, brq_room_paralysis,
    brq_room_confusion, brq_room_poison,
    brq_room_blindness, brq_room_weakness,
    brq_room_delusion, brq_room_slow,
    brq_gather_room, brq_start_pulse,
    brq_scatter_room, brq_scatter_actors,
    brq_convert_room_to_class_5, brq_convert_room_to_class_6,
    brq_mark_room_inventory, brq_siphon_room,
    brq_hide_alternate_actors, brq_heal_room,
    brq_drain_room, (BrqItemAction)brq_mark_player_flag,
    brq_random_area_effect
};

BrqItemAction g_brq_selected_item_actions[25] = {
    brq_item_hit, brq_hit_new_target,
    brq_restore_vitality_and_hit_area, brq_restore_vitality_and_hit_area,
    brq_item_hit, brq_item_hit,
    brq_apply_status_01, brq_apply_status_02,
    brq_apply_status_04, brq_apply_status_08,
    brq_apply_status_10, brq_apply_status_20,
    brq_apply_status_40, brq_convert_target_to_flesh,
    brq_restore_and_warp, brq_warp_random_room,
    brq_warp_to_floor_item, brq_start_item_timer,
    brq_item_hit, brq_reduce_to_one_hp,
    brq_launch_item, brq_item_hit,
    brq_item_hit, brq_warp_to_marked_exit,
    brq_use_target_action
};

BrqItemAction g_brq_weapon_hit_actions[29] = {
    brq_item_hit, brq_item_hit,
    brq_item_hit, brq_item_hit,
    brq_item_hit, brq_item_hit,
    brq_item_hit, brq_item_hit,
    brq_item_hit, brq_item_hit,
    brq_item_hit, brq_item_hit,
    brq_directed_hit, brq_item_hit,
    brq_start_delayed_hit, brq_hit_next_target,
    brq_start_spread_hit, brq_item_hit,
    brq_item_hit, brq_item_hit,
    brq_area_hit, brq_roll_item_failure,
    brq_item_hit, brq_item_hit,
    brq_item_hit, brq_item_hit,
    brq_item_hit, brq_item_hit,
    brq_item_hit
};

BrqItemAction g_brq_secondary_hit_actions[27] = {
    brq_item_hit, brq_item_hit,
    brq_item_hit, brq_item_hit,
    brq_item_hit, brq_item_hit,
    brq_item_hit, brq_roll_weak_hit,
    brq_roll_medium_hit, brq_roll_light_hit,
    brq_roll_area_attack, brq_roll_strong_hit,
    brq_roll_heavy_hit, brq_roll_heavy_hit_b,
    brq_roll_heavy_hit_c, brq_item_hit,
    brq_lower_stat_26, brq_item_hit,
    brq_halve_target_hp, brq_consume_status_10,
    brq_roll_strong_hit_b, brq_item_hit,
    brq_item_hit, brq_roll_heavy_hit_d,
    brq_item_hit, brq_item_hit,
    brq_item_hit
};

BrqItemAction g_brq_target_item_actions[25] = {
    brq_heal_and_cure, brq_modify_stat_24,
    brq_modify_stat_26, brq_modify_both,
    brq_modify_stat_24, brq_modify_stat_26,
    brq_raise_both, brq_lower_both,
    brq_raise_stat_24, brq_raise_stat_26,
    brq_raise_both_b, brq_raise_both_twice,
    brq_choose_status_02_20, brq_choose_status_04_01,
    brq_choose_status_08_20, brq_inflict_status_40,
    brq_inflict_random_status, brq_restore_hp,
    brq_apply_item_to_target, brq_item_hit,
    brq_item_hit, brq_invert_hp,
    brq_duplicate_enemy, brq_raise_stat_24_three,
    brq_apply_stored_item
};

/* X/Z offsets on the first two rings of the 128-unit grid. */
Fixed32 g_brq_spawn_offsets[24][2] = {
    { 0, -0x800000 }, { 0x800000, -0x800000 }, { 0x800000, 0 },
    { 0x800000, 0x800000 }, { 0, 0x800000 }, { -0x800000, 0x800000 },
    { -0x800000, 0 }, { -0x800000, -0x800000 }, { 0, -0x1000000 },
    { 0x800000, -0x1000000 }, { 0x1000000, -0x1000000 }, { 0x1000000, -0x800000 },
    { 0x1000000, 0 }, { 0x1000000, 0x800000 }, { 0x1000000, 0x1000000 },
    { 0x800000, 0x1000000 }, { 0, 0x1000000 }, { -0x800000, 0x1000000 },
    { -0x1000000, 0x1000000 }, { -0x1000000, 0x800000 }, { -0x1000000, 0 },
    { -0x1000000, -0x800000 }, { -0x1000000, -0x1000000 }, { -0x800000, -0x1000000 }
};

BrqItemAction g_brq_thrown_trap_actions[24] = {
    brq_item_hit, brq_item_hit,
    brq_item_hit, brq_item_hit,
    brq_item_hit, brq_item_hit,
    brq_item_hit, brq_item_hit,
    brq_item_hit, brq_item_hit,
    brq_item_hit, brq_item_hit,
    brq_item_hit, brq_item_hit,
    brq_item_hit, brq_item_hit,
    brq_item_hit, brq_consume_on_target,
    brq_item_hit, brq_item_hit,
    brq_item_hit, brq_item_hit,
    brq_item_hit, brq_item_hit
};

BrqItemAction g_brq_floor_trap_actions[22] = {
    (BrqItemAction)brq_trap_vitals, brq_trap_strike,
    brq_trap_blast, brq_trap_room_blast,
    brq_trap_burst_01, brq_trap_burst_02,
    brq_trap_burst_04, brq_trap_status_02,
    brq_trap_status_08, brq_trap_status_10,
    brq_trap_all_status, brq_trap_toggle_item,
    brq_trap_knockback, brq_trap_warp,
    brq_trap_equipment_level, brq_trap_transform_item,
    brq_trap_scatter_inventory, brq_trap_add_or_remove_item,
    brq_trap_remove_item, brq_reverse_floor_traps,
    brq_trap_raise_limit, brq_trap_status_20
};

/* Trap notice modes. The caller indexes from one, using a base two bytes earlier. */
Uint16 g_brqTrapNoticeModes[22] = {
    0, 0, 1, 2, 1, 1, 1, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0
};
