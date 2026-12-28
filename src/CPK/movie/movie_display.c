#include "movie_display.h"

static Sint32 g_cpk_frame_change_mode;
static volatile Uint16 *g_cpk_vdp2_base;

Uint32 g_cpk_coefficient_dest[2] __attribute__((section(".b0"))) = { 0 };
Uint8 g_cpk_rotation_plane_b __attribute__((section(".b0"))) = 0;
Uint16 g_cpk_alt_rotation_enabled __attribute__((section(".b0"))) = 0;
Uint16 g_cpk_coefficient_buffers[2][820] __attribute__((section(".b1"))) = { 0 };
MovieDisplayCopy g_cpk_display_copy_b __attribute__((section(".b1"))) = { 0 };
MovieVdp2Regs g_cpk_vdp2_regs __attribute__((section(".b2"))) = { 0 };
Uint32 g_cpk_plane_tilt[2] __attribute__((section(".b2"))) = { 0 };
MovieMapRegs g_cpk_map_regs __attribute__((section(".b2"))) = { 0 };
Fixed32 g_cpk_rotation_angle[2] __attribute__((section(".b2"))) = { 0 };
Uint32 g_cpk_rotation_depth[2] __attribute__((section(".b2"))) = { 0 };
Uint16 g_cpk_tilt_axis[2] __attribute__((section(".b2"))) = { 0 };
MovieRotationRegs g_cpk_rotation_regs __attribute__((section(".b3"))) = { 0 };
Uint16 g_cpk_rotation_mode __attribute__((section(".b3"))) = 0;
Sint32 g_cpk_coefficient_offset[2] __attribute__((section(".b4"))) = { 0 };
MovieRotationParams g_cpk_rotation_storage[2] __attribute__((section(".b4"))) = { 0 };
Uint8 g_cpk_rotation_plane_a __attribute__((section(".b4"))) = 0;
Uint32 g_cpk_plane_roll[2] __attribute__((section(".b5"))) = { 0 };
MovieDisplayCopy g_cpk_display_copy_a __attribute__((section(".b5"))) = { 0 };
Uint32 g_cpk_coefficient_sizes[2] __attribute__((section(".b5"))) = { 0 };
Uint32 g_cpk_rotation_table_address __attribute__((section(".b5"))) = 0;
Uint16 g_cpk_coefficient_dirty[2] __attribute__((section(".b5"))) = { 0 };

/* Select the frame-change mode and the VBlank interval. */
void cpk_set_frame_interval(Uint16 interval)
{
    if (interval == 0xffff) {
        g_cpk_frame_mode = CPK_DISPLAY_FRAME_WAIT;
        g_cpk_frame_auto_change = 0;
        MOVIE_VDP1(2) = g_cpk_frame_control | 3;
        g_cpk_frame_interval = interval;
    } else if (interval == 0xfffe) {
        g_cpk_frame_mode = CPK_DISPLAY_FRAME_FIELD;
        g_cpk_frame_auto_change = 0;
        MOVIE_VDP1(2) = g_cpk_frame_control | 3;
        g_cpk_frame_interval = interval;
    } else {
        if (interval & 0x8000)
            g_cpk_frame_auto_change = 0;
        else
            g_cpk_frame_auto_change = 1;
        interval &= 0x7fff;
        if (interval) {
            if (interval == 1)
                g_cpk_frame_mode = CPK_DISPLAY_FRAME_AUTO;
            else
                g_cpk_frame_mode = CPK_DISPLAY_FRAME_INTERVAL;
        } else {
            g_cpk_frame_mode = CPK_DISPLAY_FRAME_AUTO;
        }
        g_cpk_frame_interval = interval;
        if (g_cpk_frame_mode == CPK_DISPLAY_FRAME_AUTO)
            MOVIE_VDP1(2) = g_cpk_frame_control;
        else
            MOVIE_VDP1(2) = g_cpk_frame_control | 3;
    }
}

void cpk_wait_display_frame(void)
{
    if (g_cpk_frame_interval != 0) {
        g_cpk_frame_wait = 1;
        while (g_cpk_frame_wait != 0) {
        }
        while (g_cpk_frame_busy != 0) {
        }
    }
}

void cpk_reset_frame_interval(void)
{
    g_cpk_frame_mode = CPK_DISPLAY_FRAME_AUTO;
    g_cpk_frame_auto_change = 1;
    g_cpk_frame_interval = 0;
    g_cpk_frame_counter = 0;
    g_cpk_frame_wait = 0;
    g_cpk_frame_busy = 0;
    g_cpk_frame_reset_state = 0;
    g_cpk_frame_change_mode = CPK_DISPLAY_CHANGE_IDLE;
}

