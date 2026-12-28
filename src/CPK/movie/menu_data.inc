/* Backup RAM directory entries, menu tasks and option tables. */
#include "baroque/cpk_movie.h"

extern void cpk_begin_slot_action(CpkTaskSlot *task);
extern void cpk_slot_select_task(CpkTaskSlot *task);
extern void cpk_slot_action_task(CpkTaskSlot *task);
extern void cpk_record_view_task(CpkTaskSlot *task);
extern void cpk_menu_prompt_task(CpkTaskSlot *task);
extern void cpk_options_task(CpkTaskSlot *task);

Uint16 g_cpk_save_slot = 0;
Uint16 g_cpk_previous_slot = 0;
Uint8 g_cpk_save_name[6] = { 0, 0, 0, 0, 0, 0xff };
Uint8 g_cpk_backup_filename[12] = "BAROQUE___0";
/* Half-width kana: system data, game data. */
Uint8 g_cpk_system_save_comment[12] = "\xbc\xbd\xc3\xd1\xc3\xde\xb0\xc0";
Uint8 g_cpk_game_save_comment[12] = "\xb9\xde\xb0\xd1\xc3\xde\xb0\xc0";
Sint32 g_cpk_menu_archives[4] = { 63, 64, 65, 66 };
void (*cpk_menu_actions[7])(CpkTaskSlot *) = {
    cpk_begin_slot_action, cpk_slot_select_task, cpk_slot_action_task, cpk_record_view_task,
    cpk_menu_prompt_task, cpk_options_task, cpk_menu_select_exit
};

/* Save slot positions, keyboard page offsets and previous name. */
Uint16 g_cpk_slot_positions[8] = { 48, 80, 48, 100, 224, 80, 224, 100 };
Uint16 g_cpk_name_page_offsets[3] = { 0x2a8, 0x314, 0x380 };
Uint8 g_cpk_previous_name[6] = { 0 };
Uint16 g_cpk_prompt_positions[4] = { 24, 80, 144, 188 };

/* Option labels and pairs of values are offsets into the text archive. */
Uint16 g_cpk_option_labels[6] = { 0x472, 0x47e, 0x48a, 0x494, 0x4a2, 0x4aa };
Uint16 g_cpk_option_values[10] = { 0x4b2, 0x4ba, 0x4c4, 0x4ca, 0, 0, 0, 0, 0x4d0, 0x4d6 };
Uint8 g_cpk_option_glyph[4] = { 0xa3, 0xff };
Uint16 g_cpk_button_label_offsets[5] = { 0x4f6, 0x502, 0x50c, 0x514, 0x51c };

/* Three presets followed by the editable controller mapping. */
Uint16 g_cpk_button_preset_a[5] = { 0x600, 0x050, 0x100, 0x100, 0x020 };
Uint16 g_cpk_button_preset_b[5] = { 0x200, 0x400, 0x100, 0x100, 0x010 };
Uint16 g_cpk_button_preset_c[5] = { 0x400, 0x200, 0x100, 0x100, 0x010 };
Uint16 g_cpk_custom_buttons[5] = { 0x400, 0x200, 0x100, 0x040, 0x020 };
Uint16 *g_cpk_button_layouts[4] = { g_cpk_button_preset_a, g_cpk_button_preset_b, g_cpk_button_preset_c, g_cpk_custom_buttons };
Uint8 g_cpk_button_glyphs[6] = { 0xbc, 0xbd, 0xbe, 0xd3, 0xd4, 0xd5 };
Uint16 g_cpk_button_masks[6] = { 0x400, 0x100, 0x200, 0x040, 0x020, 0x010 };
