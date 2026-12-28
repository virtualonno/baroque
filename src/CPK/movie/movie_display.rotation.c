#include "movie_display_shared.h"

static MovieMatrix g_cpk_rotation_matrices[2];

Uint16 g_cpk_color_offset_regs[8] __attribute__((section(".b0"))) = { 0 };
MovieDirtyFlags g_cpk_display_dirty __attribute__((section(".b0"))) = { 0 };
Sint16 g_cpk_remaining_red __attribute__((section(".b0"))) = 0;
Uint32 g_cpk_transition_surface __attribute__((section(".b0"))) = 0;
Sint16 g_cpk_green_step __attribute__((section(".b0"))) = 0;
Sint16 g_cpk_remaining_green __attribute__((section(".b0"))) = 0;
Uint32 g_cpk_transition_tick __attribute__((section(".b0"))) = 0;
Uint32 g_cpk_priority_work[8] __attribute__((section(".b0"))) = { 0 };
Uint8 g_cpk_current_ratio __attribute__((section(".b0"))) = 0;
Uint8 g_cpk_ratio_increasing __attribute__((section(".b0"))) = 0;
Uint16 g_cpk_sprite_ratios[4] __attribute__((section(".b1"))) = { 0 };
Uint32 g_cpk_transition_color_count __attribute__((section(".b1"))) = 0;
Uint32 g_cpk_extra_surface_color_mode __attribute__((section(".b1"))) = 0;
Uint32 g_cpk_priority_reset_state __attribute__((section(".b1"))) = 0;
Uint16 g_cpk_bg_priorities[3] __attribute__((section(".b2"))) = { 0 };
Sint16 g_cpk_remaining_blue __attribute__((section(".b2"))) = 0;
Uint16 g_cpk_offset_green __attribute__((section(".b2"))) = 0;
Uint8 g_cpk_transition_mode __attribute__((section(".b2"))) = 0;
Uint16 g_cpk_bg_ratios[4] __attribute__((section(".b3"))) = { 0 };
Uint32 g_cpk_transition_color_start __attribute__((section(".b3"))) = 0;
Uint8 g_cpk_target_ratio __attribute__((section(".b3"))) = 0;
Sint16 g_cpk_blue_step __attribute__((section(".b3"))) = 0;
Sint16 g_cpk_red_step __attribute__((section(".b3"))) = 0;
Uint32 g_cpk_transition_interval __attribute__((section(".b3"))) = 0;
Uint16 g_cpk_sprite_control[8] __attribute__((section(".b4"))) = { 0 };
Uint8 g_cpk_transition_channels[6][256] __attribute__((section(".b4"))) = { 0 };
Uint16 g_cpk_offset_red __attribute__((section(".b4"))) = 0;
Uint16 g_cpk_sprite_priorities[4] __attribute__((section(".b5"))) = { 0 };
Fixed32 g_cpk_rotation_center_x[2] __attribute__((section(".b5"))) = { 0 };
Fixed32 g_cpk_rotation_center_y[2] __attribute__((section(".b5"))) = { 0 };
Uint32 g_cpk_frame_height __attribute__((section(".b5"))) = 0;
Uint16 g_cpk_frame_control __attribute__((section(".b5"))) = 0;
Uint16 g_cpk_vdp1_mode_state __attribute__((section(".b5"))) = 0;
Uint16 g_cpk_frame_field __attribute__((section(".b5"))) = 0;
Uint16 g_cpk_vdp1_tv_mode __attribute__((section(".b5"))) = 0;
Uint32 g_cpk_frame_width __attribute__((section(".b5"))) = 0;
#define SET_SPRITE_FIELD(word, mask, value) \
    (g_cpk_display_dirty.sprite = 1, \
     g_cpk_sprite_control[word] = (g_cpk_sprite_control[word] & (mask)) | (value))

void cpk_enable_display_mode(Uint16 mode)
{
    mode &= 15;
    g_cpk_vdp2_regs.control[0] |= g_cpk_tv_mode_bits[mode];
    if (g_cpk_display_update_mode == CPK_DISPLAY_UPDATE_IDLE)
        g_cpk_display_update_mode = CPK_DISPLAY_UPDATE_SCROLL;

    g_cpk_display_dirty.sprite_ratio = 1;
    g_cpk_sprite_ratios[0] = (g_cpk_sprite_ratios[0] & 0xff00) | 0x8;
    g_cpk_display_dirty.sprite_ratio = 1;
    g_cpk_sprite_ratios[0] = (g_cpk_sprite_ratios[0] & 0x00ff) | 0x800;
    g_cpk_display_dirty.sprite_ratio = 1;
    g_cpk_sprite_ratios[1] = (g_cpk_sprite_ratios[1] & 0xff00) | 0x8;
    g_cpk_display_dirty.sprite_ratio = 1;
    g_cpk_sprite_ratios[1] = (g_cpk_sprite_ratios[1] & 0x00ff) | 0x800;
    g_cpk_display_dirty.sprite_ratio = 1;
    g_cpk_sprite_ratios[2] = (g_cpk_sprite_ratios[2] & 0xff00) | 0x8;
    g_cpk_display_dirty.sprite_ratio = 1;
    g_cpk_sprite_ratios[2] = (g_cpk_sprite_ratios[2] & 0x00ff) | 0x800;
    g_cpk_display_dirty.sprite_ratio = 1;
    g_cpk_sprite_ratios[3] = (g_cpk_sprite_ratios[3] & 0xff00) | 0x8;
    g_cpk_display_dirty.sprite_ratio = 1;
    /* Verified retail quirk: this duplicate write targets sprite-ratio word 2;
     * the expected high-byte write to word 3 is absent in the original image. */
    g_cpk_sprite_ratios[2] = (g_cpk_sprite_ratios[2] & 0x00ff) | 0x800;
    g_cpk_display_dirty.sprite_ratio = 1;

    g_cpk_display_dirty.priority = 1;
    g_cpk_sprite_priorities[0] = (g_cpk_sprite_priorities[0] & 0xfff0) | 0x7;
    g_cpk_display_dirty.priority = 1;
    g_cpk_sprite_priorities[0] = (g_cpk_sprite_priorities[0] & 0xf0ff) | 0x700;
    g_cpk_display_dirty.priority = 1;
    g_cpk_sprite_priorities[1] = (g_cpk_sprite_priorities[1] & 0xfff0) | 0x7;
    g_cpk_display_dirty.priority = 1;
    g_cpk_sprite_priorities[1] = (g_cpk_sprite_priorities[1] & 0xf0ff) | 0x700;
    g_cpk_display_dirty.priority = 1;
    g_cpk_sprite_priorities[2] = (g_cpk_sprite_priorities[2] & 0xfff0) | 0x7;
    g_cpk_display_dirty.priority = 1;
    g_cpk_sprite_priorities[2] = (g_cpk_sprite_priorities[2] & 0xf0ff) | 0x700;
    g_cpk_display_dirty.priority = 1;
    g_cpk_sprite_priorities[3] = (g_cpk_sprite_priorities[3] & 0xfff0) | 0x7;
    g_cpk_display_dirty.priority = 1;
    g_cpk_sprite_priorities[3] = (g_cpk_sprite_priorities[3] & 0xf0ff) | 0x700;
    g_cpk_display_dirty.priority = 1;

    SET_SPRITE_FIELD(0, 0xfff0, 3);
    SET_SPRITE_FIELD(0, 0xffdf, 0x20);
    SET_SPRITE_FIELD(0, 0xffef, 0);
    SET_SPRITE_FIELD(0, 0x0fff, 0x3000);
    SET_SPRITE_FIELD(0, 0xf0ff, 0);
}

void cpk_use_alt_rotation_work(void)
{
    g_cpk_rotation_work = MOVIE_ALT_WORK;
    g_cpk_alt_rotation_enabled = 1;
}

void cpk_use_default_rotation_work(void)
{
    g_cpk_alt_rotation_enabled = 0;
    g_cpk_rotation_work = &g_cpk_rotation_storage[0];
}

/* The BIOS clock selector follows the 320/352 pixel timing family. */
#define MOVIE_SET_CLOCK(freq) SATURN_BIOS_SET_CLOCK(freq)

