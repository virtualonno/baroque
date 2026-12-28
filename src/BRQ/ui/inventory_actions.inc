/* Result handlers, consumables and selected-item operations. */
#include "baroque/brq_object.h"

/* The result dispatcher calls both parameterless and slot handlers. */
typedef BrqItemResultFn ItemResult;
typedef void (*SlotAction)(BrqInventorySlot *slot);

extern void brq_transform_item(BrqInventorySlot *slot);
extern void brq_use_healing_item(BrqInventorySlot *slot);
extern void brq_transform_matching_item(BrqInventorySlot *source);
extern void brq_restore_saved_item(BrqInventorySlot *slot);
extern void brq_transform_unique_item(BrqInventorySlot *slot);
extern void brq_roll_item_recovery(void);
extern void brq_roll_transform_mode(BrqInventorySlot *slot);
extern void brq_roll_mass_transformation(BrqInventorySlot *slot);
extern void brq_transform_item_mode_3(BrqInventorySlot *slot);
extern void brq_transform_item_mode_4(BrqInventorySlot *slot);
extern void brq_restore_item_fields(BrqInventorySlot *slot);
extern void brq_use_wake_item(void);
extern void brq_transform_by_count(BrqInventorySlot *slot);
extern void brq_distribute_random_item(BrqInventorySlot *source);
extern void brq_remove_item_with_notice(void);
extern void brq_item_failure_notice(void);
extern void brq_use_full_restore(BrqInventorySlot *slot);
extern void brq_consume_weapon_item(BrqInventorySlot *slot);
extern void brq_consume_armor_item(BrqInventorySlot *slot);
extern void brq_check_equipment_targets(void);
extern void brq_use_level_up_item(void);
extern void brq_use_level_down_item(void);
extern void brq_apply_item_mode_1(BrqInventorySlot *slot);
extern void brq_apply_item_mode_2(BrqInventorySlot *slot);
extern void brq_apply_item_mode_3(BrqInventorySlot *slot);
extern void brq_apply_item_mode_4(BrqInventorySlot *slot);
extern void brq_cure_status_22(BrqInventorySlot *slot);
extern void brq_cure_status_05(BrqInventorySlot *slot);
extern void brq_cure_status_28(BrqInventorySlot *slot);
extern void brq_cure_status_40(BrqInventorySlot *slot);
extern void brq_cure_status_7f(BrqInventorySlot *slot);
extern void brq_restore_from_item(BrqInventorySlot *slot);
extern void brq_check_unknown_items(BrqInventorySlot *source);
extern void brq_start_item_cycle(void);
extern void brq_start_class_c_cycle(void);
extern void brq_invert_vitals(void);
extern void brq_consume_with_notice(void);
extern void brq_reduce_hp_to_third(void);
extern void brq_start_transformed_item_cycle(BrqInventorySlot *slot);
extern void brq_item_hp_cost_1(BrqInventorySlot *slot);
extern void brq_item_hp_cost_2(BrqInventorySlot *slot);
extern void brq_item_hp_cost_3(BrqInventorySlot *slot);
extern void brq_item_grant_element_resist(BrqInventorySlot *slot);
extern void brq_item_grant_exp_boost(BrqInventorySlot *slot);
extern void brq_item_status_7(BrqInventorySlot *slot);
extern void brq_item_status_8(BrqInventorySlot *slot);
extern void brq_item_status_9(BrqInventorySlot *slot);
extern void brq_item_status_10(BrqInventorySlot *slot);
extern void brq_item_status_11(BrqInventorySlot *slot);
extern void brq_item_status_12(BrqInventorySlot *slot);
extern void brq_item_status_13(BrqInventorySlot *slot);
extern void brq_item_status_14(BrqInventorySlot *slot);
extern void brq_item_grant_status_guard(BrqInventorySlot *slot);
extern void brq_item_grant_silence(BrqInventorySlot *slot);
extern void brq_item_leave_one_hp(BrqInventorySlot *slot);
extern void brq_item_spawn_actor(BrqInventorySlot *slot);
extern void brq_item_effect_22(BrqInventorySlot *slot);
extern void brq_item_effect_23(BrqInventorySlot *slot);
extern void brq_pay_to_identify(BrqInventorySlot *slot);
extern void brq_restore_vitality_and_hit_area(BrqObject *item, BrqObject *target);
extern void brq_restore_and_warp(BrqObject *item, BrqObject *target);
extern void brq_warp_random_room(BrqObject *item, BrqObject *target);
extern void brq_warp_to_floor_item(BrqObject *item, BrqObject *target);
extern void brq_warp_to_marked_exit(BrqObject *item, BrqObject *target);

ItemResult g_brq_item_result_actions[27] = {
    (ItemResult)brq_remove_item_with_notice, brq_use_healing_item,
    brq_transform_item, brq_transform_matching_item,
    brq_transform_item, brq_restore_saved_item,
    brq_transform_unique_item, brq_transform_item,
    brq_transform_item, brq_transform_item,
    brq_transform_item, brq_transform_item,
    brq_transform_item, brq_transform_item,
    brq_transform_item, (ItemResult)brq_roll_item_recovery,
    brq_roll_transform_mode, brq_roll_mass_transformation,
    brq_transform_item_mode_3, brq_transform_item_mode_4,
    brq_restore_item_fields, (ItemResult)brq_use_wake_item,
    (ItemResult)brq_item_failure_notice, brq_transform_item,
    brq_transform_by_count, brq_distribute_random_item,
    brq_transform_item
};

SlotAction g_brq_item_dispatch_actions[25] = {
    brq_use_full_restore, brq_consume_weapon_item,
    brq_consume_armor_item, (SlotAction)brq_check_equipment_targets,
    brq_consume_weapon_item, brq_consume_armor_item,
    (SlotAction)brq_use_level_up_item, (SlotAction)brq_use_level_down_item,
    brq_apply_item_mode_1, brq_apply_item_mode_2,
    brq_apply_item_mode_3, brq_apply_item_mode_4,
    brq_cure_status_22, brq_cure_status_05,
    brq_cure_status_28, brq_cure_status_40,
    brq_cure_status_7f, brq_restore_from_item,
    brq_check_unknown_items, (SlotAction)brq_start_item_cycle,
    (SlotAction)brq_start_class_c_cycle, (SlotAction)brq_invert_vitals,
    (SlotAction)brq_consume_with_notice, (SlotAction)brq_reduce_hp_to_third,
    brq_start_transformed_item_cycle
};

SlotAction g_brq_selected_slot_actions[25] = {
    brq_item_hp_cost_1, brq_item_hp_cost_2,
    brq_item_hp_cost_3, (SlotAction)brq_restore_vitality_and_hit_area,
    brq_item_grant_element_resist, brq_item_grant_exp_boost,
    brq_item_status_7, brq_item_status_8,
    brq_item_status_9, brq_item_status_10,
    brq_item_status_11, brq_item_status_12,
    brq_item_status_13, brq_item_status_14,
    (SlotAction)brq_restore_and_warp, (SlotAction)brq_warp_random_room,
    (SlotAction)brq_warp_to_floor_item, brq_item_grant_status_guard,
    brq_item_grant_silence, brq_item_leave_one_hp,
    brq_item_spawn_actor, brq_item_effect_22,
    brq_item_effect_23, (SlotAction)brq_warp_to_marked_exit,
    brq_pay_to_identify
};