void cpk_tick_frame_interval(void)
{
    if (g_cpk_frame_mode == CPK_DISPLAY_FRAME_INTERVAL) {
        g_cpk_frame_counter++;
        if (g_cpk_frame_interval <= g_cpk_frame_counter) {
            cpk_flush_display_updates();
        }
    } else {
        cpk_flush_display_updates();
    }
}

void cpk_update_frame_buffer(void)
{
    Uint16 status;

    if (g_cpk_frame_mode == CPK_DISPLAY_FRAME_WAIT) {
        if (g_cpk_frame_wait)
            g_cpk_frame_change_mode = CPK_DISPLAY_CHANGE_WAIT;
    } else if (g_cpk_frame_mode == CPK_DISPLAY_FRAME_FIELD) {
        if (g_cpk_frame_wait) {
            MOVIE_VDP1(0) = g_cpk_vdp1_tv_mode | 8;
            MOVIE_VDP1(2) = g_cpk_frame_control | 3;
            g_cpk_frame_change_mode = CPK_DISPLAY_CHANGE_FIELD;
        }
    } else if (g_cpk_frame_mode == CPK_DISPLAY_FRAME_AUTO) {
        g_cpk_frame_change_mode = CPK_DISPLAY_CHANGE_IMMEDIATE;
    } else {
        if (g_cpk_frame_auto_change == 1 && g_cpk_frame_interval - 1 <= g_cpk_frame_counter)
            MOVIE_VDP1(2) = g_cpk_frame_control | 2;
        if (g_cpk_frame_interval <= g_cpk_frame_counter) {
            if (g_cpk_frame_wait)
                g_cpk_frame_change_mode = CPK_DISPLAY_CHANGE_INTERVAL;
            g_cpk_frame_counter = 0;
        }
    }
    if (g_cpk_frame_field) {
        status = VDP2_TVSTAT_REG;
        if (status & 2)
            MOVIE_VDP1(2) = g_cpk_frame_control | 12;
        else
            MOVIE_VDP1(2) = g_cpk_frame_control | 8;
        g_cpk_frame_change_mode = CPK_DISPLAY_CHANGE_IDLE;
        g_cpk_frame_wait = 0;
        return;
    }
    if (g_cpk_frame_change_mode) {
        if (g_cpk_frame_change_mode == CPK_DISPLAY_CHANGE_WAIT && g_cpk_frame_change_pending && !(MOVIE_VDP1(16) & 2)) {
            g_cpk_frame_busy = 1;
        } else {
            if (g_cpk_frame_change_mode == CPK_DISPLAY_CHANGE_FIELD)
                MOVIE_VDP1(0) = g_cpk_vdp1_tv_mode;
            else if (g_cpk_frame_change_mode == CPK_DISPLAY_CHANGE_INTERVAL ||
                     g_cpk_frame_change_mode == CPK_DISPLAY_CHANGE_WAIT)
                MOVIE_VDP1(2) = g_cpk_frame_control | 3;
            g_cpk_frame_change_mode = CPK_DISPLAY_CHANGE_IDLE;
            g_cpk_frame_busy = 0;
        }
        g_cpk_frame_wait = 0;
    }
}

void cpk_init_display_state(void)
{
    cpk_reset_frame_interval();
    g_cpk_plane_tilt[0] = 0;
    g_cpk_plane_tilt[1] = 0;
    g_cpk_plane_roll[0] = 0;
    g_cpk_plane_roll[1] = 0;
    g_cpk_rotation_depth[0] = 0;
    g_cpk_rotation_depth[1] = 0;
    g_cpk_coefficient_dirty[0] = 0;
    g_cpk_coefficient_dirty[1] = 0;
    g_cpk_tilt_axis[0] = 0;
    g_cpk_tilt_axis[1] = 0;
    g_cpk_coefficient_dest[0] = 0;
    g_cpk_coefficient_dest[1] = 0;
    g_cpk_coefficient_offset[0] = 0;
    g_cpk_coefficient_offset[1] = 0;
    g_cpk_rotation_table_address = 0;
    cpk_init_priority_state();
    cpk_reset_vdp2_regs();
}

