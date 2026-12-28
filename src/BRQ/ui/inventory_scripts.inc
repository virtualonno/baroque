/* Inventory event VM state, command programs. */
#include "saturn/types.h"

extern void brq_remove_selection(void);
extern void brq_draw_inventory_stats(void);
extern void brq_setup_inventory_display(void);
extern void brq_restore_item_display(void);
extern void brq_suspend_item_overlay(void);
extern void brq_clear_item_action_byte(void);
extern void brq_browse_inventory(void);
extern void brq_check_item_launch(void);
extern void brq_prepare_item_launch(void);
extern void brq_select_item_category(void);
extern void brq_tick_item_message(void);
extern void brq_clear_inventory_marks(void);
extern void brq_use_lethal_item(void);
extern void brq_apply_item_status(void);
extern void brq_identify_selected_item(void);
extern void brq_prepare_equipment_change(void);
extern void brq_mark_selected_item(void);
extern void brq_finish_item_action_with_sound(void);
extern void brq_item_prompt_392(void);
extern void brq_item_prompt_384(void);
extern void brq_item_prompt_3ac(void);
extern void brq_finish_item_action(void);
extern void brq_reset_item_119(void);
extern void brq_reset_item_30f(void);
extern void brq_remove_item_11a(void);
extern void brq_remove_item_312(void);
extern void brq_remove_item_40d(void);
extern void brq_draw_item_prompt(void);
extern void brq_read_selected_item_flags(void);
extern void brq_use_vitality_limit_item(void);
extern void brq_use_hp_limit_item(void);
extern void brq_draw_timed_item_prompt(void);
extern void brq_use_status_item_10(void);
extern void brq_set_item_use_mode(void);
extern void brq_dispatch_item_result(void);
extern void brq_launch_selected_item(void);
extern void brq_item_failure_notice(void);
extern void brq_use_unmasked_item(void);
extern void brq_draw_item_notice(void);
extern void brq_transform_selection(void);
extern void brq_finish_selection(void);
extern void brq_prepare_item_dispatch(void);
extern void brq_dispatch_selected_item(void);
extern void brq_use_on_weapon(void);
extern void brq_use_on_armor(void);
extern void brq_cycle_negative_items(void);
extern void brq_cycle_unidentified_items(void);
extern void brq_cycle_equipment_flags(void);
extern void brq_cycle_item_levels(void);
extern void brq_use_matching_status_item(void);
extern void brq_show_selected_item_name(void);
extern void brq_choose_item_target(void);
extern void brq_apply_selected_attribute(void);
extern void brq_remove_and_restore_cursor(void);
extern void brq_adjust_item_cursor(void);
extern void brq_start_area_item(void);
extern void brq_finish_area_item(void);
extern void brq_place_selected_item(void);
extern void brq_finish_item_placement(void);
extern void brq_prepare_item_action(void);
extern void brq_run_item_action(void);
extern void brq_spend_item_charge(void);
extern void brq_identify_next_item(void);
extern void brq_show_identification_end(void);
extern void brq_choose_attribute_target(void);
extern void brq_resolve_attribute_pair(void);
extern void brq_classify_attribute_pair(void);
extern void brq_split_item_attribute(void);
extern void brq_identify_overlay_slot(void);
extern void brq_equip_attribute(void);
extern void brq_identify_cursor_slot(void);
extern void brq_show_embedded_item(void);
extern void brq_clear_item_script_result(void);
extern void brq_apply_equipped_attribute(void);
extern void brq_exchange_item_attribute(void);
extern void brq_reveal_attribute_item(void);
extern void brq_merge_attributes(void);
extern void brq_copy_attributes(void);
extern void brq_restore_item_payload(void);
extern void brq_discard_selected_item(void);
extern void brq_show_selection_notice(void);
extern void brq_give_selected_item(void);
extern Uint8 g_brq_item_choice;
extern Uint8 g_brq_item_script_result;
extern Uint8 g_brq_item_script_selection;
extern Uint8 g_brq_item_identified;
extern Uint8 g_brq_item_use_mode;

/* The VM advances by one longword per opcode or operand. */
#define CALL(fn) 0, (Uint32)(fn)
#define JUMP(pc) 1, (Uint32)(pc)
#define BRANCH(sel) 2, (Uint32)&(sel)
#define WAIT(fn) 3, (Uint32)(fn)
#define END 4
#define SELECT(sel, n) 5, (Uint32)&(sel), n

