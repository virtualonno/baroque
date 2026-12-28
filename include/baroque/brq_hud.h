#if !defined(BAROQUE_BRQ_HUD_H)
#define BAROQUE_BRQ_HUD_H

#include "baroque/brq_player.h"

#include "baroque/sys.h"
#include "baroque/brq_render.h"
#include "baroque/brq_items.h"

extern PadState g_brq_pads[2];

enum {
    BRQ_HUD_GAUGE_FILL = 0,
    BRQ_HUD_GAUGE_DAMAGE = 0x0200,
    BRQ_HUD_GAUGE_EMPTY = 0x0400
};

/* HUD asset cardinalities and tile-map schemas used by hud.c. */
#define BRQ_HUD_GLYPH_START_COUNT 4
#define BRQ_HUD_LEVEL_TILE_COUNT  36
#define BRQ_HUD_ICON_TILE_COUNT   36
#define BRQ_HUD_WIDE_DIGIT_COUNT  9
#define BRQ_HUD_NARROW_DIGIT_COUNT 19
#define BRQ_HUD_DIGIT_CODE_COUNT  16
#define BRQ_HUD_STATUS_PANEL_COUNT 10
#define BRQ_HUD_STATUS_PANEL_TILES 36


typedef struct BrqOverlay {
    void (*update)(void);
    union {
        Uint8 frame;
        Uint16 level;
        struct {
            Uint16 frame, index;
        } text;
        struct {
            Uint8 frame, choice;
            Uint16 key;
        } item;
        Uint32 word;
    } state;
    union {
        Uint32 selection;
        BrqInventorySlot *next;
        struct {
            Uint16 cursor, active;
        } item;
    } work;
    union {
        Uint8 byte;
        Uint16 word;
    } delay;
} BrqOverlay;

extern BrqOverlay g_brq_overlay_state;
extern Uint16 g_brq_hud_flags, g_brq_hud_timer, g_brq_hud_icon_frame, g_brq_hud_hp, g_brq_hud_vitality;

extern void brq_update_hud(void);
extern void brq_flush_hud(void);
extern void brq_upload_gauge_top(void);
extern void brq_upload_gauge_bottom(void);
extern void brq_blit_hud(const Uint16 *tiles, Uint16 x, Uint16 y, Uint16 w, Uint16 h);
extern void brq_draw_hud_number(const Uint16 *frame, Uint16 value);
extern void brq_set_gauge_tiles(Uint16 top, Uint16 bottom);
extern void brq_paint_gauge(Uint32 *tile, Uint16 start, Uint16 end, Uint16 flags);
extern void brq_gauge_cursor(Uint32 **tile, Uint16 *mask, Uint16 value);
extern void brq_gain_hp(Uint16 amount);
extern void brq_lose_hp(Uint16 amount);
extern void brq_gain_vitality(Uint16 amount);
extern void brq_lose_vitality(Uint16 amount);
extern void brq_warn_low_vitality(void);
extern void brq_open_map(void);


