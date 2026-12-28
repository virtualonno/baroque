#if !defined(BAROQUE_BRQ_ITEMS_H)
#define BAROQUE_BRQ_ITEMS_H

#include "baroque/sys.h"
#include "baroque/brq_player.h"
#include "baroque/brq_dungeon.h"

enum {
    BRQ_ITEM_KIND_WEAPON = 0x0100,
    BRQ_ITEM_KIND_CONSUMABLE = 0x0200,
    BRQ_ITEM_KIND_ARMOR = 0x0300,
    BRQ_ITEM_KIND_ACCESSORY = 0x0400,
    BRQ_ITEM_KIND_STATUS = 0x0500,
    BRQ_ITEM_KIND_STATUS_ALT = 0x0600,
    BRQ_ITEM_KIND_ROOM = 0x0700,
    BRQ_ITEM_KIND_TRAP = 0x0800,
    BRQ_ITEM_KIND_ATTRIBUTE = 0x0900,
    BRQ_ITEM_KIND_SPECIAL = 0x0a00,
    BRQ_ITEM_KIND_EVENT = 0x0b00,
    BRQ_ITEM_KIND_CLASS = 0x0c00,
    BRQ_ITEM_KIND_ATTRIBUTE_EMBEDDED = 0x0d00,
    BRQ_ITEM_KIND_RELIC = 0x0e00
};

enum {
    BRQ_STATUS_RANDOM_01 = 0,
    BRQ_STATUS_RANDOM_02 = 1,
    BRQ_STATUS_RANDOM_04 = 2,
    BRQ_STATUS_RANDOM_08 = 3,
    BRQ_STATUS_RANDOM_10 = 4,
    BRQ_STATUS_RANDOM_20 = 5,
    BRQ_STATUS_RANDOM_40 = 6
};

enum {
    BRQ_ITEM_CONDITION_APPLY = 0,
    BRQ_ITEM_CONDITION_REMOVE = 1,
    BRQ_ITEM_CONDITION_RESISTANCE = 2
};

enum {
    BRQ_ITEM_USE_WEAPON = 0,
    BRQ_ITEM_USE_CONSUMABLE = 1,
    BRQ_ITEM_USE_ARMOR = 2,
    BRQ_ITEM_USE_ACCESSORY = 3,
    BRQ_ITEM_USE_ATTRIBUTE = 4,
    BRQ_ITEM_USE_SPECIAL = 5,
    BRQ_ITEM_USE_EVENT = 6,
    BRQ_ITEM_USE_CLASS = 7,
    BRQ_ITEM_USE_ATTRIBUTE_EMBEDDED = 8,
    BRQ_ITEM_USE_RELIC = 9
};

enum {
    BRQ_ITEM_KEY_SPECIAL_WEAPON = 0x011a,
    BRQ_ITEM_KEY_SPECIAL_ARMOR = 0x0312,
    BRQ_ITEM_KEY_SPECIAL_ACCESSORY = 0x040d,
    BRQ_ITEM_KEY_WEAPON_PROGRESS = 0x0119,
    BRQ_ITEM_KEY_ARMOR_PROGRESS = 0x030f
};

typedef void (*BrqItemAction)(BrqObject *item, BrqObject *target);
typedef void (*BrqItemResultFn)(BrqInventorySlot *slot);
typedef void (*BrqItemTickFn)(BrqInventorySlot *slot);

typedef struct BrqItemTick {
    Uint16 key;
    BrqItemTickFn update;
} BrqItemTick;

typedef struct BrqItemCycle {
    void (*update)(void);
    Uint32 state;
    union {
        BrqInventorySlot *next;
        struct {
            Uint16 cursor, active;
        } selection;
    } work;
    Uint16 delay;
} BrqItemCycle;

/* Message lists contain text pointers, one substitution marker, and a zero
 * terminator consumed by brq_draw_message in text_renderer.c. */