extern Uint32 g_brq_script_open[];
extern Uint32 g_brq_script_close[];
extern Uint32 g_brq_script_browse[];
extern Uint32 g_brq_script_launch_check[];
extern Uint32 g_brq_script_category[];
extern Uint32 g_brq_script_prepare_launch[];
extern Uint32 g_brq_script_launch_result[];
extern Uint32 g_brq_script_change_equipment[];
extern Uint32 g_brq_script_equipment_choice[];
extern Uint32 g_brq_script_equipment_result[];
extern Uint32 g_brq_script_equip_check[];
extern Uint32 g_brq_script_equip_known[];
extern Uint32 g_brq_script_equip_identify[];
extern Uint32 g_brq_script_equip_finish[];
extern Uint32 g_brq_script_prompt_3ac[];
extern Uint32 g_brq_script_prompt_392[];
extern Uint32 g_brq_script_prompt_384[];
extern Uint32 g_brq_script_draw_prompt[];
extern Uint32 g_brq_script_recovery_check[];
extern Uint32 g_brq_script_recovery_identify[];
extern Uint32 g_brq_script_recovery_apply[];
extern Uint32 g_brq_script_recovery_timed[];
extern Uint32 g_brq_script_refresh_stats[];
extern Uint32 g_brq_script_use_start[];
extern Uint32 g_brq_script_use_check[];
extern Uint32 g_brq_script_use_identify[];
extern Uint32 g_brq_script_use_mode[];
extern Uint32 g_brq_script_use_result[];
extern Uint32 g_brq_script_clear_marks[];
extern Uint32 g_brq_script_resolve_result[];
extern Uint32 g_brq_script_launch[];
extern Uint32 g_brq_script_failure[];
extern Uint32 g_brq_script_dispatch_start[];
extern Uint32 g_brq_script_dispatch_identify[];
extern Uint32 g_brq_script_dispatch[];
extern Uint32 g_brq_script_equipment_pair[];
extern Uint32 g_brq_script_negative_loop[];
extern Uint32 g_brq_script_identify_loop[];
extern Uint32 g_brq_script_flags_loop[];
extern Uint32 g_brq_script_level_loop[];
extern Uint32 g_brq_script_show_name[];
extern Uint32 g_brq_script_status_loop[];
extern Uint32 g_brq_script_target[];
extern Uint32 g_brq_script_apply_attribute[];
extern Uint32 g_brq_script_target_check[];
extern Uint32 g_brq_script_target_identify[];
extern Uint32 g_brq_script_target_result[];
extern Uint32 g_brq_script_retry_target[];
extern Uint32 g_brq_script_target_message[];
extern Uint32 g_brq_script_target_identify_loop[];
extern Uint32 g_brq_script_adjust_cursor[];
extern Uint32 g_brq_script_remove_restore[];
extern Uint32 g_brq_script_area_start[];
extern Uint32 g_brq_script_area_check[];
extern Uint32 g_brq_script_area_identify[];
extern Uint32 g_brq_script_area_finish[];
extern Uint32 g_brq_script_area_message[];
extern Uint32 g_brq_script_place[];
extern Uint32 g_brq_script_place_check[];
extern Uint32 g_brq_script_place_identify[];
extern Uint32 g_brq_script_place_finish[];
extern Uint32 g_brq_script_place_message[];
extern Uint32 g_brq_script_action_start[];
extern Uint32 g_brq_script_action_identify[];
extern Uint32 g_brq_script_action_mode[];
extern Uint32 g_brq_script_action_run[];
extern Uint32 g_brq_script_action_message[];
extern Uint32 g_brq_script_identify_next[];
extern Uint32 g_brq_script_identify_end[];
extern Uint32 g_brq_script_charge_close[];
extern Uint32 g_brq_script_charge_return[];
extern Uint32 g_brq_script_attribute_target[];
extern Uint32 g_brq_script_resolve_pair[];
extern Uint32 g_brq_script_pair_check[];
extern Uint32 g_brq_script_pair_identify[];
extern Uint32 g_brq_script_pair_action[];
extern Uint32 g_brq_script_identify_overlay[];
extern Uint32 g_brq_script_split_attribute[];
extern Uint32 g_brq_script_classify_pair[];
extern Uint32 g_brq_script_equip_attribute[];
extern Uint32 g_brq_script_apply_equipped[];
extern Uint32 g_brq_script_reveal[];
extern Uint32 g_brq_script_exchange[];
extern Uint32 g_brq_script_identify_cursor[];
extern Uint32 g_brq_script_merge[];
extern Uint32 g_brq_script_embedded[];
extern Uint32 g_brq_script_clear_byte[];
extern Uint32 g_brq_script_copy[];
extern Uint32 g_brq_script_restore_payload[];
extern Uint32 g_brq_script_selection_notice[];
extern Uint32 g_brq_script_discard[];
extern Uint32 g_brq_script_retry_pair[];
extern Uint32 g_brq_script_give[];
extern Uint32 g_brq_script_give_message[];