void cpk_set_display_mode(Uint8 interlace, Uint8 vertical, Uint8 horizontal)
{
    Uint32 clock = SATURN_BIOS_DOT_CLOCK;

    g_cpk_vdp2_regs.control[0] &= 0xffcf;
    switch (vertical) {
    case CPK_DISPLAY_VERTICAL_224:
        g_cpk_screen_height = 224;
        break;
    case CPK_DISPLAY_VERTICAL_240:
        g_cpk_screen_height = 240;
        g_cpk_vdp2_regs.control[0] |= 0x10;
        break;
    case CPK_DISPLAY_VERTICAL_256:
        g_cpk_screen_height = 256;
        g_cpk_vdp2_regs.control[0] |= 0x20;
        break;
    }
    g_cpk_vdp2_regs.control[0] &= 0xff3f;
    switch (interlace) {
    case CPK_DISPLAY_INTERLACE_OFF:
        break;
    case CPK_DISPLAY_INTERLACE_DOUBLE:
        g_cpk_vdp2_regs.control[0] |= 0x80;
        break;
    case CPK_DISPLAY_INTERLACE_QUAD:
        g_cpk_screen_height *= 2;
        g_cpk_vdp2_regs.control[0] |= 0xc0;
        break;
    }
    g_cpk_vdp2_regs.control[0] &= 0xfff0;
    switch (horizontal) {
    case CPK_DISPLAY_HORIZONTAL_320:
        g_cpk_screen_width = 320;
        if (clock != 0)
            MOVIE_SET_CLOCK(0);
        break;
    case CPK_DISPLAY_HORIZONTAL_352:
        g_cpk_screen_width = 352;
        g_cpk_vdp2_regs.control[0] |= 1;
        if (clock != 1)
            MOVIE_SET_CLOCK(1);
        break;
    case CPK_DISPLAY_HORIZONTAL_640:
        g_cpk_screen_width = 640;
        g_cpk_vdp2_regs.control[0] |= 2;
        if (clock != 0)
            MOVIE_SET_CLOCK(0);
        break;
    case CPK_DISPLAY_HORIZONTAL_704:
        g_cpk_screen_width = 704;
        g_cpk_vdp2_regs.control[0] |= 3;
        if (clock != 1)
            MOVIE_SET_CLOCK(1);
        break;
    case CPK_DISPLAY_HORIZONTAL_320X480:
        g_cpk_screen_width = 320;
        g_cpk_screen_height = 480;
        g_cpk_vdp2_regs.control[0] |= 4;
        if (clock != 0)
            MOVIE_SET_CLOCK(0);
        break;
    case CPK_DISPLAY_HORIZONTAL_352X480:
        g_cpk_screen_width = 352;
        g_cpk_screen_height = 480;
        g_cpk_vdp2_regs.control[0] |= 5;
        if (clock != 1)
            MOVIE_SET_CLOCK(1);
        break;
    case CPK_DISPLAY_HORIZONTAL_640X480:
        g_cpk_screen_width = 640;
        g_cpk_screen_height = 480;
        g_cpk_vdp2_regs.control[0] |= 6;
        if (clock != 0)
            MOVIE_SET_CLOCK(0);
        break;
    case CPK_DISPLAY_HORIZONTAL_704X480:
        g_cpk_screen_width = 704;
        g_cpk_screen_height = 480;
        g_cpk_vdp2_regs.control[0] |= 7;
        if (clock != 1)
            MOVIE_SET_CLOCK(1);
        break;
    }
    if (g_cpk_display_update_mode == CPK_DISPLAY_UPDATE_IDLE)
        g_cpk_display_update_mode = CPK_DISPLAY_UPDATE_SCROLL;
}

#undef MOVIE_SET_CLOCK

void cpk_set_sprite_control(Uint8 type, Uint8 color, Uint8 window)
{
    g_cpk_display_dirty.sprite = 1;
    g_cpk_sprite_control[0] = (g_cpk_sprite_control[0] & 0xfff0) | type;
    g_cpk_display_dirty.sprite = 1;
    g_cpk_sprite_control[0] = (g_cpk_sprite_control[0] & 0xffdf) | (color << 5);
    g_cpk_display_dirty.sprite = 1;
    g_cpk_sprite_control[0] = (g_cpk_sprite_control[0] & 0xffef) | (window << 4);
}

void cpk_set_surface_priority(Uint32 surface, Uint8 prio)
{
    Uint16 value = prio;

    if (surface & 0x0100) {
        g_cpk_display_dirty.priority = 1;
        g_cpk_sprite_priorities[0] = (g_cpk_sprite_priorities[0] & 0xfff0) | value;
    }
    if (surface & 0x0200) {
        g_cpk_display_dirty.priority = 1;
        g_cpk_sprite_priorities[0] = (g_cpk_sprite_priorities[0] & 0xf0ff) | (value << 8);
    }
    if (surface & 0x0400) {
        g_cpk_display_dirty.priority = 1;
        g_cpk_sprite_priorities[1] = (g_cpk_sprite_priorities[1] & 0xfff0) | value;
    }
    if (surface & 0x0800) {
        g_cpk_display_dirty.priority = 1;
        g_cpk_sprite_priorities[1] = (g_cpk_sprite_priorities[1] & 0xf0ff) | (value << 8);
    }
    if (surface & 0x1000) {
        g_cpk_display_dirty.priority = 1;
        g_cpk_sprite_priorities[2] = (g_cpk_sprite_priorities[2] & 0xfff0) | value;
    }
    if (surface & 0x2000) {
        g_cpk_display_dirty.priority = 1;
        g_cpk_sprite_priorities[2] = (g_cpk_sprite_priorities[2] & 0xf0ff) | (value << 8);
    }
    if (surface & 0x4000) {
        g_cpk_display_dirty.priority = 1;
        g_cpk_sprite_priorities[3] = (g_cpk_sprite_priorities[3] & 0xfff0) | value;
    }
    if (surface & 0x8000) {
        g_cpk_display_dirty.priority = 1;
        g_cpk_sprite_priorities[3] = (g_cpk_sprite_priorities[3] & 0xf0ff) | (value << 8);
    }
    if (surface & 0x04) {
        g_cpk_display_dirty.background = 1;
        g_cpk_bg_priorities[0] = (g_cpk_bg_priorities[0] & 0xff00) | value;
    }
    if (surface & 0x02) {
        g_cpk_display_dirty.background = 1;
        g_cpk_bg_priorities[0] = (g_cpk_bg_priorities[0] & 0xff00) | value;
    }
    if (surface & 0x08) {
        g_cpk_display_dirty.background = 1;
        g_cpk_bg_priorities[0] = (g_cpk_bg_priorities[0] & 0x00ff) | (value << 8);
    }
    if (surface & 0x80) {
        g_cpk_display_dirty.background = 1;
        g_cpk_bg_priorities[0] = (g_cpk_bg_priorities[0] & 0x00ff) | (value << 8);
    }
    if (surface & 0x10) {
        g_cpk_display_dirty.background = 1;
        g_cpk_bg_priorities[1] = (g_cpk_bg_priorities[1] & 0xff00) | value;
    }
    if (surface & 0x20) {

        g_cpk_display_dirty.background = 1;
        g_cpk_bg_priorities[1] = (g_cpk_bg_priorities[1] & 0x00ff) | (value << 8);
    }
    if (surface & 1) {
        g_cpk_display_dirty.background = 1;
        g_cpk_bg_priorities[2] = value;
    }
}

void cpk_set_cycle_pattern(const void *cycle_tbl)
{
    Uint16 i;

    for (i = 0; i < 8; i++) {
        g_cpk_vdp2_regs.cycle[i] = ((const Uint16 *)cycle_tbl)[i];
    }
}

void cpk_set_back_screen(Uint32 vram_addr, Uint16 count, const Uint16 *color)
{
    if (count == 1 || count == g_cpk_screen_height) {
        g_cpk_scroll_regs.back_screen = vram_addr & 0x7ffff;
        cpk_copy_halfwords((Uint16 *)(g_cpk_scroll_regs.back_screen | 0x25e00000), color, count * 2);
        g_cpk_scroll_regs.back_screen >>= 1;
        if (count != 1) {
            g_cpk_scroll_regs.back_screen |= 0x80000000UL;
        }
        if (g_cpk_display_update_mode == CPK_DISPLAY_UPDATE_IDLE) {
            g_cpk_display_update_mode = CPK_DISPLAY_UPDATE_SCROLL;
        }
    }
}

void cpk_set_color_offset(Uint32 sel, Uint32 surface, Sint16 r, Sint16 g, Sint16 b)
{
    if (sel == 0) {
        g_cpk_display_dirty.offset = 1;
        g_cpk_color_offset_regs[2] = r;
        g_cpk_display_dirty.offset = 1;
        g_cpk_color_offset_regs[3] = g;
        g_cpk_display_dirty.offset = 1;
        g_cpk_color_offset_regs[4] = b;
    } else {
        g_cpk_display_dirty.offset = 1;
        g_cpk_color_offset_regs[5] = r;
        g_cpk_display_dirty.offset = 1;
        g_cpk_color_offset_regs[6] = g;
        g_cpk_display_dirty.offset = 1;
        g_cpk_color_offset_regs[7] = b;
    }
    if (surface & 0x100) {
        g_cpk_display_dirty.offset = 1;
        g_cpk_color_offset_regs[0] = (g_cpk_color_offset_regs[0] & 0xffbf) | 0x40;
        g_cpk_display_dirty.offset = 1;
        g_cpk_color_offset_regs[1] = (g_cpk_color_offset_regs[1] & 0xffbf) | (sel << 6);
    }
    if (surface & 0x4) {
        g_cpk_display_dirty.offset = 1;
        g_cpk_color_offset_regs[0] = (g_cpk_color_offset_regs[0] & 0xfffe) | 0x1;
        g_cpk_display_dirty.offset = 1;
        g_cpk_color_offset_regs[1] = (g_cpk_color_offset_regs[1] & 0xfffe) | sel;
    }
    if (surface & 0x8) {
        g_cpk_display_dirty.offset = 1;
        g_cpk_color_offset_regs[0] = (g_cpk_color_offset_regs[0] & 0xfffd) | 0x2;
        g_cpk_display_dirty.offset = 1;
        g_cpk_color_offset_regs[1] = (g_cpk_color_offset_regs[1] & 0xfffd) | (sel << 1);
    }
    if (surface & 0x10) {
        g_cpk_display_dirty.offset = 1;
        g_cpk_color_offset_regs[0] = (g_cpk_color_offset_regs[0] & 0xfffb) | 0x4;
        g_cpk_display_dirty.offset = 1;
        g_cpk_color_offset_regs[1] = (g_cpk_color_offset_regs[1] & 0xfffb) | (sel << 2);
    }
    if (surface & 0x20) {
        g_cpk_display_dirty.offset = 1;
        g_cpk_color_offset_regs[0] = (g_cpk_color_offset_regs[0] & 0xfff7) | 0x8;
        g_cpk_display_dirty.offset = 1;
        g_cpk_color_offset_regs[1] = (g_cpk_color_offset_regs[1] & 0xfff7) | (sel << 3);
    }
    if (surface & 0x1) {
        g_cpk_display_dirty.offset = 1;
        g_cpk_color_offset_regs[0] = (g_cpk_color_offset_regs[0] & 0xffef) | 0x10;
        g_cpk_display_dirty.offset = 1;
        g_cpk_color_offset_regs[1] = (g_cpk_color_offset_regs[1] & 0xffef) | (sel << 4);
    }
    if (surface & 0x80000) {
        g_cpk_display_dirty.offset = 1;
        g_cpk_color_offset_regs[0] = (g_cpk_color_offset_regs[0] & 0xffdf) | 0x20;
        g_cpk_display_dirty.offset = 1;
        g_cpk_color_offset_regs[1] = (g_cpk_color_offset_regs[1] & 0xffdf) | (sel << 5);
    }
}

