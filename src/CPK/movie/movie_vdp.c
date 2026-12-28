/* Bitmap and palette display. */
#include "saturn/types.h"
#include "baroque/cpk_movie.h"

Uint16 g_cpk_overlay_reset_flags __attribute__((section(".cbss"))) = 0;
volatile Sint32 g_cpk_vblank_in_flag __attribute__((section(".cbss"))) = 0;
volatile Sint32 g_cpk_vblank_out_flag __attribute__((section(".cbss"))) = 0;
void (*g_cpk_task_callback)(CpkTaskSlot *) __attribute__((section(".cbss"))) = 0;
Uint16 g_cpk_task_index __attribute__((section(".cbss"))) = 0;

/* Bitmap conversion modes match the four source pixel widths. */
enum {
    CPK_BMP_CONVERT_4BPP = 0,
    CPK_BMP_CONVERT_8BPP = 1,
    CPK_BMP_CONVERT_16BPP = 3,
    CPK_BMP_CONVERT_24BPP = 4
};

/* 0x06059864 */
void cpk_pal_clear(void)
{
    Uint16 *shadow;
    Uint16 *palette;
    Uint16 index;

    shadow = g_cpk_palette_shadow;
    palette = (Uint16 *)VDP2_CRAM_BASE;
    for (index = 0; index < 512; index++) {
        *shadow++ = 0;
        *palette++ = 0;
    }
}

/* 0x06059894 */
void cpk_vdp2_reset_display(void)
{
    Uint16 color;

    cpk_set_surface_priority(0xFF00UL, 7);
    cpk_set_surface_priority(4, 6);
    cpk_set_cycle_pattern(g_cpk_cycle_pattern);
    color = 0;
    cpk_set_back_screen(0x25E7FFFEUL, 1, &color);
    cpk_set_color_offset(0, 4, -255, -255, -255);
    cpk_vram_fill32(VDP2_VRAM_U32, 0x80000000UL, 0x20000UL);
}

/* 0x06059918 */
void cpk_vdp2_setup_nbg0(Uint8 coltype)
{
    Uint16 i;

    cpk_init_screen_config(&g_cpk_screen_config);
    g_cpk_screen_config.dispenbl = 1;
    g_cpk_screen_config.platesize = 0;
    g_cpk_screen_config.bmpsize = 1;
    g_cpk_screen_config.coltype = coltype;
    g_cpk_screen_config.datatype = 1;
    g_cpk_screen_config.mapover = 2;
    for (i = 0; i < 16; i++) {
        g_cpk_screen_config.plate_addr[i] = 0x25E00000UL;
    }
    for (i = 8; i < 16; i++) {
        g_cpk_screen_config.plate_addr[i] = 0x25E40000UL;
    }
    cpk_configure_surface(CPK_TITLE_SURFACE_NBG0, &g_cpk_screen_config);
}

/* 0x060599B4 */
void cpk_vram_fill_rect32(Uint16 x0, Uint16 y0, Uint16 x1, Uint16 y1, Uint32 color)
{
    Uint32 *dst;
    Uint32 *row;
    Sint16 h;
    Sint16 w;
    Uint16 y;
    Uint16 x;

    dst = (Uint32 *)VDP2_VRAM_BASE;
    h = (Sint16)(y1 - y0 + 1);
    if (h < 0) {
        h = (Sint16)-h;
        dst += (Uint32)y1 << 9;
    } else {
        dst += (Uint32)y0 << 9;
    }
    w = (Sint16)(x1 - x0 + 1);
    if (w < 0) {
        w = (Sint16)-w;
        dst += x1;
    } else {
        dst += x0;
    }
    row = dst;
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            *dst++ = color;
        }
        row += 512;
        dst = row;
    }
}

typedef union CpkU16Bytes {
    Uint16 w;
    struct {
        Uint8 hi;
        Uint8 lo;
    } b;
} CpkU16Bytes;

/* 0x06059A3C */
Uint32 cpk_vram_center_addr32(Uint16 w, Uint16 h, const CpkImgInfo *info)
{
    Uint32 *base;

    base = (Uint32 *)VDP2_VRAM_BASE;
    return (Uint32)(base + (((Sint32)w - info->width) / 2)
                    + (((Sint32)h - info->height) / 2) * 512);
}

/* 0x06059A80 */
void cpk_bmp_parse_header(const Uint8 *src, CpkImgInfo *info)
{
    CpkU16Bytes w;
    CpkU16Bytes h;
    CpkU16Bytes off;

    info->colors = src[46];
    w.b.lo = src[18];
    w.b.hi = src[19];
    h.b.lo = src[22];
    h.b.hi = src[23];
    off.b.lo = src[10];
    off.b.hi = src[11];
    info->width = w.w;
    info->height = h.w;
    info->data_off = off.w;
}

void cpk_parse_raw_image(const Uint8 *src, CpkImgInfo *info)
{
    CpkU16Bytes w, h;
    CpkU16Bytes offset;

    w.b.lo = src[1];
    w.b.hi = src[0];
    h.b.lo = src[3];
    h.b.hi = src[2];
    offset.b.hi = 0;
    offset.b.lo = 4;
    info->width = w.w;
    info->height = h.w;
    info->data_off = offset.w;
}

