#include "movie_display_shared.h"

MovieWindowRegs g_cpk_window_regs __attribute__((section(".b0"))) = { 0 };
MovieScrollRegs g_cpk_scroll_regs __attribute__((section(".b0"))) = { 0 };
Uint16 g_cpk_offset_blue __attribute__((section(".b0"))) = 0;

void cpk_init_vdp1_display(void *vram_info)
{
    Uint32 mask = cpk_display_get_mask();
    cpk_display_set_mask(15);
    cpk_set_vdp1_interlace(0);
    cpk_set_vdp1_mode(0, 0, 0);
    MOVIE_VDP1(2) = g_cpk_frame_control;
    MOVIE_VDP1(4) = 2;
    MOVIE_VDP1(6) = 0x8000;
    MOVIE_VDP1(8) = 0;
    MOVIE_VDP1(10) = 0xffff;
    cpk_set_erase_window(0x8000, 0, 0, g_cpk_frame_width - 1, g_cpk_frame_height - 1);
    *(Uint8 **)vram_info = VDP1_VRAM_U8;
    (*(Uint8 **)vram_info)[0] = 0x80;
    (*(Uint8 **)vram_info)[1] = 0;
    cpk_display_set_mask(mask);
    g_cpk_frame_change_pending = 1;
}

void cpk_set_vdp1_mode(Uint16 mode, Uint16 size, Uint16 interlace)
{
    g_cpk_vdp1_tv_mode = mode & 7;
    MOVIE_VDP1(0) = g_cpk_vdp1_tv_mode;
    if (size > 7)
        size = 0;
    g_cpk_frame_width = g_cpk_frame_sizes[size][0];
    g_cpk_frame_height = g_cpk_frame_sizes[size][1];
    if (interlace == 1)
        g_cpk_frame_height <<= 1;
    if (mode == 1 || mode == 3)
        g_cpk_erase_8bit = 1;
    else
        g_cpk_erase_8bit = 0;
    if (interlace)
        g_cpk_frame_field = 8;
    else
        g_cpk_frame_field = 0;
    g_cpk_vdp1_mode_state = 0;
}

void cpk_get_display_state(MovieDisplayState *out)
{
    out->mode = g_cpk_frame_mode;
    out->interval = g_cpk_frame_auto_change;
    out->frames = g_cpk_frame_interval;
    out->erase_color = g_cpk_erase_color;
    out->erase_x = g_cpk_erase_x;
    out->erase_y = g_cpk_erase_y;
    out->erase_width = g_cpk_erase_width;
    out->erase_height = g_cpk_erase_height;
}

void cpk_set_erase_window(Uint16 color, Uint16 x, Uint16 y, Uint16 w, Uint16 h)
{
    g_cpk_erase_color = color;
    g_cpk_erase_x = x;
    g_cpk_erase_y = y;
    g_cpk_erase_width = w;
    g_cpk_erase_height = h;
    MOVIE_VDP1(6) = color;
    if (g_cpk_erase_8bit)
        x >>= 4;
    else
        x >>= 3;
    if (g_cpk_frame_field)
        y >>= 1;
    g_cpk_erase_upper_left = (x << 9) + y;
    MOVIE_VDP1(8) = g_cpk_erase_upper_left;
    w++;
    if (g_cpk_erase_8bit)
        w >>= 4;
    else
        w >>= 3;
    if (g_cpk_frame_field)
        h >>= 1;
    g_cpk_erase_lower_right = (w << 9) + h;
    MOVIE_VDP1(10) = g_cpk_erase_lower_right;
}

void cpk_wait_draw_end(void)
{
    while ((VDP1_REG_EDSR & 2) == 0) {
    }
}

void cpk_set_vdp1_interlace(Sint32 enabled)
{
    if (enabled) {
        g_cpk_frame_control = 16;
    } else {
        g_cpk_frame_control = 0;
    }
}

Uint32 cpk_display_get_mask(void)
{
    Uint32 mask;

    mask = (cpk_display_read_sr() & 0xf0) >> 4;
    return mask;
}

void cpk_display_set_mask(register Uint32 mask)
{
    Uint32 sr;

    sr = cpk_display_read_sr();
    sr &= ~0xf0UL;
    sr |= mask << 4;
    cpk_display_write_sr(sr);
}

void cpk_display_write_sr(register Uint32 sr)
{
    SH2_SET_SR_BARRIER(sr);
}

Uint32 cpk_display_read_sr(void)
{
    Uint32 sr;
    SH2_GET_SR(sr);
    return sr;
}
