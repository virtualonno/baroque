/* Glyph expansion, text rendering and indexed backgrounds. */
#include "baroque/cpk_movie.h"

static Uint8 g_cpk_glyph_pixels[256];
Uint32 g_cpk_glyph_palette __attribute__((section(".cbss"))) = 0;

/* The font stores four 8x8 tiles per glyph. Spread each pair of bits
 * into a byte, adding the palette base only to nontransparent pixels. */
void cpk_unpack_glyph(const Uint8 *font, Uint16 glyph)
{
    Uint32 offsets[4] = {0, 2, 32, 34};
    const Uint16 *src;
    Uint32 *out;
    Uint16 tile, row;
    Uint32 bits, colors, pixels, mask1, mask2;
    Uint32 *palette;

    src = (const Uint16 *)font + glyph * 32;
    for (tile = 0; tile < 4; tile++) {
        out = (Uint32 *)g_cpk_glyph_pixels;
        out += offsets[tile];
        for (row = 0; row < 8; row++) {
            palette = &g_cpk_glyph_palette;
            mask1 = 0xf00;
            mask2 = 0xf0000;
            bits = *src;

            colors = 0;
            pixels = ((bits & 0xc000) << 10) | ((bits & 0x3000) << 4)
                   | ((bits & 0xc00) >> 2) | ((bits & 0x300) >> 8);
            if (pixels & 0x0f) colors |= *palette & 0xff;
            if (pixels & mask1) colors |= *palette & 0xff00;
            if (pixels & mask2) colors |= *palette & 0xff0000;
            if (pixels & 0x0f000000) colors |= *palette & 0xff000000;
            *out++ = pixels + colors;

            colors = 0;
            pixels = ((bits & 0xc0) << 18) | ((bits & 0x30) << 12)
                   | ((bits & 0x0c) << 6) | (bits & 3);
            if (pixels & 0x0f) colors |= *palette & 0xff;
            if (pixels & mask1) colors |= *palette & 0xff00;
            if (pixels & mask2) colors |= *palette & 0xff0000;
            if (pixels & 0x0f000000) colors |= *palette & 0xff000000;
            *out = pixels + colors;
            out += 3;
            src++;
        }
    }
}

/* 0x0605A0B4 */
void cpk_text_set_box(Uint16 x, Uint16 y, Uint16 width, Uint16 spacing, Uint32 line_gap)
{
    g_cpk_text_left = g_cpk_text_x = x;
    g_cpk_text_top = g_cpk_text_y = y;
    g_cpk_text_width = width;
    g_cpk_char_spacing = spacing;
    g_cpk_line_gap = line_gap;
}

void cpk_draw_vram_glyph(const Uint8 *font, Uint16 glyph, Uint16 x, Uint16 y)
{
    Sint32 column, row;
    Uint8 *dst;

    cpk_unpack_glyph(font, glyph);
    /* The high half of each scroll register is the integer pixel offset. */
    column = x + *(SaturnSint16Alias *)&g_cpk_menu_scroll_x;
    row = (y + *(SaturnSint16Alias *)&g_cpk_menu_scroll_y) & 511;
    dst = (Uint8 *)VDP2_VRAM_BASE + (row << 9) + column;
    cpk_vram_blit_2d((Uint32 *)g_cpk_glyph_pixels, dst, 16, 16, CPK_BITMAP_MODE_8BPP);
}

/* Attribute bit 7 repeats the glyph on the other 256-line page. */
Uint8 *cpk_text_step_vram(const Uint8 *font, Uint8 *str, Uint8 attr)
{
    Uint32 ch, lead, code;
    Uint16 glyph;
    Uint32 color, both_pages;

    both_pages = attr & 0x80;
    attr &= 15;
    attr <<= 2;
    color = attr;
    g_cpk_glyph_palette = color | (color << 8) | (color << 16) | (color << 24);

next:
    ch = *str++;
    if (ch == 0xfe) {
        g_cpk_text_x = g_cpk_text_left;
        g_cpk_text_y = (Sint16)g_cpk_line_gap + 16 + g_cpk_text_y;
        goto next;
    }
    if (ch == 0xff)
        return NULL;

    lead = 0xf7;
    if (ch > lead) {
        code = ch - lead;
        glyph = code << 8;
        glyph |= *str++;
        cpk_draw_vram_glyph(font, glyph, g_cpk_text_x, g_cpk_text_y);
        if (both_pages)
            cpk_draw_vram_glyph(font, glyph, g_cpk_text_x, g_cpk_text_y ^ 256);
        g_cpk_text_x = (16 + g_cpk_char_spacing) + g_cpk_text_x;
    } else {
        glyph = ch;
        cpk_draw_vram_glyph(font, glyph, g_cpk_text_x, g_cpk_text_y);
        if (both_pages)
            cpk_draw_vram_glyph(font, glyph, g_cpk_text_x, g_cpk_text_y ^ 256);
        g_cpk_text_x = (16 + g_cpk_char_spacing) + g_cpk_text_x;
    }

    if (ch == 0xff)
        return NULL;
    return str;
}