/* 0x06059B18 */
void cpk_bmp_unpack_24bpp_rows(const Uint8 *src, Uint8 *dst, const CpkImgInfo *info)
{
    const Uint8 *src_row;
    Uint8 *dst_row;
    Uint16 y;
    Uint16 x;

    src += info->data_off;
    src_row = src;
    dst_row = dst;
    for (y = 0; y < info->height; y++) {
        for (x = 0; x < info->width; x++) {
            *dst++ = 0x80;
            *dst++ = *src++;
            *dst++ = *src++;
            *dst++ = *src++;
        }
        src_row += info->width * 3;
        src = src_row;
        dst_row += 1280;
        dst = dst_row;
    }
}

/* 0x06059BA0 */
void cpk_bmp_copy_32bpp_rows(const Uint32 *src, Uint32 *dst, const CpkImgInfo *info)
{
    Uint32 *dst_row;
    Uint16 y;
    Uint16 x;

    dst_row = dst;
    for (y = 0; y < info->height; y++) {
        for (x = 0; x < info->width; x++) {
            *dst++ = *src++;
        }
        dst_row += 320;
        dst = dst_row;
    }
}

/* 0x06059BF8 */
void cpk_bmp_convert_pixels(const Uint8 *src, Uint8 *dst, const CpkImgInfo *info, Uint32 mode)
{
    Uint32 count;
    Uint32 i;
    Uint16 *dst_word;
    Uint8 b;
    Uint8 g;
    Uint8 r;

    src += info->data_off;
    count = (Uint32)info->width * (Uint32)info->height;
    switch (mode & 7UL) {
    case CPK_BMP_CONVERT_24BPP:
        for (i = 0; i < count; i++) {
            *dst++ = 0x80;
            *dst++ = *src++;
            *dst++ = *src++;
            *dst++ = *src++;
        }
        break;
    case CPK_BMP_CONVERT_16BPP:
        dst_word = (Uint16 *)dst;
        for (i = 0; i < count; i++) {
            b = *src++ >> 3;
            g = *src++ >> 3;
            r = *src++ >> 3;
            *dst_word++ = (Uint16)(r + ((Uint32)g << 5) + ((Uint32)b << 10) + 0x8000U);
        }
        break;
    case CPK_BMP_CONVERT_8BPP:
        if (mode & 0x8000UL) {
            DMA_ScuCopy((void *)VDP2_VRAM_BASE, src, count);
        } else {
            for (i = 0; i < count; i++) {
                *dst++ = *src++;
            }
        }
        break;
    case CPK_BMP_CONVERT_4BPP:
        for (i = 0; i < (count >> 1); i++) {
            *dst++ = *src++;
        }
        break;
    }
}

/* 0x06059D04 */
void cpk_bmp_decode_with_pal(const Uint8 *src, Uint8 *dst, const CpkImgInfo *info, Uint32 mode)
{
    Uint16 colors;

    cpk_bmp_convert_pixels(src, dst, info, mode);
    colors = info->colors;
    if (colors == 0) {
        colors = 256;
    }
    cpk_bmp_convert_palette(src, g_cpk_palette_shadow, colors, 1);
    g_cpk_palette_bytes = 512;
    g_cpk_palette_flush_enabled = 1;
}

/* 0x06059D5C */
void cpk_vdp2_fade(Uint32 sel, Uint32 surface, Sint16 step)
{
    Sint16 level;
    Sint32 done;

    done = 0;
    if (step > 0) {
        level = -255;
    } else {
        level = 0;
    }
    do {
        if (done == 0) {
            if (step > 0) {
                level += step;
                if (level >= 0) {
                    level = 0;
                    done = 1;
                }
            } else {
                level += step;
                if (level <= -255) {
                    level = -255;
                    done = 1;
                }
            }
            cpk_set_color_offset(sel, surface, level, level, level);
        }
        cpk_gfs_stream_poll();
        cpk_wait_vblank();
        if (g_cpk_reset_requested != 0) {
            break;
        }
        if (done != 0 && g_cpk_read_active == 0) {
            break;
        }
    } while (done == 0);
}

/* 0x06059E08 */
void cpk_wait_frames(Uint32 count)
{
    while (count-- != 0) {
        cpk_wait_vblank();
    }
}

/* 0x06059E3C */
void cpk_bmp_convert_palette(const Uint8 *src, Uint16 *dst, Uint16 count, Uint16 mode)
{
    Uint16 i;
    Uint8 b;
    Uint8 g;
    Uint8 r;

    src += 54;
    for (i = 0; i < count; i++) {
        b = *src++ >> 3;
        g = *src++ >> 3;
        r = *src++ >> 3;
        src++;
        *dst++ = (Uint16)(r + ((Uint32)g << 5) + ((Uint32)b << 10));
    }
    if (mode == 0 || mode == 1) {
        i = (Uint16)(256 - count);
        while (i != 0) {
            *dst++ = 0;
            i--;
        }
    }
}

/* 0x06059EB0 */
void cpk_pal_load_banks(const Uint16 *src, Uint16 bank, Uint16 count)
{
    Uint16 *dst;

    dst = g_cpk_palette_shadow + (bank << 4);
    count <<= 4;
    while (count != 0) {
        *dst++ = *src++;
        count--;
    }
    g_cpk_palette_bytes = 512;
    g_cpk_palette_flush_enabled = 1;
}

/* 0x06059EFC */
void cpk_pal_flush_vblank(void)
{
    Uint16 *dst;

    dst = (Uint16 *)VDP2_CRAM_BASE;
    dst += (g_cpk_palette_flush_enabled & 0x0F00U);
    g_cpk_palette_flush_enabled = 0;
    DMA_ScuCopy(dst, g_cpk_palette_shadow, g_cpk_palette_bytes);
}