void cpk_init_priority_state(void)
{
    Uint8 i;

    cpk_reset_sprite_control();
    cpk_reset_sprite_priorities();
    cpk_reset_bg_priorities();
    cpk_reset_sprite_ratios();
    cpk_reset_bg_ratios();
    cpk_reset_color_offsets();
    for (i = 0; i < 8; i++) {
        g_cpk_priority_work[i] = 0;
    }
    g_cpk_priority_reset_state = 0;
    g_cpk_transition_mode = CPK_COLOR_TRANSITION_IDLE;
}

Uint32 cpk_get_color_ram_mode(void)
{
    return (g_cpk_vdp2_regs.control[7] & 0x3000) >> 12;
}

void cpk_stop_color_transition(void)
{
    g_cpk_transition_mode = CPK_COLOR_TRANSITION_IDLE;
}

/* Color calculation ratios are packed in pairs. A ratio outside the
 * five-bit range disables color calculation for that layer. */
#define SET_RATIO(flag, table, i, mask, value) \
    (g_cpk_display_dirty.flag = 1, table[i] = (table[i] & (mask)) | (value))
#define MOVIE_RATIO(test, bit, write) \
    if (test) { \
        if (ratio <= 31) { \
            SET_SPRITE_FIELD(6, 0xffff ^ (bit), bit); \
            write; \
        } else { \
            SET_SPRITE_FIELD(6, 0xffff ^ (bit), 0); \
        } \
    }
#define SPR_RATIO(i, mask, value) SET_RATIO(sprite_ratio, g_cpk_sprite_ratios, i, mask, value)
#define BG_RATIO(i, mask, value) SET_RATIO(background_ratio, g_cpk_bg_ratios, i, mask, value)

void cpk_set_surface_ratio(Uint32 surface, Uint8 ratio)
{
    SET_SPRITE_FIELD(6, 0xfdff, 0);
    SET_SPRITE_FIELD(6, 0xfeff, 0);
    MOVIE_RATIO(surface & 0x0100, 0x40, SPR_RATIO(0, 0xff00, ratio));
    MOVIE_RATIO(surface & 0x0200, 0x40, SPR_RATIO(0, 0x00ff, ratio << 8));
    MOVIE_RATIO(surface & 0x0400, 0x40, SPR_RATIO(1, 0xff00, ratio));
    MOVIE_RATIO(surface & 0x0800, 0x40, SPR_RATIO(1, 0x00ff, ratio << 8));
    MOVIE_RATIO(surface & 0x1000, 0x40, SPR_RATIO(2, 0xff00, ratio));
    MOVIE_RATIO(surface & 0x2000, 0x40, SPR_RATIO(2, 0x00ff, ratio << 8));
    MOVIE_RATIO(surface & 0x4000, 0x40, SPR_RATIO(3, 0xff00, ratio));
    MOVIE_RATIO(surface & 0x8000, 0x40, SPR_RATIO(3, 0x00ff, ratio << 8));
    MOVIE_RATIO((surface & 4) || (surface & 2), 1, BG_RATIO(0, 0xff00, ratio));
    MOVIE_RATIO((surface & 8) || (surface & 0x80), 2, BG_RATIO(0, 0x00ff, ratio << 8));
    MOVIE_RATIO(surface & 16, 4, BG_RATIO(1, 0xff00, ratio));
    MOVIE_RATIO(surface & 32, 8, BG_RATIO(1, 0x00ff, ratio << 8));
    MOVIE_RATIO(surface & 1, 16, (g_cpk_display_dirty.background_ratio = 1, g_cpk_bg_ratios[2] = ratio));
}

#undef BG_RATIO
#undef SPR_RATIO
#undef MOVIE_RATIO
#undef SET_RATIO

/* The first three planes hold target colors, the last three the live RGB. */
#define STEP_PLANE(n) \
    if (g_cpk_transition_channels[n][i] > g_cpk_transition_channels[(n) + 3][i]) { \
        g_cpk_transition_channels[(n) + 3][i]++; \
        g_cpk_transition_mode = 1; \
    } else if (g_cpk_transition_channels[n][i] < g_cpk_transition_channels[(n) + 3][i]) { \
        g_cpk_transition_channels[(n) + 3][i]--; \
        g_cpk_transition_mode = 1; \
    }
#define FADE_LAYER(layer) \
    if (g_cpk_transition_surface & (layer)) \
        cpk_set_surface_ratio(layer, g_cpk_current_ratio)
#define STOP_AT_TARGET(step, remaining) \
    if ((step) > 0) { \
        if ((remaining) <= 0) \
            (step) = 0; \
    } else if ((remaining) >= 0) { \
        (step) = 0; \
    }

void cpk_tick_color_transition(void)
{
    Uint32 color;
    Uint8 *bytes = (Uint8 *)&color;
    Uint32 i;

    switch (g_cpk_transition_mode) {
    case CPK_COLOR_TRANSITION_RAM:
        if (g_cpk_transition_interval > g_cpk_transition_tick) {
            g_cpk_transition_tick++;
        } else {
            g_cpk_transition_mode = CPK_COLOR_TRANSITION_IDLE;
            for (i = 0; i < g_cpk_transition_color_count; i++) {
                STEP_PLANE(0);
                STEP_PLANE(1);
                STEP_PLANE(2);
            }
            g_cpk_transition_tick = 0;
            if (cpk_get_color_ram_mode() == 2) {
                for (i = 0; i < g_cpk_transition_color_count; i++) {
                    bytes[0] = 0;
                    bytes[1] = g_cpk_transition_channels[3][i];
                    bytes[2] = g_cpk_transition_channels[4][i];
                    bytes[3] = g_cpk_transition_channels[5][i];
                    cpk_write_color_ram(g_cpk_transition_surface, g_cpk_transition_color_start + i, 1, &color);
                }
            } else {
                for (i = 0; i < g_cpk_transition_color_count; i++) {
                    color = g_cpk_transition_channels[3][i];
                    color = (color << 5) | g_cpk_transition_channels[4][i];
                    color = (color << 5) | g_cpk_transition_channels[5][i];
                    cpk_write_color_ram(g_cpk_transition_surface, g_cpk_transition_color_start + i, 1, &color);
                }
            }
        }
        break;
    case CPK_COLOR_TRANSITION_RATIO:
        if (g_cpk_transition_interval > g_cpk_transition_tick) {
            g_cpk_transition_tick++;
        } else {
            if (g_cpk_ratio_increasing) {
                g_cpk_current_ratio++;
                if (g_cpk_current_ratio >= g_cpk_target_ratio) {
                    g_cpk_current_ratio = g_cpk_target_ratio;
                    g_cpk_transition_mode = CPK_COLOR_TRANSITION_IDLE;
                }
            } else {
                g_cpk_current_ratio--;
                if (g_cpk_current_ratio <= g_cpk_target_ratio) {
                    g_cpk_current_ratio = g_cpk_target_ratio;
                    g_cpk_transition_mode = CPK_COLOR_TRANSITION_IDLE;
                }
            }
            FADE_LAYER(0x100);
            FADE_LAYER(0x200);
            FADE_LAYER(0x400);
            FADE_LAYER(0x800);
            FADE_LAYER(0x1000);
            FADE_LAYER(0x2000);
            FADE_LAYER(0x4000);
            FADE_LAYER(0x8000);
            FADE_LAYER(4);
            FADE_LAYER(8);
            FADE_LAYER(16);
            FADE_LAYER(32);
            FADE_LAYER(1);
            FADE_LAYER(2);
            FADE_LAYER(0x80);
            g_cpk_transition_tick = 0;
        }
        break;
    case CPK_COLOR_TRANSITION_OFFSET:
        if (g_cpk_transition_interval > g_cpk_transition_tick) {
            g_cpk_transition_tick++;
        } else {
            g_cpk_remaining_red -= g_cpk_red_step;
            g_cpk_remaining_green -= g_cpk_green_step;
            g_cpk_remaining_blue -= g_cpk_blue_step;
            STOP_AT_TARGET(g_cpk_red_step, g_cpk_remaining_red);
            STOP_AT_TARGET(g_cpk_green_step, g_cpk_remaining_green);
            STOP_AT_TARGET(g_cpk_blue_step, g_cpk_remaining_blue);
            cpk_write_color_offset(g_cpk_transition_surface, g_cpk_red_step, g_cpk_green_step, g_cpk_blue_step);
            if (!g_cpk_red_step && !g_cpk_green_step && !g_cpk_blue_step) {
                g_cpk_transition_mode = CPK_COLOR_TRANSITION_IDLE;
                if (g_cpk_transition_surface == 0) {
                    g_cpk_display_dirty.offset = 1;
                    g_cpk_color_offset_regs[2] = g_cpk_offset_red;
                    g_cpk_display_dirty.offset = 1;
                    g_cpk_color_offset_regs[3] = g_cpk_offset_green;
                    g_cpk_display_dirty.offset = 1;
                    g_cpk_color_offset_regs[4] = g_cpk_offset_blue;
                } else {
                    g_cpk_display_dirty.offset = 1;
                    g_cpk_color_offset_regs[5] = g_cpk_offset_red;
                    g_cpk_display_dirty.offset = 1;
                    g_cpk_color_offset_regs[6] = g_cpk_offset_green;
                    g_cpk_display_dirty.offset = 1;
                    g_cpk_color_offset_regs[7] = g_cpk_offset_blue;
                }
            }
            g_cpk_transition_tick = 0;
        }
        break;
    }
}

#undef STOP_AT_TARGET
#undef FADE_LAYER
#undef STEP_PLANE