#define BRQ_MESSAGE_END    0U
#define BRQ_MESSAGE_INSERT 1U
extern Uint32 g_brq_msg_item_effect[], g_brq_msg_item_hit[], g_brq_msg_item_hit_amount[], g_brq_msg_hp_gain[], g_brq_msg_hp_loss[];
extern Uint32 g_brq_msg_stat_24_gain[], g_brq_msg_stat_26_gain[], g_brq_msg_stat_24_loss[], g_brq_msg_stat_26_loss[];
extern Uint32 g_brq_msg_hit_damage[], g_brq_msg_miss[], g_brq_msg_hp_halved[];
extern Uint32 g_brq_msg_trap_remove_item[], g_brq_msg_trap_spawn_item[];
extern Uint32 g_brq_msg_trap_depleted[], g_brq_msg_trap_no_space[], g_brq_msg_trap_no_item[];
extern Uint32 g_brq_msg_player_triggered_trap[], g_brq_msg_actor_triggered_trap[];
extern Uint32 g_brq_msg_max_hp_gain[], g_brq_msg_max_vitality_gain[], g_brq_msg_traps_reversed[];
extern Uint32 brq_item_message_text(BrqInventorySlot *slot);
extern Uint16 brq_refresh_equipment(void);
extern void brq_draw_message(const Uint32 *message, Uint16 number, Uint32 text);
extern void brq_item_hit(BrqObject *item, BrqObject *target);
extern Uint32 brq_apply_status(BrqObject *target, Uint32 status);
extern void brq_clear_status(BrqObject *target, Uint32 status);
extern Uint16 brq_apply_hit(BrqObject *item, BrqObject *target, Uint32 mode,
                           Uint32 direction, Uint32 flags);
extern void brq_spawn_stat_sparks(BrqObject *target);
extern void brq_emit_hit_scatter(BrqObject *object);
typedef struct BrqEquipStats {
    Uint16 power, defense, flags, resist;
    Sint16 attack, armor, hp, vitality, luck;
} BrqEquipStats;

typedef struct BrqLevelWeight {
    Uint16 value, weight;
} BrqLevelWeight;

typedef struct BrqItemInfo {
    Uint16 *name;
    Uint16 *weights;
    Sint16 throw_power;
    BrqLevelWeight *levels;
    Uint16 *targets;
} BrqItemInfo;

extern Uint16 brq_roll_item_class(void);
extern Uint16 brq_roll_item_key(Uint16 key);
extern BrqItemInfo *brq_item_info(Uint16 key);
extern BrqInventorySlot *brq_find_item(Uint16 key, Uint32 mask);
extern BrqInventorySlot *brq_item_at_cursor(Uint16 cursor);

#define BRQ_ITEM_IDENTIFIED 0x8000UL
#define BRQ_TRAP_RADIUS     (384 * FIXED_ONE)
#define BRQ_MENU_TEXT_BASE  0x0021C000UL
#define BRQ_MENU_TEXT(offset) ((Uint8 *)BRQ_MENU_TEXT_BASE + (offset))
#define BRQ_MENU_TEXT_ADDR(offset) (BRQ_MENU_TEXT_BASE + (offset))

extern Uint16 g_brq_item_cursor, g_brq_item_cycle_delay;
extern Uint32 g_brq_equipment_effect_flags;
extern Uint8 g_brq_item_script_selection, g_brq_item_identified, g_brq_item_use_mode;
extern void brq_open_inventory(void);
extern void brq_remove_selection(void);
extern void brq_restore_item_cursor(Uint16 removed);
extern void brq_identify_item(BrqInventorySlot *slot);
extern void brq_clear_tile_rect(Uint16 left, Uint16 top, Uint16 right, Uint16 bottom);
extern void brq_set_message_number(Uint16 number);
extern void brq_show_item_message(Uint32 offset);
extern void brq_use_area_item(BrqObject *item);
extern void brq_apply_item_action(BrqObject *item, BrqObject *target);
extern BrqObject *brq_spawn_selected_item(BrqObjectFn update, Uint16 cursor);
extern void brq_set_item_shape(BrqObject *item);
extern Uint16 brq_probe_horizontal(BrqObject *object);
extern void brq_initialize_item(void *destination, Uint16 key);
extern Uint32 brq_attribute_key_mask(Uint16 key);
extern Uint32 brq_item_attribute_keys(BrqInventorySlot *slot);
extern Uint16 brq_last_attribute_row(BrqInventorySlot *slot);
extern Uint16 brq_remove_inventory_item(Uint16 index, Uint16 mode);
extern Bool brq_can_take_item(BrqInventorySlot *slot);
extern void brq_convert_to_floor_item(BrqObject *object, Uint16 key, Uint32 flags);
extern void brq_add_equipment_stats(BrqEquipStats *stats, BrqInventorySlot *slot, Uint16 mode);
extern void brq_add_equipment_bits(BrqEquipStats *stats, BrqInventorySlot *slot);
extern void brq_copy_inventory_flags(BrqEquipStats *stats, BrqInventorySlot *slot);
extern void brq_read_equipment_stats(BrqEquipStats *stats);
extern void brq_player_attribute_stats(BrqEquipStats *stats);
extern Uint16 brq_read_weapon_stats(BrqEquipStats *stats, Uint16 mode);
extern Uint16 brq_add_weapon_stats(BrqEquipStats *stats, BrqInventorySlot *slot, Uint16 mode);
extern void brq_read_accessory_stats(BrqEquipStats *stats);
extern void brq_check_player_item_contact(BrqObject *item);
extern void brq_restore_points(Uint16 mask);
extern void brq_warp_to_exit(BrqObject *item, BrqObject *target);
extern BrqObject *brq_find_warp_candidate(BrqObject *target, BrqObject *start, Uint16 room, Uint16 mode);
extern Uint16 brq_apply_pulse(BrqObject *item, BrqObject *target);
extern void brq_update_pulse(BrqObject *item);
extern void brq_setup_item_launch(BrqObject *object);
extern void brq_update_thrown_item(BrqObject *object);
extern void brq_start_lift_effect(BrqObject *object);
extern void brq_start_rising_flash(BrqEntityRecord *record);
extern void brq_start_large_flash(BrqEntityRecord *record);
extern Uint16 brq_heading_to_object(BrqObject *from, BrqObject *to);
extern void brq_draw_item_model(BrqObject *object, Vec3Fx *position);
extern BrqInventorySlot *brq_choose_trap_slot(Uint32 mask);