Uint32 g_brq_script_open[] = {
    CALL(brq_suspend_item_overlay),
    CALL(brq_setup_inventory_display),
    JUMP(g_brq_script_browse)
};

Uint32 g_brq_script_close[] = {
    CALL(brq_suspend_item_overlay),
    CALL(brq_restore_item_display),
    END
};

Uint32 g_brq_script_browse[] = {
    CALL(brq_clear_item_action_byte),
    WAIT(brq_browse_inventory),
    BRANCH(g_brq_item_use_mode),
        (Uint32)g_brq_script_close,
        (Uint32)g_brq_script_launch_check,
        (Uint32)g_brq_script_browse
};

Uint32 g_brq_script_launch_check[] = {
    WAIT(brq_check_item_launch),
    BRANCH(g_brq_item_choice),
        (Uint32)g_brq_script_category,
        (Uint32)g_brq_script_prepare_launch,
        (Uint32)g_brq_script_prepare_launch,
        (Uint32)g_brq_script_browse
};

Uint32 g_brq_script_category[] = {
    CALL(brq_select_item_category),
    BRANCH(g_brq_item_use_mode),
        (Uint32)g_brq_script_change_equipment,
        (Uint32)g_brq_script_recovery_check,
        (Uint32)g_brq_script_use_start,
        (Uint32)g_brq_script_dispatch_start,
        (Uint32)g_brq_script_target,
        (Uint32)g_brq_script_area_start,
        (Uint32)g_brq_script_place,
        (Uint32)g_brq_script_action_start,
        (Uint32)g_brq_script_attribute_target,
        (Uint32)g_brq_script_give
};

Uint32 g_brq_script_prepare_launch[] = {
    CALL(brq_prepare_item_launch),
    BRANCH(g_brq_item_use_mode),
        (Uint32)g_brq_script_launch_result,
        (Uint32)g_brq_script_prompt_392,
        (Uint32)g_brq_script_prompt_384,
        (Uint32)g_brq_script_browse
};

Uint32 g_brq_script_launch_result[] = {
    SELECT(g_brq_item_script_selection, 6),
        (Uint32)brq_finish_item_action,
        (Uint32)brq_reset_item_119,
        (Uint32)brq_remove_item_11a,
        (Uint32)brq_reset_item_30f,
        (Uint32)brq_remove_item_312,
        (Uint32)brq_remove_item_40d,
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_close)
};

Uint32 g_brq_script_change_equipment[] = {
    CALL(brq_prepare_equipment_change),
    BRANCH(g_brq_item_use_mode),
        (Uint32)g_brq_script_prompt_3ac,
        (Uint32)g_brq_script_equipment_choice,
        (Uint32)g_brq_script_equip_check
};

Uint32 g_brq_script_equipment_choice[] = {
    BRANCH(g_brq_item_script_selection),
        (Uint32)g_brq_script_equipment_result,
        (Uint32)g_brq_script_prompt_392,
        (Uint32)g_brq_script_prompt_384
};

Uint32 g_brq_script_equipment_result[] = {
    SELECT(g_brq_item_script_result, 6),
        (Uint32)brq_finish_item_action_with_sound,
        (Uint32)brq_reset_item_119,
        (Uint32)brq_remove_item_11a,
        (Uint32)brq_reset_item_30f,
        (Uint32)brq_remove_item_312,
        (Uint32)brq_remove_item_40d,
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_browse)
};

Uint32 g_brq_script_equip_check[] = {
    BRANCH(g_brq_item_script_selection),
        (Uint32)g_brq_script_equip_known,
        (Uint32)g_brq_script_prompt_392,
        (Uint32)g_brq_script_prompt_384
};