void cpk_write_color_offset(Uint32 bank, Sint16 red, Sint16 green, Sint16 blue)
{
    if (bank == 0) {
        g_cpk_display_dirty.offset = 1;
        g_cpk_color_offset_regs[2] = (g_cpk_color_offset_regs[2] & 0x1ff) + red;
        g_cpk_display_dirty.offset = 1;
        g_cpk_color_offset_regs[3] = (g_cpk_color_offset_regs[3] & 0x1ff) + green;
        g_cpk_display_dirty.offset = 1;
        g_cpk_color_offset_regs[4] = (g_cpk_color_offset_regs[4] & 0x1ff) + blue;
    } else {
        g_cpk_display_dirty.offset = 1;
        g_cpk_color_offset_regs[5] = (g_cpk_color_offset_regs[5] & 0x1ff) + red;
        g_cpk_display_dirty.offset = 1;
        g_cpk_color_offset_regs[6] = (g_cpk_color_offset_regs[6] & 0x1ff) + green;
        g_cpk_display_dirty.offset = 1;
        g_cpk_color_offset_regs[7] = (g_cpk_color_offset_regs[7] & 0x1ff) + blue;
    }
}

void cpk_reset_sprite_control(void)
{
    SET_SPRITE_FIELD(0, 0x0fff, 0x3000);
    SET_SPRITE_FIELD(6, 0xffbf, 0);
    SET_SPRITE_FIELD(0, 0xffdf, 0x20);
    SET_SPRITE_FIELD(0, 0xffef, 0);
    SET_SPRITE_FIELD(0, 0xfff0, 0x7);

    SET_SPRITE_FIELD(2, 0xfff0, 0);
    SET_SPRITE_FIELD(2, 0xff0f, 0);
    SET_SPRITE_FIELD(2, 0xf0ff, 0);
    SET_SPRITE_FIELD(2, 0x0fff, 0);
    SET_SPRITE_FIELD(3, 0xfff0, 0);
    SET_SPRITE_FIELD(3, 0xff0f, 0);

    /* The second pass repeats the same palette-offset fields. */
    SET_SPRITE_FIELD(2, 0xfff0, 0);
    SET_SPRITE_FIELD(2, 0xff0f, 0);
    SET_SPRITE_FIELD(2, 0xf0ff, 0);
    SET_SPRITE_FIELD(2, 0x0fff, 0);
    SET_SPRITE_FIELD(3, 0xfff0, 0);
    SET_SPRITE_FIELD(3, 0xff0f, 0);

    SET_SPRITE_FIELD(4, 0xfffe, 0);
    SET_SPRITE_FIELD(4, 0xfffd, 0);
    SET_SPRITE_FIELD(4, 0xfffb, 0);
    SET_SPRITE_FIELD(4, 0xfff7, 0);
    SET_SPRITE_FIELD(4, 0xffef, 0);
    SET_SPRITE_FIELD(4, 0xffdf, 0);

    SET_SPRITE_FIELD(5, 0xfffc, 0);
    SET_SPRITE_FIELD(5, 0xfff3, 0);
    SET_SPRITE_FIELD(5, 0xffcf, 0);
    SET_SPRITE_FIELD(5, 0xff3f, 0);
    SET_SPRITE_FIELD(5, 0xfcff, 0);

    SET_SPRITE_FIELD(6, 0x7fff, 0);
    SET_SPRITE_FIELD(6, 0x8fff, 0);
    SET_SPRITE_FIELD(6, 0xfbff, 0);
    SET_SPRITE_FIELD(6, 0xfdff, 0);
    SET_SPRITE_FIELD(6, 0xfeff, 0x100);
    SET_SPRITE_FIELD(6, 0xffbf, 0);
    SET_SPRITE_FIELD(6, 0xffdf, 0);
    SET_SPRITE_FIELD(6, 0xffef, 0);
    SET_SPRITE_FIELD(6, 0xfff7, 0);
    SET_SPRITE_FIELD(6, 0xfffb, 0);
    SET_SPRITE_FIELD(6, 0xfffd, 0);
    SET_SPRITE_FIELD(6, 0xfffe, 0);

    SET_SPRITE_FIELD(7, 0xfffc, 0);
    SET_SPRITE_FIELD(7, 0xfff3, 0);
    SET_SPRITE_FIELD(7, 0xffcf, 0);
    SET_SPRITE_FIELD(7, 0xff3f, 0);
    SET_SPRITE_FIELD(7, 0xfcff, 0);

    SET_SPRITE_FIELD(1, 0xfffe, 0);
    SET_SPRITE_FIELD(1, 0xfffd, 0);
    SET_SPRITE_FIELD(1, 0xfffb, 0);
    SET_SPRITE_FIELD(1, 0xfff7, 0);
    SET_SPRITE_FIELD(1, 0xffef, 0);
    SET_SPRITE_FIELD(1, 0xffdf, 0);
    SET_SPRITE_FIELD(1, 0xfeff, 0);
    g_cpk_display_dirty.sprite = 1;
}


#define DIRTY_MASK(flag, reg, mask) g_cpk_display_dirty.flag = 1; (reg) = (reg) & (mask)
#define DIRTY_SET(flag, reg, val) g_cpk_display_dirty.flag = 1; (reg) = (val)

void cpk_reset_sprite_priorities(void)
{
    DIRTY_MASK(priority, g_cpk_sprite_priorities[0], 0xfff0);
    DIRTY_MASK(priority, g_cpk_sprite_priorities[0], 0xf0ff);
    DIRTY_MASK(priority, g_cpk_sprite_priorities[1], 0xfff0);
    DIRTY_MASK(priority, g_cpk_sprite_priorities[1], 0xf0ff);
    DIRTY_MASK(priority, g_cpk_sprite_priorities[2], 0xfff0);
    DIRTY_MASK(priority, g_cpk_sprite_priorities[2], 0xf0ff);
    DIRTY_MASK(priority, g_cpk_sprite_priorities[3], 0xfff0);
    DIRTY_MASK(priority, g_cpk_sprite_priorities[3], 0xf0ff);
    g_cpk_display_dirty.priority = 1;
}

void cpk_reset_bg_priorities(void)
{
    DIRTY_SET(background, g_cpk_bg_priorities[0], (g_cpk_bg_priorities[0] & 0xff00) | 3);
    DIRTY_SET(background, g_cpk_bg_priorities[0], (g_cpk_bg_priorities[0] & 0x00ff) | 512);
    DIRTY_SET(background, g_cpk_bg_priorities[1], (g_cpk_bg_priorities[1] & 0xff00) | 1);
    DIRTY_MASK(background, g_cpk_bg_priorities[1], 0x00ff);
    DIRTY_SET(background, g_cpk_bg_priorities[2], 4);
    g_cpk_display_dirty.background = 1;

}

void cpk_reset_sprite_ratios(void)
{
    DIRTY_MASK(sprite_ratio, g_cpk_sprite_ratios[0], 0xff00);
    DIRTY_MASK(sprite_ratio, g_cpk_sprite_ratios[0], 0x00ff);
    DIRTY_MASK(sprite_ratio, g_cpk_sprite_ratios[1], 0xff00);
    DIRTY_MASK(sprite_ratio, g_cpk_sprite_ratios[1], 0x00ff);
    DIRTY_MASK(sprite_ratio, g_cpk_sprite_ratios[2], 0xff00);
    DIRTY_MASK(sprite_ratio, g_cpk_sprite_ratios[2], 0x00ff);
    DIRTY_MASK(sprite_ratio, g_cpk_sprite_ratios[3], 0xff00);
    /* The original clears word 2 again here, not word 3. */
    DIRTY_MASK(sprite_ratio, g_cpk_sprite_ratios[2], 0x00ff);
    g_cpk_display_dirty.sprite_ratio = 1;
}

void cpk_reset_bg_ratios(void)
{
    DIRTY_MASK(background_ratio, g_cpk_bg_ratios[0], 0xff00);
    DIRTY_MASK(background_ratio, g_cpk_bg_ratios[0], 0x00ff);
    DIRTY_MASK(background_ratio, g_cpk_bg_ratios[1], 0xff00);
    DIRTY_MASK(background_ratio, g_cpk_bg_ratios[1], 0x00ff);
    DIRTY_SET(background_ratio, g_cpk_bg_ratios[2], 0);
    DIRTY_MASK(background_ratio, g_cpk_bg_ratios[3], 0xff00);
    DIRTY_MASK(background_ratio, g_cpk_bg_ratios[3], 0x00ff);
    g_cpk_display_dirty.background_ratio = 1;
}

void cpk_reset_color_offsets(void)
{
    DIRTY_MASK(offset, g_cpk_color_offset_regs[0], 0xfffe);
    DIRTY_MASK(offset, g_cpk_color_offset_regs[0], 0xfffd);
    DIRTY_MASK(offset, g_cpk_color_offset_regs[0], 0xfffb);
    DIRTY_MASK(offset, g_cpk_color_offset_regs[0], 0xfff7);
    DIRTY_MASK(offset, g_cpk_color_offset_regs[0], 0xffef);
    DIRTY_MASK(offset, g_cpk_color_offset_regs[0], 0xffdf);
    DIRTY_MASK(offset, g_cpk_color_offset_regs[0], 0xffbf);
    DIRTY_MASK(offset, g_cpk_color_offset_regs[1], 0xfffe);
    DIRTY_MASK(offset, g_cpk_color_offset_regs[1], 0xfffd);
    DIRTY_MASK(offset, g_cpk_color_offset_regs[1], 0xfffb);
    DIRTY_MASK(offset, g_cpk_color_offset_regs[1], 0xfff7);
    DIRTY_MASK(offset, g_cpk_color_offset_regs[1], 0xffef);
    DIRTY_MASK(offset, g_cpk_color_offset_regs[1], 0xffdf);
    DIRTY_MASK(offset, g_cpk_color_offset_regs[1], 0xffbf);
    DIRTY_SET(offset, g_cpk_color_offset_regs[2], 0);
    DIRTY_SET(offset, g_cpk_color_offset_regs[3], 0);
    DIRTY_SET(offset, g_cpk_color_offset_regs[4], 0);
    DIRTY_SET(offset, g_cpk_color_offset_regs[5], 0);
    DIRTY_SET(offset, g_cpk_color_offset_regs[6], 0);
    DIRTY_SET(offset, g_cpk_color_offset_regs[7], 0);
    g_cpk_display_dirty.offset = 1;
}