void cpk_reset_vdp2_regs(void)
{
    Uint16 i;

    g_cpk_vdp2_base = VDP2_REG_BASE_U16;
    g_cpk_vdp2_regs.control[0] = 0x8000;
    g_cpk_vdp2_regs.control[1] = 0;
    g_cpk_vdp2_regs.control[3] = 0;
    g_cpk_vdp2_regs.control[6] = 0;
    g_cpk_vdp2_regs.control[7] = 0x2000;
    for (i = 0; i < 8; i++)
        g_cpk_vdp2_regs.cycle[i] = 0xffff;
    g_cpk_vdp2_regs.layer[0] = 0;
    g_cpk_vdp2_regs.layer[1] = 0;
    g_cpk_vdp2_regs.layer[2] = 0;
    g_cpk_vdp2_regs.layer[3] = 0;

    g_cpk_map_regs.control[0] = 0;
    g_cpk_map_regs.control[1] = 0;
    g_cpk_map_regs.control[2] = 0;
    g_cpk_map_regs.control[3] = 0;
    g_cpk_map_regs.control[4] = 0;
    g_cpk_map_regs.control[5] = 0;
    g_cpk_map_regs.control[6] = 0;
    g_cpk_map_regs.control[7] = 0;
    g_cpk_map_regs.control[8] = 0;
    g_cpk_map_regs.control[9] = 0;
    g_cpk_map_regs.control[10] = 0;
    g_cpk_map_regs.control[11] = 0;
    for (i = 0; i < 8; i++)
        g_cpk_map_regs.map_offset[i] = 0;
    for (i = 0; i < 16; i++)
        g_cpk_map_regs.rotation_map[i] = 0;

    g_cpk_scroll_regs.scroll[0] = 0;
    g_cpk_scroll_regs.scroll[1] = 0;
    g_cpk_scroll_regs.scroll[2] = 0x10000;
    g_cpk_scroll_regs.scroll[3] = 0x10000;
    g_cpk_scroll_regs.scroll[4] = 0;
    g_cpk_scroll_regs.scroll[5] = 0;
    g_cpk_scroll_regs.scroll[6] = 0x10000;
    g_cpk_scroll_regs.scroll[7] = 0x10000;
    g_cpk_scroll_regs.control[0] = 0;
    g_cpk_scroll_regs.control[1] = 0;
    g_cpk_scroll_regs.control[2] = 0;
    g_cpk_scroll_regs.control[3] = 0;
    g_cpk_scroll_regs.control[4] = 0;
    g_cpk_scroll_regs.control[5] = 0;
    g_cpk_scroll_regs.table[0] = 0;
    g_cpk_scroll_regs.table[1] = 0;
    g_cpk_scroll_regs.table[2] = 0;
    g_cpk_scroll_regs.table[3] = 0;
    g_cpk_scroll_regs.back_screen = 0;

    g_cpk_rotation_regs.control[0] = 0;
    g_cpk_rotation_regs.control[1] = 0;
    g_cpk_rotation_regs.control[2] = 0;
    g_cpk_rotation_regs.control[3] = 0;
    g_cpk_rotation_regs.control[4] = 0;
    g_cpk_rotation_regs.control[5] = 0;
    g_cpk_rotation_regs.address = 0;

    g_cpk_window_regs.coords[0] = 0;
    g_cpk_window_regs.coords[1] = 0;
    g_cpk_window_regs.coords[2] = 0;
    g_cpk_window_regs.coords[3] = 0;
    g_cpk_window_regs.coords[4] = 0;
    g_cpk_window_regs.coords[5] = 0;
    g_cpk_window_regs.coords[6] = 0;
    g_cpk_window_regs.coords[7] = 0;
    g_cpk_window_regs.coords[8] = 0;
    g_cpk_window_regs.coords[9] = 0;
    g_cpk_window_regs.coords[10] = 0;
    g_cpk_window_regs.coords[11] = 0;
    g_cpk_window_regs.line[0] = 0;
    g_cpk_window_regs.line[1] = 0;

    if (g_cpk_display_update_mode == CPK_DISPLAY_UPDATE_IDLE)
        g_cpk_display_update_mode = CPK_DISPLAY_UPDATE_SCROLL;
}

void cpk_open_surface(Uint32 surface)
{
    if (g_cpk_display_update_mode == CPK_DISPLAY_UPDATE_SCROLL) {
        g_cpk_display_update_mode = CPK_DISPLAY_UPDATE_IDLE;
    }
    g_cpk_active_surface = surface;
}

void cpk_close_surface(void)
{
    if (g_cpk_display_update_mode == CPK_DISPLAY_UPDATE_IDLE) {
        g_cpk_display_update_mode = CPK_DISPLAY_UPDATE_SCROLL;
    }
}