Uint32 g_brq_script_equip_known[] = {
    BRANCH(g_brq_item_identified),
        (Uint32)g_brq_script_equip_identify,
        (Uint32)g_brq_script_equip_finish
};

Uint32 g_brq_script_equip_identify[] = {
    CALL(brq_identify_selected_item),
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_equip_finish)
};

Uint32 g_brq_script_equip_finish[] = {
    SELECT(g_brq_item_script_result, 6),
        (Uint32)brq_finish_item_action,
        (Uint32)brq_reset_item_119,
        (Uint32)brq_remove_item_11a,
        (Uint32)brq_reset_item_30f,
        (Uint32)brq_remove_item_312,
        (Uint32)brq_remove_item_40d,
    WAIT(brq_tick_item_message),
    CALL(brq_mark_selected_item),
    BRANCH(g_brq_item_script_selection),
        (Uint32)g_brq_script_browse,
        (Uint32)g_brq_script_draw_prompt
};

Uint32 g_brq_script_prompt_3ac[] = {
    CALL(brq_item_prompt_3ac),
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_browse)
};

Uint32 g_brq_script_prompt_392[] = {
    CALL(brq_item_prompt_392),
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_browse)
};

Uint32 g_brq_script_prompt_384[] = {
    CALL(brq_item_prompt_384),
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_browse)
};

Uint32 g_brq_script_draw_prompt[] = {
    CALL(brq_draw_item_prompt),
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_browse)
};

Uint32 g_brq_script_recovery_check[] = {
    CALL(brq_read_selected_item_flags),
    BRANCH(g_brq_item_identified),
        (Uint32)g_brq_script_recovery_identify,
        (Uint32)g_brq_script_recovery_apply
};

Uint32 g_brq_script_recovery_identify[] = {
    CALL(brq_identify_selected_item),
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_recovery_apply)
};

Uint32 g_brq_script_recovery_apply[] = {
    SELECT(g_brq_item_use_mode, 2),
        (Uint32)brq_use_vitality_limit_item,
        (Uint32)brq_use_hp_limit_item,
    BRANCH(g_brq_item_script_selection),
        (Uint32)g_brq_script_refresh_stats,
        (Uint32)g_brq_script_recovery_timed
};

Uint32 g_brq_script_recovery_timed[] = {
    WAIT(brq_tick_item_message),
    CALL(brq_draw_timed_item_prompt),
    WAIT(brq_tick_item_message),
    CALL(brq_use_status_item_10),
    JUMP(g_brq_script_refresh_stats)
};

Uint32 g_brq_script_refresh_stats[] = {
    CALL(brq_draw_inventory_stats),
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_browse)
};

Uint32 g_brq_script_use_start[] = {
    CALL(brq_set_item_use_mode),
    BRANCH(g_brq_item_use_mode),
        (Uint32)g_brq_script_use_check,
        (Uint32)g_brq_script_use_check,
        (Uint32)g_brq_script_failure
};

Uint32 g_brq_script_use_check[] = {
    BRANCH(g_brq_item_identified),
        (Uint32)g_brq_script_use_identify,
        (Uint32)g_brq_script_use_mode
};

Uint32 g_brq_script_use_identify[] = {
    CALL(brq_identify_selected_item),
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_use_mode)
};

Uint32 g_brq_script_use_mode[] = {
    BRANCH(g_brq_item_use_mode),
        (Uint32)g_brq_script_use_result,
        (Uint32)g_brq_script_launch
};

Uint32 g_brq_script_use_result[] = {
    CALL(brq_dispatch_item_result),
    WAIT(brq_tick_item_message),
    BRANCH(g_brq_item_script_result),
        (Uint32)g_brq_script_resolve_result,
        (Uint32)g_brq_script_resolve_result,
        (Uint32)g_brq_script_resolve_result,
        (Uint32)g_brq_script_resolve_result,
        (Uint32)g_brq_script_resolve_result,
        (Uint32)g_brq_script_resolve_result,
        (Uint32)g_brq_script_clear_marks
};

Uint32 g_brq_script_clear_marks[] = {
    CALL(brq_clear_inventory_marks),
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_resolve_result)
};