extern BrqInventorySlot g_brq_pickup_slot;
extern Uint32 g_brq_msg_low_vitality[];
extern Uint32 g_brq_msg_no_vitality[];
extern Uint32 g_brq_text_command_address;
extern void text_clear_sub_window(void);
extern Sint16 brq_adjust_equipped_level(BrqInventorySlot *slot);
extern Sint16 brq_adjust_weapon_level(BrqInventorySlot *slot);
extern Uint16 *g_brq_hud_alt_icon_frames[];
extern Uint16 *g_brq_hud_digit_base[];
extern Uint16 *g_brq_hud_icon_frames[];
extern Uint16 *g_brq_hud_number_tiles[];
extern Uint16 brq_attribute_at(BrqInventorySlot *slot, Uint16 index);
extern Uint16 brq_check_attribute_action(BrqInventorySlot *source, BrqInventorySlot *target);
extern Uint16 brq_draw_eight_digits(Uint32 value, Uint16 x, Uint16 y);
extern Uint16 brq_draw_inventory_digits(Uint32 value, Uint16 x, Uint16 y, Uint16 format);
extern Uint16 brq_draw_item_name(BrqInventorySlot *slot, Uint16 column, Uint16 row, Uint16 mode);
extern Uint16 brq_first_attribute_key(Uint32 attributes);
extern Uint16 brq_item_class_mask(Uint16 key);
extern Uint16 brq_target_classes(BrqInventorySlot *slot);
extern Uint16 g_brq_condition_all;
extern Uint16 g_brq_hud_digit_codes[];
extern Uint16 g_brq_hud_icon_tiles[];
extern Uint16 g_brq_hud_level_format[];
extern Uint16 g_brq_inventory_attack_label[];
extern Uint16 g_brq_inventory_attribute_level_mark[];
extern Uint16 g_brq_inventory_blank_icon[];
extern Uint16 g_brq_inventory_blank_tile[];
extern Uint16 g_brq_inventory_class_12_level_mark[];
extern Uint16 g_brq_inventory_defense_label[];
extern Uint16 g_brq_inventory_hp_label[];
extern Uint16 g_brq_inventory_large_digits[][4];
extern Uint16 g_brq_inventory_left_arrow[];
extern Uint16 g_brq_inventory_left_tab[];
extern Uint16 g_brq_inventory_level_frame[];
extern Uint16 g_brq_inventory_level_label[];
extern Uint16 g_brq_inventory_right_arrow[];
extern Uint16 g_brq_inventory_right_tab[];
extern Uint16 g_brq_inventory_row_icon_a[];
extern Uint16 g_brq_inventory_row_icon_b[];
extern Uint16 g_brq_inventory_row_icon_c[];
extern Uint16 g_brq_inventory_row_symbols[];
extern Uint16 g_brq_inventory_small_digits[];
extern Uint16 g_brq_inventory_stat_divider[];
extern Uint16 g_brq_inventory_stat_symbols[];
extern Uint16 g_brq_inventory_tall_digits[][2];
extern Uint16 g_brq_inventory_top_left[];
extern Uint16 g_brq_inventory_top_right[];
extern Uint16 g_brq_inventory_vt_label[];
extern Uint16 g_brq_map_button;
extern Uint16 g_brq_previous_attribute;
extern Uint16 g_brq_recovery_accumulator;
extern Uint16 g_brq_result_left_tiles[];
extern Uint16 g_brq_result_lower_panel[];
extern Uint16 g_brq_result_marker_a[];
extern Uint16 g_brq_result_marker_b[];
extern Uint16 g_brq_result_number_suffix[];
extern Uint16 g_brq_result_right_tiles[];
extern Uint16 g_brq_result_small_panel[];
extern Uint16 g_brq_result_wide_panel[];
extern Uint16 g_brq_small_digits[];
extern Uint16 g_brq_square_digits[][4];
extern Uint16 g_brq_starvation_accumulator;
extern Uint16 g_brq_tall_digits[][6];
extern Uint16 g_brq_target_item_cursor;
extern Uint16 g_brq_text_glyph_starts[4];
extern Uint16 g_brq_text_value_word;
extern Uint32 *g_brq_event_pc;
extern Uint32 brq_check_item_pair(BrqInventorySlot *source, BrqInventorySlot *target);
extern Uint32 brq_item_selectable(Uint16 cursor, Uint16 mode);
extern Uint32 brq_target_flags(BrqInventorySlot *slot);
extern Uint32 g_brq_attribute_backup[8];
extern Uint32 g_brq_saved_object_flags;
extern Uint32 g_brq_script_open[];
extern Uint32 g_brq_text_start_address;
extern Uint8 **g_brq_inventory_commands_by_class[];
extern Uint8 *g_brq_inventory_item_names[];
extern Uint8 *g_brq_prompt_responses[];
extern Uint8 *g_brq_prompt_text[];
extern Uint8 g_brq_event_yield;
extern Uint8 g_brq_inventory_stat_separator[];
extern Uint8 g_brq_item_choice;
extern Uint8 g_brq_overlay_timer;
extern Uint8 g_brq_text_value_byte;
extern void (*g_brq_item_dispatch_actions[])(BrqInventorySlot *slot);
extern void brq_blit_inventory_tiles(const Uint16 *tiles, Uint16 x, Uint16 y, Uint16 width, Uint16 height);
extern void brq_blit_tile_rect(Uint16 *tiles, Uint16 attributes, Uint16 width, Uint16 height, Uint16 x, Uint16 y);
extern void brq_clear_map_pixels(void);
extern void brq_clear_text_overlay(void);
extern void brq_cycle_item_levels(void);
extern void brq_draw_gauge_values(Uint16 value, Uint16 limit, Uint16 row, Uint16 color);
extern void brq_draw_inventory_item_stats(BrqInventorySlot *slot, Uint16 flags);
extern void brq_draw_inventory_level(void);
extern void brq_draw_inventory_page(Uint16 cursor, Uint16 mode);
extern void brq_draw_inventory_value(Uint16 value, Uint16 x, Uint16 y, Uint16 palette);
extern void brq_draw_item_amount(Uint16 value, Uint16 x, Uint16 y);
extern void brq_draw_item_choices(Uint16 choice);
extern void brq_draw_item_condition(Uint32 mask, Uint16 extra, Uint16 column);
extern void brq_draw_map(void);
extern void brq_draw_square_digits(Uint32 value, Uint16 x, Uint16 y);
extern void brq_draw_tall_digits(Uint32 value, Uint16 x, Uint16 y);
extern void brq_draw_three_digits(Uint32 value, Uint16 x, Uint16 y);
extern void brq_erase_hp_tail(void);
extern void brq_erase_vitality_tail(void);
extern void brq_execute_text_command(void);
extern void brq_finish_text_command(void);
extern void brq_gauge_pattern(Uint32 *pattern, Uint16 flags);
extern void brq_hide_map_tiles(void);
extern void brq_idle_item_overlay(void);
extern void brq_init_map(void);
extern void brq_item_failure_notice(void);
extern void brq_remove_item_by_key(Uint16 key);
extern void brq_remove_item_with_notice(void);
extern void brq_setup_game_planes(void);
extern void brq_show_map_tiles(void);
extern void brq_show_transformed_item(BrqInventorySlot *slot);
extern void brq_sort_inventory(void);
extern void brq_tick_vitals(void);
extern void brq_u32_to_digits(Uint32 value, Uint8 *buf, Uint16 width);
extern void brq_update_map(void);
extern void brq_update_overlay_text(void);

#endif /* BAROQUE_BRQ_HUD_H */