void cpk_set_scroll(Uint32 x, Uint32 y, Uint32 z)
{
    switch (g_cpk_active_surface) {
    case CPK_DISPLAY_SURFACE_NBG0:
        g_cpk_scroll_regs.scroll[0] = x;
        g_cpk_scroll_regs.scroll[1] = y;
        break;
    case CPK_DISPLAY_SURFACE_NBG1:
        g_cpk_scroll_regs.scroll[4] = x;
        g_cpk_scroll_regs.scroll[5] = y;
        break;
    case CPK_DISPLAY_SURFACE_RBG0:
        g_cpk_scroll_regs.control[0] = (Sint32)x >> 16;
        g_cpk_scroll_regs.control[1] = (Sint32)y >> 16;
        break;
    case CPK_DISPLAY_SURFACE_RBG1:
        g_cpk_scroll_regs.control[2] = (Sint32)x >> 16;
        g_cpk_scroll_regs.control[3] = (Sint32)y >> 16;
        break;
    case CPK_DISPLAY_SURFACE_ROTATION_A:
        ROTATION_PARAMS[0].x = x;
        ROTATION_PARAMS[0].y = y;
        if (g_cpk_coefficient_dest[0] && (!g_cpk_coefficient_offset[0] || !g_cpk_rotation_angle[0]))
            g_cpk_rotation_depth[0] = z;
        else
            g_cpk_rotation_depth[0] = 0;
        if (g_cpk_rotation_depth[0])
            cpk_update_rotation_matrix(0, 0, 0);
        break;
    case CPK_DISPLAY_SURFACE_ROTATION_B:
        ROTATION_PARAMS[1].x = x;
        ROTATION_PARAMS[1].y = y;
        if (g_cpk_coefficient_dest[1] && (!g_cpk_coefficient_offset[1] || !g_cpk_rotation_angle[1]))
            g_cpk_rotation_depth[1] = z;
        else
            g_cpk_rotation_depth[1] = 0;
        if (g_cpk_rotation_depth[1])
            cpk_update_rotation_matrix(0, 0, 0);
        break;
    }
}

void cpk_add_scroll(Uint32 x, Uint32 y, Uint32 z)
{
    switch (g_cpk_active_surface) {
    case CPK_DISPLAY_SURFACE_NBG0:
        g_cpk_scroll_regs.scroll[0] += x;
        g_cpk_scroll_regs.scroll[1] += y;
        break;
    case CPK_DISPLAY_SURFACE_NBG1:
        g_cpk_scroll_regs.scroll[4] += x;
        g_cpk_scroll_regs.scroll[5] += y;
        break;
    case CPK_DISPLAY_SURFACE_RBG0:
        g_cpk_scroll_regs.control[0] += (Sint32)x >> 16;
        g_cpk_scroll_regs.control[1] += (Sint32)y >> 16;
        break;
    case CPK_DISPLAY_SURFACE_RBG1:
        g_cpk_scroll_regs.control[2] += (Sint32)x >> 16;
        g_cpk_scroll_regs.control[3] += (Sint32)y >> 16;
        break;
    case CPK_DISPLAY_SURFACE_ROTATION_A:
        ROTATION_PARAMS[0].x += x;
        ROTATION_PARAMS[0].y += y;
        if (g_cpk_coefficient_dest[0] && (!g_cpk_coefficient_offset[0] || !g_cpk_rotation_angle[0]))
            g_cpk_rotation_depth[0] += z;
        else
            g_cpk_rotation_depth[0] = 0;
        if (g_cpk_rotation_depth[0])
            cpk_update_rotation_matrix(0, 0, 0);
        break;
    case CPK_DISPLAY_SURFACE_ROTATION_B:
        ROTATION_PARAMS[1].x += x;
        ROTATION_PARAMS[1].y += y;
        if (g_cpk_coefficient_dest[1] && (!g_cpk_coefficient_offset[1] || !g_cpk_rotation_angle[1]))
            g_cpk_rotation_depth[1] += z;
        else
            g_cpk_rotation_depth[1] = 0;
        if (g_cpk_rotation_depth[1])
            cpk_update_rotation_matrix(0, 0, 0);
        break;
    }
}