Uint32 g_brq_script_resolve_result[] = {
    SELECT(g_brq_item_script_result, 7),
        (Uint32)brq_finish_selection,
        (Uint32)brq_draw_item_notice,
        (Uint32)brq_use_unmasked_item,
        (Uint32)brq_use_lethal_item,
        (Uint32)brq_apply_item_status,
        (Uint32)brq_transform_selection,
        (Uint32)brq_use_unmasked_item,
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_browse)
};

Uint32 g_brq_script_launch[] = {
    CALL(brq_launch_selected_item),
    JUMP(g_brq_script_close)
};

Uint32 g_brq_script_failure[] = {
    CALL(brq_item_failure_notice),
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_browse)
};

Uint32 g_brq_script_dispatch_start[] = {
    CALL(brq_prepare_item_dispatch),
    BRANCH(g_brq_item_identified),
        (Uint32)g_brq_script_dispatch_identify,
        (Uint32)g_brq_script_dispatch
};

Uint32 g_brq_script_dispatch_identify[] = {
    CALL(brq_identify_selected_item),
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_dispatch)
};

Uint32 g_brq_script_dispatch[] = {
    CALL(brq_dispatch_selected_item),
    WAIT(brq_tick_item_message),
    BRANCH(g_brq_item_use_mode),
        (Uint32)g_brq_script_browse,
        (Uint32)g_brq_script_equipment_pair,
        (Uint32)g_brq_script_negative_loop,
        (Uint32)g_brq_script_identify_loop,
        (Uint32)g_brq_script_flags_loop,
        (Uint32)g_brq_script_level_loop,
        (Uint32)g_brq_script_show_name,
        (Uint32)g_brq_script_status_loop,
        (Uint32)g_brq_script_close
};

Uint32 g_brq_script_equipment_pair[] = {
    CALL(brq_use_on_weapon),
    WAIT(brq_tick_item_message),
    CALL(brq_use_on_armor),
    WAIT(brq_tick_item_message),
    CALL(brq_remove_selection),
    JUMP(g_brq_script_browse)
};

Uint32 g_brq_script_negative_loop[] = {
    CALL(brq_cycle_negative_items),
    WAIT(brq_tick_item_message),
    BRANCH(g_brq_item_script_selection),
        (Uint32)g_brq_script_browse,
        (Uint32)g_brq_script_negative_loop
};

Uint32 g_brq_script_identify_loop[] = {
    CALL(brq_cycle_unidentified_items),
    WAIT(brq_tick_item_message),
    BRANCH(g_brq_item_script_selection),
        (Uint32)g_brq_script_browse,
        (Uint32)g_brq_script_identify_loop
};

Uint32 g_brq_script_flags_loop[] = {
    CALL(brq_cycle_equipment_flags),
    WAIT(brq_tick_item_message),
    BRANCH(g_brq_item_script_selection),
        (Uint32)g_brq_script_browse,
        (Uint32)g_brq_script_flags_loop
};

Uint32 g_brq_script_level_loop[] = {
    CALL(brq_cycle_item_levels),
    WAIT(brq_tick_item_message),
    BRANCH(g_brq_item_script_selection),
        (Uint32)g_brq_script_browse,
        (Uint32)g_brq_script_level_loop
};

Uint32 g_brq_script_show_name[] = {
    CALL(brq_show_selected_item_name),
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_resolve_pair)
};

Uint32 g_brq_script_status_loop[] = {
    CALL(brq_use_matching_status_item),
    WAIT(brq_tick_item_message),
    BRANCH(g_brq_item_script_selection),
        (Uint32)g_brq_script_status_loop,
        (Uint32)g_brq_script_browse
};

Uint32 g_brq_script_target[] = {
    WAIT(brq_choose_item_target),
    BRANCH(g_brq_item_use_mode),
        (Uint32)g_brq_script_launch_check,
        (Uint32)g_brq_script_apply_attribute,
        (Uint32)g_brq_script_target
};

Uint32 g_brq_script_apply_attribute[] = {
    CALL(brq_apply_selected_attribute),
    BRANCH(g_brq_item_script_selection),
        (Uint32)g_brq_script_target_check,
        (Uint32)g_brq_script_retry_target
};

Uint32 g_brq_script_target_check[] = {
    BRANCH(g_brq_item_identified),
        (Uint32)g_brq_script_target_identify,
        (Uint32)g_brq_script_target_result
};

Uint32 g_brq_script_target_identify[] = {
    CALL(brq_identify_selected_item),
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_target_result)
};