#undef DIRTY_SET
#undef DIRTY_MASK

void cpk_set_color_surfaces(Uint32 surfaces)
{
    SET_SPRITE_FIELD(1, 0xfeff, 0);
    SET_SPRITE_FIELD(1, 0xfffe, 0);
    SET_SPRITE_FIELD(1, 0xfffd, 0);
    SET_SPRITE_FIELD(1, 0xfffb, 0);
    SET_SPRITE_FIELD(1, 0xfff7, 0);
    SET_SPRITE_FIELD(1, 0xffef, 0);
    SET_SPRITE_FIELD(1, 0xffdf, 0);
    if (surfaces) {
        SET_SPRITE_FIELD(1, 0xfeff, 0x100);
        if (surfaces & 0x4)
            SET_SPRITE_FIELD(1, 0xfffe, 0x1);
        if (surfaces & 0x2)
            SET_SPRITE_FIELD(1, 0xfffe, 0x1);
        if (surfaces & 0x8)
            SET_SPRITE_FIELD(1, 0xfffd, 0x2);
        if (surfaces & 0x80)
            SET_SPRITE_FIELD(1, 0xfffd, 0x2);
        if (surfaces & 0x10)
            SET_SPRITE_FIELD(1, 0xfffb, 0x4);
        if (surfaces & 0x20)
            SET_SPRITE_FIELD(1, 0xfff7, 0x8);
        if (surfaces & 0x1)
            SET_SPRITE_FIELD(1, 0xffef, 0x10);
        if (surfaces & 0x80000)
            SET_SPRITE_FIELD(1, 0xffdf, 0x20);
    }
}

#undef SET_SPRITE_FIELD

void cpk_set_window(Uint8 window, Uint32 logic, Uint32 layers, Uint32 area,
                  Uint16 x0, Uint16 y0, Uint16 x1, Uint16 y1)
{
    Uint16 *start, *end;
    Uint8 *control;
    Uint8 enable, disable, inside, outside;

    switch (window) {
    case CPK_DISPLAY_WINDOW_A:
        g_cpk_window_regs.line[0] = 0;
        start = &g_cpk_window_regs.coords[0];
        end = &g_cpk_window_regs.coords[2];
        enable = 2;
        disable = 0xfd;
        inside = 1;
        outside = 0xfe;
        break;
    case CPK_DISPLAY_WINDOW_B:
        g_cpk_window_regs.line[1] = 0;
        start = &g_cpk_window_regs.coords[4];
        end = &g_cpk_window_regs.coords[6];
        enable = 8;
        disable = 0xf7;
        inside = 4;
        outside = 0xfb;
        break;
    default:
        return;
        break;
    }
    control = (Uint8 *)&g_cpk_window_regs.coords[8];
    if (g_cpk_screen_width > 352) {
        start[0] = x0;
        end[0] = x1;
    } else {
        start[0] = x0 * 2;
        end[0] = x1 * 2;
    }
    start[1] = y0;
    end[1] = y1;
    if (logic | layers)
        cpk_set_layer_bits(logic, layers, control, 0x80, 0x7f);
    if (area | layers)
        cpk_set_layer_bits(area, layers, control, inside, outside);
    cpk_set_layer_bits(layers, 0xffffffff, control, enable, disable);
    if (layers & 0x10000)
        g_cpk_rotation_regs.control[0] = 3;
    else
        g_cpk_rotation_regs.control[0] = g_cpk_rotation_mode;
    if (g_cpk_display_update_mode == CPK_DISPLAY_UPDATE_IDLE)
        g_cpk_display_update_mode = CPK_DISPLAY_UPDATE_SCROLL;
}

void cpk_init_screen_config(CpkSclConfig *cfg)
{
    Uint8 i;

    cfg->dispenbl = 0;
    cfg->charsize = 0;
    cfg->pnamesize = 0;
    cfg->platesize = 0;
    cfg->bmpsize = 0;
    cfg->coltype = 0;
    cfg->datatype = 0;
    cfg->flip = 0;
    cfg->mapover = 0;
    cfg->patnamecontrl = 0;
    for (i = 0; i < 16; i++) {
        cfg->plate_addr[i] = 0;
    }
}

/* The VDP2 character, pattern-name and plane-size registers pack fields
 * for several screens. Preserve the separate clear and set writes. */
#define SCL_FIELD(reg, source, shift, mask) \
    value = (source); \
    value = (value << (shift)) & (mask); \
    (reg) &= 0xffff ^ (mask); \
    (reg) |= value
#define SCL_MAP(i) g_cpk_map_regs.control[i]
#define SCL_PATTERN(i) \
    SCL_MAP(i) = cfg->patnamecontrl; \
    SCL_FIELD(SCL_MAP(i), cfg->pnamesize, 15, 0x8000); \
    SCL_MAP(i) &= 0xbfff; \
    SCL_MAP(i) |= flip
#define SCL_NORMAL(i) \
    SCL_MAP(10) &= 0xffff ^ (15 << (4 * (i))); \
    offset = &SCL_MAP(10); \
    shift = 4 * (i); \
    map = &g_cpk_map_regs.map_offset[2 * (i)]; \
    pairs = 2
#define SCL_ROTATION(i) \
    SCL_MAP(11) &= 0xffff ^ (15 << (4 * (i))); \
    offset = &SCL_MAP(11); \
    shift = 4 * (i); \
    map = &g_cpk_map_regs.rotation_map[8 * (i)]

/* Program VDP2 character, pattern-name, plane-size, and VRAM map-offset shadow
 * registers for normal (NBG0..3) or rotation (RBG0/1) surfaces. */
void cpk_configure_surface(Uint16 surface, CpkSclConfig *cfg)
{
    Uint16 value;
    Uint16 *offset, *map, *second;
    Uint16 page_size, shift, second_shift, pairs, i, flip, bank;

    offset = NULL;
    map = NULL;
    page_size = 0;
    shift = 0;
    second_shift = 0;
    pairs = 0;
    second = NULL;
    flip = cfg->flip;
    flip = (flip << 14) & 0x4000;
    switch (surface) {
    case CPK_DISPLAY_SURFACE_NBG0:
        SCL_FIELD(g_cpk_vdp2_regs.layer[0], cfg->dispenbl, 0, 1);
        SCL_FIELD(SCL_MAP(0), cfg->charsize, 0, 1);
        SCL_PATTERN(4);
        SCL_FIELD(SCL_MAP(9), cfg->platesize, 0, 3);
        SCL_FIELD(SCL_MAP(0), cfg->bmpsize, 2, 0x0c);
        SCL_FIELD(SCL_MAP(0), cfg->coltype, 4, 0x70);
        SCL_FIELD(SCL_MAP(0), cfg->datatype, 1, 2);
        SCL_NORMAL(0);
        break;
    case CPK_DISPLAY_SURFACE_NBG1:
        SCL_FIELD(g_cpk_vdp2_regs.layer[0], cfg->dispenbl, 1, 2);
        SCL_FIELD(SCL_MAP(0), cfg->charsize, 8, 0x100);
        SCL_PATTERN(5);
        SCL_FIELD(SCL_MAP(9), cfg->platesize, 2, 0x0c);
        SCL_FIELD(SCL_MAP(0), cfg->bmpsize, 10, 0xc00);
        SCL_FIELD(SCL_MAP(0), cfg->coltype, 12, 0x3000);
        SCL_FIELD(SCL_MAP(0), cfg->datatype, 9, 0x200);
        SCL_NORMAL(1);
        break;
    case CPK_DISPLAY_SURFACE_RBG0:
        SCL_FIELD(g_cpk_vdp2_regs.layer[0], cfg->dispenbl, 2, 4);
        SCL_FIELD(SCL_MAP(1), cfg->charsize, 0, 1);
        SCL_PATTERN(6);
        SCL_FIELD(SCL_MAP(9), cfg->platesize, 4, 0x30);
        SCL_FIELD(SCL_MAP(1), cfg->coltype, 1, 2);
        SCL_NORMAL(2);
        break;
    case CPK_DISPLAY_SURFACE_RBG1:
        SCL_FIELD(g_cpk_vdp2_regs.layer[0], cfg->dispenbl, 3, 8);
        SCL_FIELD(SCL_MAP(1), cfg->charsize, 4, 0x10);
        SCL_PATTERN(7);
        SCL_FIELD(SCL_MAP(9), cfg->platesize, 6, 0xc0);
        SCL_FIELD(SCL_MAP(1), cfg->coltype, 5, 0x20);
        SCL_NORMAL(3);
        break;
    case CPK_DISPLAY_SURFACE_ROTATION_A:
        SCL_FIELD(g_cpk_vdp2_regs.layer[0], cfg->dispenbl, 4, 0x10);
        SCL_FIELD(SCL_MAP(1), cfg->charsize, 8, 0x100);
        SCL_PATTERN(8);
        SCL_FIELD(SCL_MAP(1), cfg->bmpsize, 10, 0x400);
        SCL_FIELD(SCL_MAP(1), cfg->coltype, 12, 0x7000);
        SCL_FIELD(SCL_MAP(1), cfg->datatype, 9, 0x200);
        pairs = 8;
        if (g_cpk_rotation_plane_a == 1 && g_cpk_rotation_plane_b == 1) {
            SCL_ROTATION(0);
            second_shift = 4;
            second = &g_cpk_map_regs.rotation_map[8];
            value = cfg->platesize;
            value = ((value << 8) & 0x300) | ((value << 12) & 0x3000);
            SCL_MAP(9) &= 0xfcff;
            SCL_MAP(9) |= value;
            value = cfg->mapover;
            value = ((value << 10) & 0xc00) | ((value << 14) & 0xc000);
            SCL_MAP(9) &= 0x33ff;
            SCL_MAP(9) |= value;
        } else if (g_cpk_rotation_plane_a == 1) {
            SCL_ROTATION(0);
            SCL_FIELD(SCL_MAP(9), cfg->platesize, 8, 0x300);
            SCL_FIELD(SCL_MAP(9), cfg->mapover, 10, 0xc00);
        } else if (g_cpk_rotation_plane_b == 1) {
            SCL_ROTATION(1);
            SCL_FIELD(SCL_MAP(9), cfg->platesize, 12, 0x3000);
            SCL_FIELD(SCL_MAP(9), cfg->mapover, 14, 0xc000);
        }
        break;
    case CPK_DISPLAY_SURFACE_ROTATION_B:
        if (g_cpk_rotation_plane_a == 1 && g_cpk_rotation_plane_b == 2) {
            g_cpk_vdp2_regs.layer[0] &= 0xffdf;
            if (cfg->dispenbl)
                g_cpk_vdp2_regs.layer[0] |= 0x20;
            SCL_FIELD(SCL_MAP(0), cfg->charsize, 0, 1);
            SCL_PATTERN(4);
            SCL_FIELD(SCL_MAP(9), cfg->platesize, 12, 0x3000);
            SCL_FIELD(SCL_MAP(9), cfg->mapover, 14, 0xc000);
            SCL_FIELD(SCL_MAP(0), cfg->coltype, 4, 0x70);
            SCL_FIELD(SCL_MAP(0), 0, 1, 2);
            pairs = 8;
            SCL_ROTATION(1);
        }
        break;
    }
    if (cfg->datatype == 1) {
        bank = ((cfg->plate_addr[0] - 0x25e00000) >> 17) & 7;
        *offset |= bank << shift;
    } else {
        if (cfg->pnamesize == 1) {
            if (!cfg->charsize)
                page_size = 0x2000;
            else
                page_size = 0x800;
        } else {
            if (!cfg->charsize)
                page_size = 0x4000;
            else
                page_size = 0x1000;
        }
        bank = (((cfg->plate_addr[0] - 0x25e00000) / page_size) & 0x1c0) >> 6;
        *offset |= bank << shift;
    }
    for (i = 0; i < pairs; i++) {
        map[i] = ((cfg->plate_addr[i * 2] - 0x25e00000) / page_size) & 0x3f;
        value = (((cfg->plate_addr[i * 2 + 1] - 0x25e00000) / page_size) & 0x3f) << 8;
        map[i] = map[i] | (value & 0x3f00);
    }
    if (second) {
        *offset &= 15;
        *offset |= *offset << second_shift;
        for (i = 0; i < pairs; i++) {
            second[i] = ((cfg->plate_addr[i * 2 + 16] - 0x25e00000) / page_size) & 0x3f;
            value = (((cfg->plate_addr[i * 2 + 17] - 0x25e00000) / page_size) & 0x3f) << 8;
            second[i] = second[i] | (value & 0x3f00);
        }
    }
    if (g_cpk_display_update_mode == CPK_DISPLAY_UPDATE_IDLE)
        g_cpk_display_update_mode = CPK_DISPLAY_UPDATE_SCROLL;
}