void cpk_set_scale(Fixed32 sx, Fixed32 sy)
{
    Fixed32 x = sx;
    Fixed32 y = sy;

    switch (g_cpk_active_surface) {
    case CPK_DISPLAY_SURFACE_NBG0:
    case CPK_DISPLAY_SURFACE_NBG1:
        if (x > 0xff0000)
            x = 0xff0000;

        else if (x < 0x4000)
            x = 0x4000;
        else if (x == 0)
            x = 0x10000;
        if (y > 0xff0000)
            y = 0xff0000;
        else if (y < 0x4000)
            y = 0x4000;
        else if (y == 0)
            y = 0x10000;
        x = MTH_Div(0x10000, x);
        y = MTH_Div(0x10000, y);
        break;
    case CPK_DISPLAY_SURFACE_ROTATION_A:
    case CPK_DISPLAY_SURFACE_ROTATION_B:
        x = MTH_Div(0x10000, x);
        y = MTH_Div(0x10000, y);
        break;
    }
    switch (g_cpk_active_surface) {
    case CPK_DISPLAY_SURFACE_NBG0:
        g_cpk_scroll_regs.scroll[2] = x;
        g_cpk_scroll_regs.scroll[3] = y;
        break;
    case CPK_DISPLAY_SURFACE_NBG1:
        g_cpk_scroll_regs.scroll[6] = x;
        g_cpk_scroll_regs.scroll[7] = y;
        break;
    case CPK_DISPLAY_SURFACE_ROTATION_A:
        ROTATION_PARAMS[0].scale_x = x;
        ROTATION_PARAMS[0].scale_y = y;
        if ((Uint16)(g_cpk_rotation_regs.control[2] & 0xff))
            cpk_update_rotation_matrix(0, 0, 0);
        break;
    case CPK_DISPLAY_SURFACE_ROTATION_B:
        ROTATION_PARAMS[1].scale_x = x;
        ROTATION_PARAMS[1].scale_y = y;
        if ((Uint16)(g_cpk_rotation_regs.control[2] & 0xff00))
            cpk_update_rotation_matrix(0, 0, 0);
        break;
    }
}

void cpk_flush_scroll_regs(void)
{
    Uint16 reg;
    Uint32 size;
    Uint16 *base, *first, *second;

    if (g_cpk_coefficient_dirty[0] && g_cpk_coefficient_dest[0]) {
        cpk_copy_halfwords((Uint16 *)g_cpk_coefficient_dest[0], g_cpk_coefficient_buffers[0], g_cpk_coefficient_sizes[0] * 2);
        g_cpk_coefficient_dirty[0] = 0;
    }
    if (g_cpk_coefficient_dirty[1] && g_cpk_coefficient_dest[1]) {
        cpk_copy_halfwords((Uint16 *)g_cpk_coefficient_dest[1], g_cpk_coefficient_buffers[1], g_cpk_coefficient_sizes[1] * 2);
        g_cpk_coefficient_dirty[1] = 0;
    }
    size = 96;
    base = (Uint16 *)g_cpk_rotation_table_address;
    first = base;
    second = base + 64;
    if (first) {
        cpk_copy_halfwords(first, (Uint16 *)g_cpk_rotation_work, size);
        cpk_copy_halfwords(second, (Uint16 *)g_cpk_rotation_work + 52, size);
    }

    reg = 0;
    g_cpk_vdp2_base[0] = g_cpk_vdp2_regs.control[0];
    g_cpk_vdp2_base[1] = g_cpk_vdp2_regs.control[1];
    g_cpk_vdp2_base[3] = g_cpk_vdp2_regs.control[3];
    cpk_copy_halfwords((Uint16 *)g_cpk_vdp2_base + 7, &g_cpk_vdp2_regs.control[7], 26);
    reg += 20;
    cpk_copy_halfwords((Uint16 *)g_cpk_vdp2_base + reg, (Uint16 *)&g_cpk_map_regs, sizeof(g_cpk_map_regs));
    reg += 36;
    cpk_copy_halfwords((Uint16 *)g_cpk_vdp2_base + reg, (Uint16 *)&g_cpk_scroll_regs, sizeof(g_cpk_scroll_regs));
    reg += 32;
    cpk_copy_halfwords((Uint16 *)g_cpk_vdp2_base + reg, (Uint16 *)&g_cpk_rotation_regs, sizeof(g_cpk_rotation_regs));
    reg += 8;
    cpk_copy_halfwords((Uint16 *)g_cpk_vdp2_base + reg, (Uint16 *)&g_cpk_window_regs, sizeof(g_cpk_window_regs));
    reg += 16;
}