Uint32 g_brq_script_target_result[] = {
    BRANCH(g_brq_item_script_result),
        (Uint32)g_brq_script_remove_restore,
        (Uint32)g_brq_script_target_identify_loop,
        (Uint32)g_brq_script_target_message
};

Uint32 g_brq_script_retry_target[] = {
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_target)
};

Uint32 g_brq_script_target_message[] = {
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_remove_restore)
};

Uint32 g_brq_script_target_identify_loop[] = {
    CALL(brq_cycle_unidentified_items),
    WAIT(brq_tick_item_message),
    BRANCH(g_brq_item_script_selection),
        (Uint32)g_brq_script_adjust_cursor,
        (Uint32)g_brq_script_target_identify_loop
};

Uint32 g_brq_script_adjust_cursor[] = {
    CALL(brq_adjust_item_cursor),
    JUMP(g_brq_script_browse)
};

Uint32 g_brq_script_remove_restore[] = {
    CALL(brq_remove_and_restore_cursor),
    JUMP(g_brq_script_browse)
};

Uint32 g_brq_script_area_start[] = {
    CALL(brq_start_area_item),
    BRANCH(g_brq_item_use_mode),
        (Uint32)g_brq_script_browse,
        (Uint32)g_brq_script_area_check,
        (Uint32)g_brq_script_area_message
};

Uint32 g_brq_script_area_check[] = {
    BRANCH(g_brq_item_identified),
        (Uint32)g_brq_script_area_identify,
        (Uint32)g_brq_script_area_finish
};

Uint32 g_brq_script_area_identify[] = {
    CALL(brq_identify_selected_item),
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_area_finish)
};

Uint32 g_brq_script_area_finish[] = {
    CALL(brq_finish_area_item),
    JUMP(g_brq_script_close)
};

Uint32 g_brq_script_area_message[] = {
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_browse)
};

Uint32 g_brq_script_place[] = {
    CALL(brq_place_selected_item),
    BRANCH(g_brq_item_use_mode),
        (Uint32)g_brq_script_place_message,
        (Uint32)g_brq_script_place_check
};

Uint32 g_brq_script_place_check[] = {
    BRANCH(g_brq_item_identified),
        (Uint32)g_brq_script_place_identify,
        (Uint32)g_brq_script_place_finish
};

Uint32 g_brq_script_place_identify[] = {
    CALL(brq_identify_selected_item),
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_place_finish)
};

Uint32 g_brq_script_place_finish[] = {
    CALL(brq_finish_item_placement),
    JUMP(g_brq_script_close)
};

Uint32 g_brq_script_place_message[] = {
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_browse)
};

Uint32 g_brq_script_action_start[] = {
    CALL(brq_prepare_item_action),
    BRANCH(g_brq_item_identified),
        (Uint32)g_brq_script_action_identify,
        (Uint32)g_brq_script_action_mode
};

Uint32 g_brq_script_action_identify[] = {
    CALL(brq_identify_selected_item),
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_action_mode)
};

Uint32 g_brq_script_action_mode[] = {
    BRANCH(g_brq_item_use_mode),
        (Uint32)g_brq_script_action_run,
        (Uint32)g_brq_script_charge_close,
        (Uint32)g_brq_script_browse
};

Uint32 g_brq_script_action_run[] = {
    CALL(brq_run_item_action),
    BRANCH(g_brq_item_script_selection),
        (Uint32)g_brq_script_action_message,
        (Uint32)g_brq_script_identify_next,
        (Uint32)g_brq_script_charge_close,
        (Uint32)g_brq_script_identify_end
};

Uint32 g_brq_script_action_message[] = {
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_charge_return)
};

Uint32 g_brq_script_identify_next[] = {
    WAIT(brq_tick_item_message),
    CALL(brq_identify_next_item),
    BRANCH(g_brq_item_script_result),
        (Uint32)g_brq_script_charge_return,
        (Uint32)g_brq_script_identify_next
};

Uint32 g_brq_script_identify_end[] = {
    WAIT(brq_tick_item_message),
    CALL(brq_show_identification_end),
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_charge_return)
};

Uint32 g_brq_script_charge_close[] = {
    CALL(brq_spend_item_charge),
    JUMP(g_brq_script_close)
};

Uint32 g_brq_script_charge_return[] = {
    CALL(brq_spend_item_charge),
    JUMP(g_brq_script_browse)
};