#undef SCL_ROTATION
#undef SCL_NORMAL
#undef SCL_PATTERN
#undef SCL_MAP
#undef SCL_FIELD

void cpk_write_color_ram(Uint32 surface, Uint32 offset, Uint32 count, const void *color)
{
    const Uint32 *src_long;
    Uint32 *dst_long;
    const Uint16 *src_word;
    Uint16 *dst_word;

    if (cpk_get_color_ram_mode() == 2) {
        src_long = color;
        dst_long = VDP2_CRAM_U32 + cpk_get_surface_color_mode(surface) * 256 + offset;
        if (count == 1) {
            *dst_long = *src_long;
        } else {
            cpk_copy_halfwords((Uint16 *)dst_long, (const Uint16 *)src_long, count * 4);
        }
    } else {
        src_word = color;
        dst_word = VDP2_CRAM_U16 + cpk_get_surface_color_mode(surface) * 256 + offset;
        if (count == 1) {
            *dst_word = *src_word;
        } else {
            cpk_copy_halfwords(dst_word, src_word, count * 2);
        }
    }
}

#define DEG(n) ((n) * 65536)

Sint32 cpk_sin_degrees(Sint32 angle)
{
    Uint16 negative;
    Sint32 value;

    negative = 0;
    if (angle & 0x80000000) {
        negative = 1;
        angle = -angle;
    }
    angle %= DEG(360);
    if (angle >= DEG(270))
        value = -MTH_SinQuadrant(DEG(360) - angle);
    else if (angle >= DEG(180))
        value = -MTH_SinQuadrant(angle - DEG(180));
    else if (angle >= DEG(90))
        value = MTH_SinQuadrant(DEG(180) - angle);
    else
        value = MTH_SinQuadrant(angle);
    if (value == 0xffff)
        value = 0x10000;
    if (negative)
        value = -value;
    return value;
}

Sint32 cpk_cos_degrees(Sint32 angle)
{
    Uint16 negative;
    Sint32 value;

    negative = 0;
    if (angle & 0x80000000) {
        negative = 0;
        angle = -angle;
    }
    angle %= DEG(360);
    if (angle == 0)
        return FIXED_ONE;
    if (angle >= DEG(270))
        value = MTH_CosQuadrant(DEG(360) - angle);
    else if (angle > DEG(180))
        value = -MTH_CosQuadrant(angle - DEG(180));
    else if (angle == DEG(180))
        value = -FIXED_ONE;

    else if (angle >= DEG(90))
        value = -MTH_CosQuadrant(DEG(180) - angle);
    else
        value = MTH_CosQuadrant(angle);
    return value;
}

#undef DEG

Sint32 cpk_init_rotation_table(Uint32 address, Uint16 count, Uint32 first, Uint32 second)
{
    Uint32 table;
    Fixed32 angle;

    if (first != 1 && first != 0 && !(first == 0x100 && second == 1))
        return 2;
    if (second != 1 && second != 2 && second != 0)
        return 2;
    g_cpk_rotation_plane_a = first;
    g_cpk_rotation_plane_b = second;
    if (first == 1 && second == 1)
        g_cpk_rotation_mode = 2;
    else if (first == 0 && second == 1)
        g_cpk_rotation_mode = 1;
    else
        g_cpk_rotation_mode = 0;
    g_cpk_rotation_regs.control[0] = g_cpk_rotation_mode;
    angle = 0;
    g_cpk_rotation_angle[0] = 0;
    g_cpk_rotation_angle[1] = 0;
    g_cpk_plane_tilt[0] = 0;
    g_cpk_plane_roll[0] = 0;
    g_cpk_plane_tilt[1] = 0;
    g_cpk_plane_roll[1] = 0;
    g_cpk_rotation_center_x[0] = (g_cpk_screen_width / 2) * 65536.0;
    g_cpk_rotation_center_y[0] = (g_cpk_screen_height / 2) * 65536.0;
    g_cpk_rotation_center_x[1] = g_cpk_rotation_center_x[0];
    g_cpk_rotation_center_y[1] = g_cpk_rotation_center_y[0];
    g_cpk_rotation_table_address = address;
    g_cpk_rotation_table_count = count;
    ROTATION_PARAMS[0].start_x = g_cpk_rotation_center_x[0]
        - MTH_Mul(cpk_cos_degrees(angle), g_cpk_rotation_center_x[0])
        - MTH_Mul(-cpk_sin_degrees(angle), g_cpk_rotation_center_y[0]);
    ROTATION_PARAMS[0].start_y = g_cpk_rotation_center_y[0]
        - MTH_Mul(cpk_sin_degrees(angle), g_cpk_rotation_center_x[0])
        - MTH_Mul(cpk_cos_degrees(angle), g_cpk_rotation_center_y[0]);
    ROTATION_PARAMS[0].start_z = 0;
    ROTATION_PARAMS[0].line_x = -cpk_sin_degrees(angle);
    ROTATION_PARAMS[0].line_y = cpk_cos_degrees(angle);
    ROTATION_PARAMS[0].delta_x = cpk_cos_degrees(angle);
    ROTATION_PARAMS[0].delta_y = cpk_sin_degrees(angle);
    ROTATION_PARAMS[0].a = FIXED_ONE;
    ROTATION_PARAMS[0].b = 0;
    ROTATION_PARAMS[0].c = 0;
    ROTATION_PARAMS[0].d = 0;
    ROTATION_PARAMS[0].e = FIXED_ONE;
    ROTATION_PARAMS[0].f = 0;
    ROTATION_PARAMS[0].viewpoint_x = g_cpk_screen_width / 2;
    ROTATION_PARAMS[0].viewpoint_y = g_cpk_screen_height / 2;
    ROTATION_PARAMS[0].viewpoint_z = 400;
    ROTATION_PARAMS[0].center_x = g_cpk_screen_width / 2;
    ROTATION_PARAMS[0].center_y = g_cpk_screen_height / 2;
    ROTATION_PARAMS[0].center_z = 0;
    ROTATION_PARAMS[0].x = 0;
    ROTATION_PARAMS[0].y = 0;
    ROTATION_PARAMS[0].scale_x = FIXED_ONE;
    ROTATION_PARAMS[0].scale_y = FIXED_ONE;
    if (count == 2) {
        ROTATION_PARAMS[1].start_x = ROTATION_PARAMS[0].start_x;
        ROTATION_PARAMS[1].start_y = ROTATION_PARAMS[0].start_y;
        ROTATION_PARAMS[1].start_z = ROTATION_PARAMS[0].start_z;
        ROTATION_PARAMS[1].line_x = ROTATION_PARAMS[0].line_x;
        ROTATION_PARAMS[1].line_y = ROTATION_PARAMS[0].line_y;
        ROTATION_PARAMS[1].delta_x = ROTATION_PARAMS[0].delta_x;
        ROTATION_PARAMS[1].delta_y = ROTATION_PARAMS[0].delta_y;
        ROTATION_PARAMS[1].a = ROTATION_PARAMS[0].a;
        ROTATION_PARAMS[1].b = ROTATION_PARAMS[0].b;
        ROTATION_PARAMS[1].c = ROTATION_PARAMS[0].c;
        ROTATION_PARAMS[1].d = ROTATION_PARAMS[0].d;
        ROTATION_PARAMS[1].e = ROTATION_PARAMS[0].e;
        ROTATION_PARAMS[1].f = ROTATION_PARAMS[0].f;
        ROTATION_PARAMS[1].viewpoint_x = ROTATION_PARAMS[0].viewpoint_x;
        ROTATION_PARAMS[1].viewpoint_y = ROTATION_PARAMS[0].viewpoint_y;
        ROTATION_PARAMS[1].viewpoint_z = ROTATION_PARAMS[0].viewpoint_z;
        ROTATION_PARAMS[1].center_x = ROTATION_PARAMS[0].center_x;
        ROTATION_PARAMS[1].center_y = ROTATION_PARAMS[0].center_y;
        ROTATION_PARAMS[1].center_z = ROTATION_PARAMS[0].center_z;
        ROTATION_PARAMS[1].x = ROTATION_PARAMS[0].x;
        ROTATION_PARAMS[1].y = ROTATION_PARAMS[0].y;
        ROTATION_PARAMS[1].scale_x = ROTATION_PARAMS[0].scale_x;
        ROTATION_PARAMS[1].scale_y = ROTATION_PARAMS[0].scale_y;
    }
    table = ((address & 0x7ff80) >> 1) + ((address & 0x3e) >> 2);
    g_cpk_rotation_regs.address = table;
    return 0;
}