void cpk_flush_display_updates(void)
{
    switch (g_cpk_display_update_mode) {
    case CPK_DISPLAY_UPDATE_SCROLL:
        cpk_flush_scroll_regs();
        g_cpk_display_update_mode = CPK_DISPLAY_UPDATE_IDLE;
        break;
    case CPK_DISPLAY_UPDATE_FRAME:
        cpk_copy_halfwords(g_cpk_display_copy_a.dst, g_cpk_display_copy_a.src, g_cpk_display_copy_count_a * 4);
        cpk_copy_halfwords(g_cpk_display_copy_b.dst, g_cpk_display_copy_b.src, g_cpk_display_copy_count_b * 4);
        cpk_flush_scroll_regs();
        g_cpk_display_update_mode = CPK_DISPLAY_UPDATE_IDLE;
        break;
    case CPK_DISPLAY_UPDATE_WINDOW:
        break;
    case CPK_DISPLAY_UPDATE_PRIORITY:
        break;
    case CPK_DISPLAY_UPDATE_SPRITE:
        break;
    case CPK_DISPLAY_UPDATE_BACKGROUND:
        break;
    case CPK_DISPLAY_UPDATE_OFFSET:
        break;
    }
    cpk_flush_priority_regs();
}

void cpk_copy_halfwords(Uint16 *dst, const Uint16 *src, Uint32 bytes)
{
    Uint32 i, words;

    if (dst != NULL && src != NULL) {
        words = bytes;
        words = words / 2;
        for (i = 0; i < words; i++) {
            *dst = *src;
            dst = dst + 1;
            src = src + 1;
        }
    }
}

void cpk_set_color_ram_mode(Uint32 mode)
{
    switch (mode) {
    case CPK_COLOR_RAM_MODE_0:
        g_cpk_vdp2_regs.control[7] = g_cpk_vdp2_regs.control[7] & 0x0fff;
        break;
    case CPK_COLOR_RAM_MODE_1:
        g_cpk_vdp2_regs.control[7] = (g_cpk_vdp2_regs.control[7] & 0x0fff) | 0x1000;
        break;
    case CPK_COLOR_RAM_MODE_2:
        g_cpk_vdp2_regs.control[7] = (g_cpk_vdp2_regs.control[7] & 0x0fff) | 0x2000;
        break;
    }
    if (g_cpk_display_update_mode == CPK_DISPLAY_UPDATE_IDLE) {
        g_cpk_display_update_mode = CPK_DISPLAY_UPDATE_SCROLL;
    }
}

void cpk_flush_priority_regs(void)
{
    cpk_tick_color_transition();
    if (g_cpk_display_dirty.sprite != 0L) {
        cpk_copy_halfwords(g_cpk_sprite_control_dest, g_cpk_sprite_control, sizeof(g_cpk_sprite_control));
        g_cpk_display_dirty.sprite = 0;
    }
    if (g_cpk_display_dirty.priority != 0L) {
        cpk_copy_halfwords(g_cpk_sprite_priority_dest, g_cpk_sprite_priorities, sizeof(g_cpk_sprite_priorities));
        g_cpk_display_dirty.priority = 0;
    }
    if (g_cpk_display_dirty.background != 0L) {
        cpk_copy_halfwords(g_cpk_bg_priority_dest, g_cpk_bg_priorities, sizeof(g_cpk_bg_priorities));
        g_cpk_display_dirty.background = 0;
    }
    if (g_cpk_display_dirty.sprite_ratio != 0L) {
        cpk_copy_halfwords(g_cpk_sprite_ratio_dest, g_cpk_sprite_ratios, sizeof(g_cpk_sprite_ratios));
        g_cpk_display_dirty.sprite_ratio = 0;
    }
    if (g_cpk_display_dirty.background_ratio != 0L) {
        cpk_copy_halfwords(g_cpk_bg_ratio_dest, g_cpk_bg_ratios, sizeof(g_cpk_bg_ratios));
        g_cpk_display_dirty.background_ratio = 0;
    }
    if (g_cpk_display_dirty.offset != 0L) {
        cpk_copy_halfwords(g_cpk_color_offset_port, g_cpk_color_offset_regs, sizeof(g_cpk_color_offset_regs));
        g_cpk_display_dirty.offset = 0;
    }
    return;
}

/* The library updates one VDP2 field at a time, marking each write. */
#define SET_SPRITE_FIELD(word, mask, value) \
    (g_cpk_display_dirty.sprite = 1, \
     g_cpk_sprite_control[word] = (g_cpk_sprite_control[word] & (mask)) | (value))
