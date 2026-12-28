/* Message-token tables for brq_draw_message: text pointers, one substitution
 * token, and BRQ_MESSAGE_END; families cover inventory, combat, traps/status. */
#include "baroque/brq_items.h"

#define TEXT(offset) ((Uint32)BRQ_MENU_TEXT(offset))
#define INSERT BRQ_MESSAGE_INSERT

Uint32 g_brq_msg_pickup[3] = { INSERT, TEXT(0x00ac), 0 };
Uint32 g_brq_msg_inventory_full[4] = { TEXT(0x00b2), INSERT, TEXT(0x00be), 0 };
Uint32 g_brq_msg_status_item[2] = { TEXT(0x0054), 0 };
Uint32 g_brq_msg_spoil_item[3] = { INSERT, TEXT(0x0238), 0 };
Uint32 g_brq_msg_equipment_level_down[3] = { INSERT, TEXT(0x0244), 0 };
Uint32 g_brq_msg_inventory_tick[3] = { INSERT, TEXT(0x026e), 0 };
Uint32 g_brq_msg_status_expired[3] = { INSERT, TEXT(0x0212), 0 };
Uint32 g_brq_msg_equipment_progress[3] = { INSERT, TEXT(0x021e), 0 };
Uint32 g_brq_msg_trap_remove_item[3] = { INSERT, TEXT(0x0224), 0 };
Uint32 g_brq_msg_trap_spawn_item[3] = { INSERT, TEXT(0x022a), 0 };
Uint32 g_brq_msg_trap_depleted[3] = { INSERT, TEXT(0x0164), 0 };
Uint32 g_brq_msg_item_copy[3] = { INSERT, TEXT(0x024a), 0 };
Uint32 g_brq_msg_before_transform[3] = { INSERT, TEXT(0x0266), 0 };
Uint32 g_brq_msg_after_transform[3] = { INSERT, TEXT(0x0268), 0 };
Uint32 g_brq_msg_status_cleared[3] = { INSERT, TEXT(0x0250), 0 };
Uint32 g_brq_msg_purify_item[3] = { INSERT, TEXT(0x023e), 0 };
Uint32 g_brq_msg_equipment_level_up[5] = { INSERT, TEXT(0x0266), TEXT(0x0052), TEXT(0x0026), 0 };
Uint32 g_brq_msg_action_completed[3] = { INSERT, TEXT(0x02f8), 0 };
Uint32 g_brq_msg_became[3] = { INSERT, TEXT(0x0286), 0 };
Uint32 g_brq_msg_effect_received[3] = { INSERT, TEXT(0x02fc), 0 };
Uint32 g_brq_msg_player_triggered_trap[3] = { INSERT, TEXT(0x0158), 0 };
Uint32 g_brq_msg_actor_triggered_trap[3] = { INSERT, TEXT(0x015e), 0 };
Uint32 g_brq_msg_player_triggered_named_trap[4] = { TEXT(0x0154), INSERT, TEXT(0x0158), 0 };
Uint32 g_brq_msg_actor_triggered_named_trap[4] = { TEXT(0x0154), INSERT, TEXT(0x015e), 0 };
Uint32 g_brq_msg_item_effect[3] = { TEXT(0x02f2), INSERT, 0 };
Uint32 g_brq_msg_full_heal[2] = { TEXT(0x0142), 0 };
Uint32 g_brq_msg_warp_failed[2] = { TEXT(0x029c), 0 };
Uint32 g_brq_msg_status_applied[3] = { INSERT, TEXT(0x0302), 0 };
Uint32 g_brq_msg_knockback_end[2] = { TEXT(0x0308), 0 };
Uint32 g_brq_msg_low_vitality[2] = { TEXT(0x00c6), 0 };
Uint32 g_brq_msg_no_vitality[2] = { TEXT(0x00d0), 0 };
Uint32 g_brq_msg_item_hit[3] = { TEXT(0x0004), TEXT(0x002c), 0 };
Uint32 g_brq_msg_item_hit_amount[4] = { TEXT(0x0004), TEXT(0x0052), TEXT(0x0026), 0 };
Uint32 g_brq_msg_hp_gain[4] = { TEXT(0x0004), TEXT(0x0052), TEXT(0x003e), 0 };
Uint32 g_brq_msg_hp_loss[4] = { TEXT(0x0004), TEXT(0x0052), TEXT(0x0042), 0 };
Uint32 g_brq_msg_vitality_gain[4] = { TEXT(0x0008), TEXT(0x0052), TEXT(0x003e), 0 };
Uint32 g_brq_msg_vitality_loss[4] = { TEXT(0x0008), TEXT(0x0052), TEXT(0x0042), 0 };
Uint32 g_brq_msg_max_hp_gain[5] = { TEXT(0x0004), TEXT(0x0022), TEXT(0x0052), TEXT(0x003e), 0 };
Uint32 g_brq_msg_max_vitality_gain[5] = { TEXT(0x0008), TEXT(0x0022), TEXT(0x0052), TEXT(0x003e), 0 };
Uint32 g_brq_msg_stat_24_gain[4] = { TEXT(0x0012), TEXT(0x0052), TEXT(0x003e), 0 };
Uint32 g_brq_msg_stat_26_gain[4] = { TEXT(0x0016), TEXT(0x0052), TEXT(0x003e), 0 };
Uint32 g_brq_msg_stat_24_loss[4] = { TEXT(0x0012), TEXT(0x0052), TEXT(0x0042), 0 };
Uint32 g_brq_msg_stat_26_loss[4] = { TEXT(0x0016), TEXT(0x0052), TEXT(0x0042), 0 };
Uint32 g_brq_msg_max_stat_24_gain[5] = { TEXT(0x0012), TEXT(0x0022), TEXT(0x0052), TEXT(0x003e), 0 };
Uint32 g_brq_msg_max_stat_26_gain[5] = { TEXT(0x0016), TEXT(0x0022), TEXT(0x0052), TEXT(0x003e), 0 };
Uint32 g_brq_msg_stat_24_increase[3] = { TEXT(0x0012), TEXT(0x0026), 0 };
Uint32 g_brq_msg_stat_26_increase[3] = { TEXT(0x0016), TEXT(0x0026), 0 };
Uint32 g_brq_msg_hit_damage[3] = { TEXT(0x0052), TEXT(0x0046), 0 };
Uint32 g_brq_msg_prefixed_hit_damage[4] = { TEXT(0x0576), TEXT(0x0052), TEXT(0x0046), 0 };
Uint32 g_brq_msg_target_hp[4] = { TEXT(0x003a), TEXT(0x0004), TEXT(0x0052), 0 };
Uint32 g_brq_msg_miss[3] = { TEXT(0x0046), TEXT(0x00da), 0 };
Uint32 g_brq_msg_weapon_depleted[3] = { TEXT(0x05f0), TEXT(0x0274), 0 };
Uint32 g_brq_msg_alternate_hp_amount[5] = { TEXT(0x00e8), TEXT(0x0004), TEXT(0x0052), TEXT(0x004c), 0 };
Uint32 g_brq_msg_effect_amount[5] = { TEXT(0x00e0), TEXT(0x0004), TEXT(0x0052), TEXT(0x004c), 0 };
Uint32 g_brq_msg_contact_damage[2] = { TEXT(0x00f0), 0 };
Uint32 g_brq_msg_proximity_item[3] = { TEXT(0x0b12), TEXT(0x00f8), 0 };
Uint32 g_brq_msg_hit_response[3] = { TEXT(0x0aee), TEXT(0x0274), 0 };
Uint32 g_brq_msg_hp_halved[4] = { TEXT(0x003a), TEXT(0x0004), TEXT(0x0256), 0 };
Uint32 g_brq_msg_floor_items_to_patterns[2] = { TEXT(0x011a), 0 };
Uint32 g_brq_msg_absorb_item[5] = { TEXT(0x13ea), TEXT(0x0266), INSERT, TEXT(0x0260), 0 };
Uint32 g_brq_msg_transform_item[5] = { INSERT, TEXT(0x0266), TEXT(0x146c), TEXT(0x0280), 0 };
Uint32 g_brq_msg_warp_room[2] = { TEXT(0x0130), 0 };
Uint32 g_brq_msg_no_flag_set_target[2] = { TEXT(0x0188), 0 };
Uint32 g_brq_msg_no_flag_clear_target[2] = { TEXT(0x0192), 0 };
Uint32 g_brq_msg_no_level_down_target[2] = { TEXT(0x01a0), 0 };
Uint32 g_brq_msg_no_level_up_target[2] = { TEXT(0x01ae), 0 };
Uint32 g_brq_msg_no_transform_target[2] = { TEXT(0x01bc), 0 };
Uint32 g_brq_msg_no_transform_target_alt[2] = { TEXT(0x01ca), 0 };
Uint32 g_brq_msg_scatter_inventory[2] = { TEXT(0x017c), 0 };
Uint32 g_brq_msg_no_disappear_target[2] = { TEXT(0x01d8), 0 };
Uint32 g_brq_msg_trap_no_space[2] = { TEXT(0x01e4), 0 };
Uint32 g_brq_msg_trap_no_item[2] = { TEXT(0x01f0), 0 };
Uint32 g_brq_msg_traps_reversed[2] = { TEXT(0x016a), 0 };
Uint32 g_brq_msg_status_tick[2] = { TEXT(0x0206), 0 };
Uint32 g_brq_msg_slot_update[4] = { TEXT(0x010a), INSERT, TEXT(0x0110), 0 };
Uint32 g_brq_msg_slot_timer[5] = { TEXT(0x2a0a), TEXT(0x0266), INSERT, TEXT(0x0286), 0 };