void cpk_fill_text_rows(Uint16 rows, Uint32 pattern)
{
    Uint16 x, y;

    x = g_cpk_text_x = g_cpk_text_left;
    y = g_cpk_text_y = g_cpk_text_top;
    cpk_vram_fill_rect8(x, y, g_cpk_text_width * 16, rows * 16, pattern);
}

/* 0x0605A2CC */
void cpk_vram_fill_rect8(Uint16 x, Uint16 y, Uint16 width, Uint16 height, Uint32 pattern)
{
    Uint8 *row;
    Uint32 *dst;
    Uint16 line;
    Uint16 col;

    row = (Uint8 *)VDP2_VRAM_BASE;
    row += ((Uint32)y << 9) + x;
    dst = (Uint32 *)row;
    for (line = 0; line < height; line++) {
        for (col = 0; col < (Uint16)(width >> 2); col++) {
            *dst++ = pattern;
        }
        row += 512;
        dst = (Uint32 *)row;
    }
}

/* 0x0605A328 */
Uint16 cpk_pal_fade_step_down(Uint32 mode, Uint16 *pal, Uint16 count)
{
    Uint16 active;
    Uint16 i;
    Uint16 col;
    Uint8 r;
    Uint8 g;
    Uint8 b;

    active = 0;
    if (mode == 0) {
        for (i = 0; i < count; i++, pal++) {
            col = *pal;
            r = (Uint8)(col & 0x1FU);
            g = (Uint8)((col >> 5) & 0x1FU);
            b = (Uint8)((col >> 10) & 0x1FU);
            if ((r | g | b) != 0) {
                active++;
                if (r != 0) {
                    r--;
                }
                if (g != 0) {
                    g--;
                }
                if (b != 0) {
                    b--;
                }
                *pal = (Uint16)(r + ((Uint32)g << 5) + ((Uint32)b << 10));
            }
        }
        return active;
    }
    return 0;
}

/* 0x0605A3B8 */
void cpk_load_lz_bmp_8bpp(const Uint8 *lz_data)
{
    Uint8 *bmp_buf;
    Uint8 *pix_buf;
    Uint32 size;

    size = cpk_lz_get_size(lz_data);
    bmp_buf = cpk_mem_alloc(size);
    cpk_lz_decompress(size, lz_data + 12, (Uint8 *)bmp_buf);
    cpk_bmp_parse_header((const Uint8 *)bmp_buf, &g_cpk_bitmap_info);
    pix_buf = cpk_mem_alloc((Uint32)g_cpk_bitmap_info.width * (Uint32)g_cpk_bitmap_info.height);
    cpk_bmp_decode_with_pal((const Uint8 *)bmp_buf, (Uint8 *)pix_buf, &g_cpk_bitmap_info, CPK_BITMAP_MODE_8BPP);
    cpk_vram_blit_2d((const Uint32 *)pix_buf, (Uint8 *)VDP2_VRAM_BASE, g_cpk_bitmap_info.width, g_cpk_bitmap_info.height, CPK_BITMAP_MODE_8BPP);
    cpk_mem_free(&bmp_buf);
    cpk_mem_free(&pix_buf);
}

/* 0x0605A464 */
void cpk_load_lz_bmp_4bpp(const Uint8 *lz_data)
{
    Uint8 *bmp_buf;
    Uint8 *pix_buf;
    Uint32 size;

    size = cpk_lz_get_size(lz_data);
    bmp_buf = cpk_mem_alloc(size);
    cpk_lz_decompress(size, lz_data + 12, (Uint8 *)bmp_buf);
    cpk_bmp_parse_header((const Uint8 *)bmp_buf, &g_cpk_bitmap_info);
    pix_buf = cpk_mem_alloc((Sint32)((Uint32)g_cpk_bitmap_info.width * (Uint32)g_cpk_bitmap_info.height) / 2);
    cpk_bmp_decode_with_pal((const Uint8 *)bmp_buf, (Uint8 *)pix_buf, &g_cpk_bitmap_info, CPK_BITMAP_MODE_4BPP);
    cpk_vram_blit_2d((const Uint32 *)pix_buf, (Uint8 *)VDP2_VRAM_BASE, g_cpk_bitmap_info.width, g_cpk_bitmap_info.height, CPK_BITMAP_MODE_4BPP);
    cpk_mem_free(&bmp_buf);
    cpk_mem_free(&pix_buf);
}

