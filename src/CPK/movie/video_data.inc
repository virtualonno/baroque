/* Pad state, VDP1 texture allocator and VDP2 cycle pattern. */
#include "baroque/cpk_movie.h"

Uint16 g_cpk_pad_sample = 0;
Uint16 g_cpk_pad_held = 0;
Uint16 g_cpk_pad_pressed = 0;
Uint16 g_cpk_pad_aux_first = 0;
Uint16 g_cpk_pad_aux_second = 0;

Uint32 g_cpk_texture_cursor = 0x25c08000UL;
Uint16 g_cpk_sprite_char_index = 0;
Uint16 g_cpk_command_count = 0;
Uint16 g_cpk_cycle_pattern[8] = {
    0x4444, 0x4444, 0xffff, 0xffff, 0x4444, 0x4444, 0xffff, 0xffff
};
