/* Movie display timing, rotation tables and VDP2 register windows. */
#include "saturn/types.h"

Uint16 g_cpk_frame_mode = 0;
volatile Sint32 g_cpk_frame_auto_change = 1;
volatile Sint32 g_cpk_frame_interval = 1;
volatile Sint32 g_cpk_frame_counter = 0;
volatile Sint32 g_cpk_frame_wait = 0;
volatile Sint32 g_cpk_frame_busy = 0;
Sint32 g_cpk_frame_reset_state = 0;
Uint16 g_cpk_display_copy_count_a = 0;
Uint16 g_cpk_display_copy_count_b = 0;
Uint32 g_cpk_active_surface = 0;
Uint16 g_cpk_display_update_mode = 0;
Uint16 g_cpk_screen_width = 320;
Uint16 g_cpk_screen_height = 224;
MovieRotationParams *g_cpk_rotation_work = &g_cpk_rotation_storage[0];
Uint16 g_cpk_rotation_table_count = 2;
Uint16 g_cpk_tv_mode_bits[16] = {
    0x00, 0x10, 0x01, 0x11, 0x02, 0x12, 0x03, 0x13,
    0xc0, 0xd0, 0xc1, 0xd1, 0xc2, 0xd2, 0xc3, 0xd3
};

Uint16 *g_cpk_sprite_control_dest = (Uint16 *)0x25f800e0UL;
Uint16 *g_cpk_sprite_priority_dest = (Uint16 *)0x25f800f0UL;
Uint16 *g_cpk_bg_priority_dest = (Uint16 *)0x25f800f8UL;
Uint16 *g_cpk_sprite_ratio_dest = (Uint16 *)0x25f80100UL;
Uint16 *g_cpk_bg_ratio_dest = (Uint16 *)0x25f80108UL;
Uint16 *g_cpk_color_offset_port = (Uint16 *)0x25f80110UL;

Uint32 g_cpk_frame_change_pending = 0;
Uint16 g_cpk_erase_upper_left = 0;
Uint16 g_cpk_erase_lower_right = 0;
Uint16 g_cpk_erase_color = 0;
Uint16 g_cpk_erase_x = 0;
Uint16 g_cpk_erase_y = 0;
Uint16 g_cpk_erase_width = 0;
Uint16 g_cpk_erase_height = 0;
Uint16 g_cpk_erase_8bit = 0;
Sint16 g_cpk_frame_sizes[8][2] = {
    { 320, 224 }, { 320, 240 }, { 352, 224 }, { 352, 240 },
    { 640, 224 }, { 640, 240 }, { 704, 224 }, { 704, 240 }
};