Uint32 g_brq_script_attribute_target[] = {
    WAIT(brq_choose_attribute_target),
    BRANCH(g_brq_item_use_mode),
        (Uint32)g_brq_script_launch_check,
        (Uint32)g_brq_script_resolve_pair,
        (Uint32)g_brq_script_attribute_target
};

Uint32 g_brq_script_resolve_pair[] = {
    CALL(brq_resolve_attribute_pair),
    BRANCH(g_brq_item_script_selection),
        (Uint32)g_brq_script_retry_pair,
        (Uint32)g_brq_script_pair_check,
        (Uint32)g_brq_script_pair_check,
        (Uint32)g_brq_script_pair_check
};

Uint32 g_brq_script_pair_check[] = {
    BRANCH(g_brq_item_identified),
        (Uint32)g_brq_script_pair_identify,
        (Uint32)g_brq_script_pair_action
};

Uint32 g_brq_script_pair_identify[] = {
    CALL(brq_identify_selected_item),
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_pair_action)
};

Uint32 g_brq_script_pair_action[] = {
    BRANCH(g_brq_item_script_selection),
        (Uint32)g_brq_script_browse,
        (Uint32)g_brq_script_classify_pair,
        (Uint32)g_brq_script_split_attribute,
        (Uint32)g_brq_script_identify_overlay
};

Uint32 g_brq_script_identify_overlay[] = {
    CALL(brq_identify_overlay_slot),
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_selection_notice)
};

Uint32 g_brq_script_split_attribute[] = {
    CALL(brq_split_item_attribute),
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_discard)
};

Uint32 g_brq_script_classify_pair[] = {
    CALL(brq_classify_attribute_pair),
    BRANCH(g_brq_item_script_result),
        (Uint32)g_brq_script_equip_attribute,
        (Uint32)g_brq_script_apply_equipped,
        (Uint32)g_brq_script_reveal,
        (Uint32)g_brq_script_exchange,
        (Uint32)g_brq_script_identify_cursor,
        (Uint32)g_brq_script_merge,
        (Uint32)g_brq_script_embedded,
        (Uint32)g_brq_script_clear_byte,
        (Uint32)g_brq_script_copy
};

Uint32 g_brq_script_equip_attribute[] = {
    CALL(brq_equip_attribute),
    BRANCH(g_brq_item_script_selection),
        (Uint32)g_brq_script_restore_payload,
        (Uint32)g_brq_script_discard
};

Uint32 g_brq_script_apply_equipped[] = {
    CALL(brq_apply_equipped_attribute),
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_discard)
};

Uint32 g_brq_script_reveal[] = {
    CALL(brq_reveal_attribute_item),
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_selection_notice)
};

Uint32 g_brq_script_exchange[] = {
    CALL(brq_exchange_item_attribute),
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_selection_notice)
};

Uint32 g_brq_script_identify_cursor[] = {
    CALL(brq_identify_cursor_slot),
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_selection_notice)
};

Uint32 g_brq_script_merge[] = {
    CALL(brq_merge_attributes),
    JUMP(g_brq_script_discard)
};

Uint32 g_brq_script_embedded[] = {
    CALL(brq_show_embedded_item),
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_selection_notice)
};

Uint32 g_brq_script_clear_byte[] = {
    CALL(brq_clear_item_script_result),
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_selection_notice)
};

Uint32 g_brq_script_copy[] = {
    CALL(brq_copy_attributes),
    BRANCH(g_brq_item_script_selection),
        (Uint32)g_brq_script_restore_payload,
        (Uint32)g_brq_script_discard
};

Uint32 g_brq_script_restore_payload[] = {
    CALL(brq_restore_item_payload),
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_browse)
};

Uint32 g_brq_script_selection_notice[] = {
    CALL(brq_show_selection_notice),
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_discard)
};

Uint32 g_brq_script_discard[] = {
    CALL(brq_discard_selected_item),
    JUMP(g_brq_script_browse)
};

Uint32 g_brq_script_retry_pair[] = {
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_attribute_target)
};

Uint32 g_brq_script_give[] = {
    CALL(brq_give_selected_item),
    BRANCH(g_brq_item_use_mode),
        (Uint32)g_brq_script_give_message,
        (Uint32)g_brq_script_close
};

Uint32 g_brq_script_give_message[] = {
    WAIT(brq_tick_item_message),
    JUMP(g_brq_script_browse)
};