#define SELECT_ROTATION(n) \
    switch (g_cpk_active_surface) { \
    case CPK_DISPLAY_SURFACE_ROTATION_A: n = 0; break; \
    case CPK_DISPLAY_SURFACE_ROTATION_B: n = 1; break; \
    default: return; break; \
    }

void cpk_update_rotation_matrix(Fixed32 x, Fixed32 y, Fixed32 z)
{
    Uint16 n;

    SELECT_ROTATION(n);
    g_cpk_rotation_matrices[n].a = FIXED_ONE;
    g_cpk_rotation_matrices[n].b = 0;
    g_cpk_rotation_matrices[n].c = 0;
    g_cpk_rotation_matrices[n].d = 0;
    g_cpk_rotation_matrices[n].e = FIXED_ONE;
    g_cpk_rotation_matrices[n].f = 0;
    g_cpk_rotation_matrices[n].g = 0;
    g_cpk_rotation_matrices[n].h = 0;
    g_cpk_rotation_matrices[n].i = FIXED_ONE;
    if (g_cpk_coefficient_dest[n])
        g_cpk_plane_tilt[n] += x;
    else
        g_cpk_plane_tilt[n] = 0;
    g_cpk_plane_roll[n] += y;
    if (!g_cpk_plane_tilt[n] && x) {
        switch (g_cpk_active_surface) {
        case CPK_DISPLAY_SURFACE_ROTATION_A: g_cpk_rotation_regs.control[2] &= 0xff00; break;
        case CPK_DISPLAY_SURFACE_ROTATION_B: g_cpk_rotation_regs.control[2] &= 0xff; break;
        }
    }
    if (z)
        cpk_update_rotation_angle(z);
    if (g_cpk_coefficient_offset[n] && g_cpk_rotation_angle[n])
        g_cpk_plane_tilt[n] = 0;
    if (g_cpk_plane_tilt[n] || g_cpk_rotation_depth[n]) {
        g_cpk_rotation_matrices[n].a = ROTATION_PARAMS[n].scale_x;
        g_cpk_rotation_matrices[n].e = ROTATION_PARAMS[n].scale_y;
    } else if ((!n && (Uint16)(g_cpk_rotation_regs.control[2] & 0xff)) ||
               (n == 1 && (Uint16)(g_cpk_rotation_regs.control[2] & 0xff00))) {
        g_cpk_rotation_matrices[n].a = ROTATION_PARAMS[n].scale_x;
        g_cpk_rotation_matrices[n].e = ROTATION_PARAMS[n].scale_y;
        ROTATION_PARAMS[n].a = ROTATION_PARAMS[n].scale_x;
        ROTATION_PARAMS[n].e = ROTATION_PARAMS[n].scale_y;
    }
    if (g_cpk_plane_roll[n])
        cpk_rotate_plane_z(g_cpk_plane_roll[n]);
    if (g_cpk_plane_tilt[n] || g_cpk_rotation_depth[n]) {
        if (!g_cpk_tilt_axis[n] || g_cpk_coefficient_offset[n])
            cpk_rotate_plane_x(g_cpk_plane_tilt[n]);
        else
            cpk_rotate_plane_y(g_cpk_plane_tilt[n]);
    }
}

#define SELECT_COEFFICIENTS(n) \
    switch (g_cpk_active_surface) { \
    case CPK_DISPLAY_SURFACE_ROTATION_A: \
        n = 0; \
        g_cpk_rotation_regs.control[2] &= 0xff00; \
        g_cpk_rotation_regs.control[2] |= 3; \
        break; \
    case CPK_DISPLAY_SURFACE_ROTATION_B: \
        n = 1; \
        g_cpk_rotation_regs.control[2] &= 0xff; \
        g_cpk_rotation_regs.control[2] |= 0x300; \
        break; \
    default: return; break; \
    }

#define MATRIX g_cpk_rotation_matrices[n]
#define PARAM ROTATION_PARAMS[n]
#define VIEW_DEPTH \
    (MATRIX.g * (PARAM.viewpoint_x - PARAM.center_x) \
     + MATRIX.h * (PARAM.viewpoint_y - PARAM.center_y) \
     + MATRIX.i * (PARAM.viewpoint_z - PARAM.center_z) \
     + (Fixed32)(PARAM.center_z * 65536.0) + g_cpk_rotation_depth[n])

/* Reject near-zero divisors and scales outside [0,4]. Bit 15 hides
 * the pixel; the remaining bits hold the scale with ten fraction bits. */
#define BUILD_COEFFICIENTS_OR(step, distance) \
    for (i = 0; i < g_cpk_coefficient_sizes[n]; i++) { \
        depth = (step) * (distance) + base; \
        if (depth / 256) { \
            if ((-MTH_Div(view, depth) > TO_FIXED(4)) || (-MTH_Div(view, depth) < 0)) \
                g_cpk_coefficient_buffers[n][i] = 0x8000; \
            else \
                g_cpk_coefficient_buffers[n][i] = (-MTH_Div(view, depth) >> 6) & 0x7fff; \
        } else { \
            g_cpk_coefficient_buffers[n][i] = 0x8000; \
        } \
    }

#define BUILD_COEFFICIENTS_BITOR(step, distance) \
    for (i = 0; i < g_cpk_coefficient_sizes[n]; i++) { \
        depth = (step) * (distance) + base; \
        if (depth / 256) { \
            if ((-MTH_Div(view, depth) > TO_FIXED(4)) | (-MTH_Div(view, depth) < 0)) \
                g_cpk_coefficient_buffers[n][i] = 0x8000; \
            else \
                g_cpk_coefficient_buffers[n][i] = (-MTH_Div(view, depth) >> 6) & 0x7fff; \
        } else { \
            g_cpk_coefficient_buffers[n][i] = 0x8000; \
        } \
    }

void cpk_rotate_plane_x(Fixed32 angle)
{
    Fixed32 sine, cosine, b, c, e, f, h, k;
    Fixed32 view, depth, base;
    Uint32 i;
    Uint16 n;

    SELECT_COEFFICIENTS(n);
    sine = cpk_sin_degrees(angle);
    cosine = cpk_cos_degrees(angle);
    b = MATRIX.b;
    c = MATRIX.c;
    e = MATRIX.e;
    f = MATRIX.f;
    h = MATRIX.h;
    k = MATRIX.i;
    MATRIX.b = MTH_Mul(b, cosine) + MTH_Mul(c, sine);
    MATRIX.c = -MTH_Mul(b, sine) + MTH_Mul(c, cosine);
    MATRIX.e = MTH_Mul(e, cosine) + MTH_Mul(f, sine);
    MATRIX.f = -MTH_Mul(e, sine) + MTH_Mul(f, cosine);
    MATRIX.h = MTH_Mul(h, cosine) + MTH_Mul(k, sine);
    MATRIX.i = -MTH_Mul(h, sine) + MTH_Mul(k, cosine);
    PARAM.a = MATRIX.a;
    PARAM.b = MATRIX.b;
    PARAM.c = MATRIX.c;
    PARAM.e = MATRIX.e;
    PARAM.f = MATRIX.f;
    view = VIEW_DEPTH;
    base = MATRIX.g * -PARAM.viewpoint_x + MATRIX.i * -PARAM.viewpoint_z;
    if (g_cpk_rotation_angle[n]) {
        PARAM.coefficient_start = PARAM.start_y + TO_FIXED(300);
        PARAM.coefficient_line = cpk_cos_degrees(g_cpk_rotation_angle[n]);
        PARAM.coefficient_delta = cpk_sin_degrees(g_cpk_rotation_angle[n]);
        g_cpk_coefficient_sizes[n] = 819;
        BUILD_COEFFICIENTS_OR(MATRIX.h, (i - 300) - PARAM.viewpoint_y);
    } else {
        if (g_cpk_coefficient_offset[n] != -1 && g_cpk_coefficient_offset[n])
            PARAM.coefficient_start = PARAM.start_y + (Fixed32)((g_cpk_coefficient_offset[n] / 2) * 65536.0);
        else
            PARAM.coefficient_start = PARAM.start_y;
        PARAM.coefficient_line = cpk_cos_degrees(0);
        PARAM.coefficient_delta = cpk_sin_degrees(0);
        g_cpk_coefficient_sizes[n] = g_cpk_screen_height;
        BUILD_COEFFICIENTS_OR(MATRIX.h, i - PARAM.viewpoint_y);
    }
    g_cpk_coefficient_dirty[n] = 1;
    return;
}