/* Four prompts, each followed by its two responses. */
Uint8 *g_brq_prompt_text[12] = {
    BRQ_MENU_TEXT(0x2e60), BRQ_MENU_TEXT(0x2ea8), BRQ_MENU_TEXT(0x2ea4),
    BRQ_MENU_TEXT(0x2e6e), BRQ_MENU_TEXT(0x2ea8), BRQ_MENU_TEXT(0x2ea4),
    BRQ_MENU_TEXT(0x2e7e), BRQ_MENU_TEXT(0x2eb2), BRQ_MENU_TEXT(0x2eae),
    BRQ_MENU_TEXT(0x2e90), BRQ_MENU_TEXT(0x2eb2), BRQ_MENU_TEXT(0x2eae)
};

/* g_brq_contact_messages indexes these lists by actor type. */
Uint32 g_brq_contact_msg_0[2] = { TEXT(0x0374), 0 };
Uint32 g_brq_contact_msg_1[2] = { TEXT(0x037a), 0 };
Uint32 g_brq_contact_msg_2[2] = { TEXT(0x0332), 0 };
Uint32 g_brq_contact_msg_3[2] = { TEXT(0x035a), 0 };
Uint32 g_brq_contact_msg_4[2] = { TEXT(0x0346), 0 };
Uint32 g_brq_contact_msg_6[2] = { TEXT(0x0360), 0 };
Uint32 g_brq_contact_msg_8[2] = { TEXT(0x0350), 0 };
Uint32 g_brq_contact_msg_9[2] = { TEXT(0x030e), 0 };
Uint32 g_brq_contact_msg_10[2] = { TEXT(0x0318), 0 };
Uint32 g_brq_contact_msg_11[2] = { TEXT(0x037e), 0 };
Uint32 g_brq_contact_msg_12[2] = { TEXT(0x032c), 0 };
Uint32 g_brq_contact_msg_13[2] = { TEXT(0x0320), 0 };
Uint32 g_brq_contact_msg_14[2] = { TEXT(0x0326), 0 };
Uint32 g_brq_contact_msg_15[2] = { TEXT(0x036a), 0 };
Uint32 g_brq_contact_msg_16[2] = { TEXT(0x033c), 0 };
Uint32 g_brq_msg_insert_only[2] = { INSERT, BRQ_MESSAGE_END };
Uint32 g_brq_msg_floor_blocked_record_11[2] = { TEXT(0x2eca), 0 };
Uint32 g_brq_msg_floor_blocked_record_5[2] = { TEXT(0x2eda), 0 };