/* Copy the 16x16 glyph a row at a time. Tighter spacing can put the
 * next glyph on a halfword boundary instead of a longword boundary. */
void cpk_draw_buffer_glyph(const Uint8 *font, Uint16 glyph, Uint32 *line_long, Uint16 stride, Uint16 x, Uint16 y)
{
    Uint32 *src_long, *out_long;
    Uint16 *glyph_row, *line_word, *out_word, *src_word, col, column;

    cpk_unpack_glyph(font, glyph);
    column = x;
    if (g_cpk_char_spacing >= 0) {
        line_long += (y * stride + column) / 4;
        out_long = line_long;
        src_long = (Uint32 *)g_cpk_glyph_pixels;
        for (glyph = 0; glyph < 16; glyph++) {
            *out_long++ = *src_long++;
            *out_long++ = *src_long++;
            *out_long++ = *src_long++;
            *out_long = *src_long++;
            line_long += stride / 4;
            out_long = line_long;
        }
    } else {
        src_word = (Uint16 *)g_cpk_glyph_pixels;
        glyph_row = src_word;
        glyph = 0;
        line_word = (Uint16 *)line_long + (y * stride + column) / 2;
        out_word = line_word;
        for (; glyph < 16; glyph++) {
            for (col = 0; col < 8; col++) {
                *out_word++ = *src_word++;
            }
            glyph_row += 8;
            src_word = glyph_row;
            line_word += stride / 2;
            out_word = line_word;
        }
    }
}

/* Consume line breaks and render one single- or double-byte glyph. */
Uint8 *cpk_text_step_buffer(const Uint8 *font, Uint8 *str, Uint8 *dst, Uint16 stride, Uint8 attr)
{
    Uint32 ch, lead, code;
    Uint16 *xp, *yp;
    Uint16 glyph;
    Uint32 color;

    color = (Uint8)(attr << 2);
    g_cpk_glyph_palette = color | (color << 8) | (color << 16) | (color << 24);

next:
    ch = *str++;
    if (ch == 0xfe) {
        g_cpk_text_x = g_cpk_text_left;
        g_cpk_text_y = (Sint16)g_cpk_line_gap + 16 + g_cpk_text_y;
        goto next;
    }
    if (ch == 0xff)
        return NULL;

    lead = 0xf7;
    if (ch > lead) {
        code = ch - lead;
        glyph = code << 8;
        glyph |= *str++;
        yp = &g_cpk_text_y;
        xp = &g_cpk_text_x;
        cpk_draw_buffer_glyph(font, glyph, (Uint32 *)dst, stride, *xp, *yp);
    } else {
        glyph = ch;
        yp = &g_cpk_text_y;
        xp = &g_cpk_text_x;
        cpk_draw_buffer_glyph(font, glyph, (Uint32 *)dst, stride, *xp, *yp);
    }
    *xp = (16 + g_cpk_char_spacing) + *xp;

    if (ch == 0xff)
        return NULL;
    return str;
}

/* 0x0605A6D8 */
void cpk_text_print_vram(Uint32 offset, Uint16 x, Uint16 y, Uint16 width, Uint16 spacing, Uint16 line_gap, Uint16 attr)
{
    Uint8 *str;

    cpk_text_set_box(x, y, width, spacing, line_gap);
    str = g_cpk_menu_text + offset;
    do {
        str = cpk_text_step_vram(g_cpk_text_font, str, (Uint8)attr);
    } while (str != NULL);
}

/* 0x0605A73C */
void cpk_text_print_buf(Uint8 *str, Uint8 *dst, Uint16 stride, Uint16 x, Uint16 y, Uint16 spacing, Uint16 attr)
{
    cpk_text_set_box(x, y, 20, spacing, 0);
    do {
        str = cpk_text_step_buffer(g_cpk_text_font, str, dst, stride, (Uint8)attr);
    } while (str != NULL);
}