void cpk_rotate_plane_y(Fixed32 angle)
{
    Fixed32 sine, cosine, a, c, d, f, g, k;
    Fixed32 view, depth, base;
    Uint32 i;
    Uint16 n;

    SELECT_COEFFICIENTS(n);
    sine = cpk_sin_degrees(angle);
    cosine = cpk_cos_degrees(angle);
    a = MATRIX.a;
    c = MATRIX.c;
    d = MATRIX.d;
    f = MATRIX.f;
    g = MATRIX.g;
    k = MATRIX.i;
    MATRIX.a = MTH_Mul(a, cosine) - MTH_Mul(c, sine);
    MATRIX.c = MTH_Mul(a, sine) + MTH_Mul(c, cosine);
    MATRIX.d = MTH_Mul(d, cosine) - MTH_Mul(f, sine);
    MATRIX.f = MTH_Mul(d, sine) + MTH_Mul(f, cosine);
    MATRIX.g = MTH_Mul(g, cosine) - MTH_Mul(k, sine);
    MATRIX.i = MTH_Mul(g, sine) + MTH_Mul(k, cosine);
    PARAM.a = MATRIX.a;
    PARAM.c = MATRIX.c;
    PARAM.d = MATRIX.d;
    PARAM.e = MATRIX.e;
    PARAM.f = MATRIX.f;
    view = VIEW_DEPTH;
    base = MATRIX.h * -PARAM.viewpoint_y + MATRIX.i * -PARAM.viewpoint_z;
    if (g_cpk_rotation_angle[n]) {
        PARAM.coefficient_start = PARAM.start_x + TO_FIXED(300);
        PARAM.coefficient_line = cpk_cos_degrees(g_cpk_rotation_angle[n] + TO_FIXED(90));
        PARAM.coefficient_delta = cpk_sin_degrees(g_cpk_rotation_angle[n] + TO_FIXED(90));
        g_cpk_coefficient_sizes[n] = 819;
        BUILD_COEFFICIENTS_BITOR(MATRIX.g, (i - 300) - PARAM.viewpoint_x);
    } else {
        PARAM.coefficient_start = PARAM.start_x;
        PARAM.coefficient_line = cpk_cos_degrees(TO_FIXED(90));
        PARAM.coefficient_delta = cpk_sin_degrees(TO_FIXED(90));
        g_cpk_coefficient_sizes[n] = g_cpk_screen_width;
        BUILD_COEFFICIENTS_BITOR(MATRIX.g, i - PARAM.viewpoint_x);
    }
    g_cpk_coefficient_dirty[n] = 1;
    return;
}

#undef BUILD_COEFFICIENTS_BITOR
#undef BUILD_COEFFICIENTS_OR
#undef VIEW_DEPTH
#undef PARAM
#undef MATRIX
#undef SELECT_COEFFICIENTS

void cpk_rotate_plane_z(Fixed32 angle)
{
    Fixed32 sine, cosine, a, b, d, e, g, h;
    Uint16 n;

    SELECT_ROTATION(n);
    sine = cpk_sin_degrees(angle);
    cosine = cpk_cos_degrees(angle);
    a = g_cpk_rotation_matrices[n].a;
    b = g_cpk_rotation_matrices[n].b;
    d = g_cpk_rotation_matrices[n].d;
    e = g_cpk_rotation_matrices[n].e;
    g = g_cpk_rotation_matrices[n].g;
    h = g_cpk_rotation_matrices[n].h;
    g_cpk_rotation_matrices[n].a = MTH_Mul(a, cosine) + MTH_Mul(b, sine);
    g_cpk_rotation_matrices[n].b = -MTH_Mul(a, sine) + MTH_Mul(b, cosine);
    g_cpk_rotation_matrices[n].d = MTH_Mul(d, cosine) + MTH_Mul(e, sine);
    g_cpk_rotation_matrices[n].e = -MTH_Mul(d, sine) + MTH_Mul(e, cosine);
    g_cpk_rotation_matrices[n].g = MTH_Mul(g, cosine) + MTH_Mul(h, sine);
    g_cpk_rotation_matrices[n].h = -MTH_Mul(g, sine) + MTH_Mul(h, cosine);
    ROTATION_PARAMS[n].a = g_cpk_rotation_matrices[n].a;
    ROTATION_PARAMS[n].b = g_cpk_rotation_matrices[n].b;
    ROTATION_PARAMS[n].d = g_cpk_rotation_matrices[n].d;
    ROTATION_PARAMS[n].e = g_cpk_rotation_matrices[n].e;
    return;
}

/* Enable single-word coefficient data on the selected rotation plane. */
void cpk_update_rotation_angle(Fixed32 angle)
{
    Uint16 n;

    SELECT_ROTATION(n);
    if (g_cpk_coefficient_offset[n] && (g_cpk_plane_tilt[n] || g_cpk_rotation_depth[n])) {
        g_cpk_rotation_angle[n] = 0;
        return;
    }
    g_cpk_rotation_angle[n] += angle;
    if (g_cpk_rotation_angle[n] >= TO_FIXED(360))
        g_cpk_rotation_angle[n] -= TO_FIXED(360);
    if (g_cpk_rotation_angle[n] < 0)
        g_cpk_rotation_angle[n] += TO_FIXED(360);
    ROTATION_PARAMS[n].start_x = g_cpk_rotation_center_x[n]
        - MTH_Mul(cpk_cos_degrees(g_cpk_rotation_angle[n]), g_cpk_rotation_center_x[n])
        - MTH_Mul(-cpk_sin_degrees(g_cpk_rotation_angle[n]), g_cpk_rotation_center_y[n]);
    ROTATION_PARAMS[n].start_y = g_cpk_rotation_center_y[n]
        - MTH_Mul(cpk_sin_degrees(g_cpk_rotation_angle[n]), g_cpk_rotation_center_x[n])
        - MTH_Mul(cpk_cos_degrees(g_cpk_rotation_angle[n]), g_cpk_rotation_center_y[n]);
    ROTATION_PARAMS[n].start_z = 0;
    ROTATION_PARAMS[n].line_x = -cpk_sin_degrees(g_cpk_rotation_angle[n]);
    ROTATION_PARAMS[n].line_y = cpk_cos_degrees(g_cpk_rotation_angle[n]);
    ROTATION_PARAMS[n].delta_x = cpk_cos_degrees(g_cpk_rotation_angle[n]);
    ROTATION_PARAMS[n].delta_y = cpk_sin_degrees(g_cpk_rotation_angle[n]);
}

#undef SELECT_ROTATION

/* The two halves of each WCTL register select separate layers. */
void cpk_set_layer_bits(Uint32 enabled, Uint32 layers, Uint8 *control, Uint8 set, Uint8 clear)
{
    if ((layers & 4) || (layers & 2)) {
        if ((enabled & 4) || (enabled & 2))
            control[1] = control[1] | set;
        else
            control[1] = control[1] & clear;
    }
    if ((layers & 8) || (layers & 0x80)) {
        if ((enabled & 8) || (enabled & 0x80))
            control[0] = control[0] | set;
        else
            control[0] = control[0] & clear;
    }
#define SET_WINDOW_BIT(layer, i) \
    if (layers & (layer)) { \
        if (enabled & (layer)) \
            control[i] = control[i] | set; \
        else \
            control[i] = control[i] & clear; \
    }
    SET_WINDOW_BIT(16, 3);
    SET_WINDOW_BIT(32, 2);
    SET_WINDOW_BIT(1, 5);
    SET_WINDOW_BIT(0x100, 4);
    SET_WINDOW_BIT(0x10000, 7);
    SET_WINDOW_BIT(0x20000, 6);
#undef SET_WINDOW_BIT
}

/* Read the color RAM offset for a single surface from the shadow
 * CRAOFA/CRAOFB registers. Only the listed selectors are valid. */
Uint32 cpk_get_surface_color_mode(Uint32 surface)
{
    /* Callers pass one of the CPK_DISPLAY_SURFACE_* selectors below. */
    switch (surface) {
    case CPK_DISPLAY_SURFACE_SPRITE_A:
        return (g_cpk_sprite_control[3] & 0x70) >> 4;
        break;
    case CPK_DISPLAY_SURFACE_NBG0_ALT:
    case CPK_DISPLAY_SURFACE_NBG0_COLOR:
        return g_cpk_sprite_control[2] & 7;
        break;
    case CPK_DISPLAY_SURFACE_NBG1_COLOR:
    case CPK_DISPLAY_SURFACE_RBG0_ALT:
        return (g_cpk_sprite_control[2] & 0x70) >> 4;
        break;
    case CPK_DISPLAY_SURFACE_RBG0_COLOR:
        return (g_cpk_sprite_control[2] & 0x700) >> 8;
        break;
    case CPK_DISPLAY_SURFACE_RBG1_COLOR:
        return (g_cpk_sprite_control[2] & 0x7000) >> 12;
        break;
    case CPK_DISPLAY_SURFACE_SPRITE_B:
        return g_cpk_sprite_control[3] & 7;
        break;
    case CPK_DISPLAY_SURFACE_EXTRA:
        return g_cpk_extra_surface_color_mode;
        break;
    default:
        break;
    }
}

#include "display_data.inc"