extern Bool brq_item_is_eligible(BrqInventorySlot *slot);
extern Bool brq_show_item_condition(Uint32 mask, Uint16 flags, Uint16 mode);
extern BrqObject *brq_test_item_motion(BrqObject *object);
extern BrqItemAction g_brq_area_actions[];
extern BrqItemAction g_brq_floor_trap_actions[];
extern BrqItemAction g_brq_item_hit_actions[];
extern BrqItemAction g_brq_secondary_hit_actions[];
extern BrqItemAction g_brq_selected_item_actions[];
extern BrqItemAction g_brq_target_item_actions[];
extern BrqItemAction g_brq_thrown_trap_actions[];
extern BrqItemAction g_brq_weapon_hit_actions[];
extern BrqItemResultFn g_brq_item_result_actions[];
extern BrqItemTick g_brq_item_ticks[];
extern BrqObject *brq_spawn_reserve_item(BrqInventorySlot *slot, Fixed32 x, Fixed32 z, Fixed32 radius, Fixed32 heading);
extern BrqObject *g_brq_exit_marker;
extern BrqShape g_brq_item_shapes[];
extern BrqShape g_brq_player_shape;
extern Fixed32 g_brq_spawn_offsets[24][2];
extern Fixed32 g_brq_spawn_z_offsets[];
extern Sint16 g_brq_room_heal_amount;
extern Sint16 g_brq_room_siphon_amount;
extern Uint16 *g_brq_item_weights[];
extern Uint16 brq_item_weight_group(void);
extern Uint16 brq_trap_vitals(BrqObject *item, BrqObject *target);
extern Uint16 brq_try_pick_up_item(BrqObject *object);
extern Uint16 brq_try_player_step(BrqObject *, Fixed32, Fixed32);
extern Uint16 g_brq_base_recovery;
extern Uint16 g_brq_floor_music;
extern Uint16 g_brq_item_class_counts[];
extern Uint16 g_brq_item_sounds[][20];
extern Uint16 g_brq_mark_inventory_power;
extern Uint16 g_brq_player_action_sounds[];
extern Uint16 g_brq_player_alt_step_sounds[];
extern Uint16 g_brq_player_motion_sounds[];
extern Uint16 g_brq_player_step_sounds[];
extern Uint16 g_brq_radius_attack_power;
extern Uint16 g_brq_room_blast_power;
extern Uint16 g_brq_room_element_b_power;
extern Uint16 g_brq_room_element_c_power;
extern Uint16 g_brq_room_fire_power;
extern Uint16 g_brq_selected_item_key;
extern Uint16 g_brq_vitality_accumulator;
extern Uint32 brq_equipped_attributes(void);
extern Uint32 brq_experience_threshold(Uint16 level);
extern Uint32 g_brq_item_message_args[];
extern Uint32 g_brq_msg_absorb_item[];
extern Uint32 g_brq_msg_after_transform[];
extern Uint32 g_brq_msg_before_transform[];
extern Uint32 g_brq_msg_effect_amount[];
extern Uint32 g_brq_msg_equipment_level_down[];
extern Uint32 g_brq_msg_equipment_level_up[];
extern Uint32 g_brq_msg_equipment_progress[];
extern Uint32 g_brq_msg_floor_blocked_record_11[];
extern Uint32 g_brq_msg_floor_blocked_record_5[];
extern Uint32 g_brq_msg_full_heal[];
extern Uint32 g_brq_msg_inventory_full[];
extern Uint32 g_brq_msg_inventory_tick[];
extern Uint32 g_brq_msg_item_copy[];
extern Uint32 g_brq_msg_no_flag_clear_target[];
extern Uint32 g_brq_msg_no_flag_set_target[];
extern Uint32 g_brq_msg_no_level_down_target[];
extern Uint32 g_brq_msg_no_level_up_target[];
extern Uint32 g_brq_msg_pickup[];
extern Uint32 g_brq_msg_proximity_item[];
extern Uint32 g_brq_msg_purify_item[];
extern Uint32 g_brq_msg_scatter_inventory[];
extern Uint32 g_brq_msg_slot_timer[];
extern Uint32 g_brq_msg_slot_update[];
extern Uint32 g_brq_msg_spoil_item[];
extern Uint32 g_brq_msg_status_item[];
extern Uint32 g_brq_msg_transform_item[];
extern Uint32 g_brq_msg_vitality_gain[];
extern Uint32 g_brq_msg_vitality_loss[];
extern Uint32 g_brq_msg_warp_failed[];
extern Uint32 g_brq_msg_warp_room[];
extern Uint32 g_brq_msg_weapon_depleted[];
extern Uint32 g_brq_turn_speed_factor;
extern Uint8 g_brq_item_script_result;
extern void (*g_brq_selected_slot_actions[])(BrqInventorySlot *slot);
extern void brq_add_equipment_progress(Uint16 amount);
extern void brq_add_experience(Uint16 amount);
extern void brq_apply_room_effect(BrqObject *item, BrqObject *target, Uint16 power, Uint16 flags);
extern void brq_check_player_triggers(BrqObject *player);
extern void brq_clear_matching_slot(BrqInventorySlot *item);
extern void brq_create_equipped_effect(BrqObject *player);
extern void brq_dispatch_area_item(BrqObject *item, BrqObject *target);
extern void brq_draw_inventory_stats(void);
extern void brq_finish_condition_cycle(BrqInventorySlot *slot, Uint32 mask, Uint16 all);
extern void brq_finish_delayed_hit(BrqObject *item);
extern void brq_flash_gauges(void);
extern void brq_level_up(void);
extern void brq_mark_player_room(void);
extern void brq_pick_up_contact_item(BrqObject *player);
extern void brq_prepare_drop(BrqObject *object);
extern void brq_restore_combat_stats(BrqInventorySlot *slot, Uint16 mode);
extern void brq_restore_item_hp_and_vitality(Uint16 flags);
extern void brq_restore_item_vitals(Uint16 mask);
extern void brq_scan_sweeping_effects(void);
extern void brq_show_equipment_change(BrqInventorySlot *slot, Uint16 sound);
extern void brq_show_equipment_level(BrqInventorySlot *slot);
extern void brq_spawn_effect_burst(BrqObject *owner);
extern void brq_spoil_nearby_items(BrqObject *target, Fixed32 radius);
extern void brq_start_text_overlay(Uint16 page);
extern void brq_store_reserve_items(void);
extern void brq_transform_item(BrqInventorySlot *slot);
extern void brq_update_homing_effect(BrqEntityRecord *record);
extern void brq_update_impact_projectile(BrqObject *object);
extern void brq_update_launched_item(BrqObject *item);
extern void brq_update_player(BrqObject *player);
extern void brq_update_player_attack(BrqObject *player);
extern void brq_update_player_motion(BrqObject *player);
extern void brq_update_player_recoil(BrqObject *player);
extern void brq_update_spread_hit(BrqObject *item);
extern void brq_update_unarmed_effect(BrqObject *object);
extern void brq_update_wave_sequence(BrqObject *object);

#endif /* BAROQUE_BRQ_ITEMS_H */
