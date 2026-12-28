#include "records.h"

void cpk_init_records(void)
{
    CpkRecordTable *table = CPK_RECORD_TABLE;
    Uint16 i;
    CpkRecord *record;
    Uint8 *name;

    record = table->entries;
    for (i = 0; i < 50; i++) {
        name = record->name;
        *name++ = 0;
        *name++ = 0;
        *name++ = 0;
        *name++ = 0;
        *name++ = 0;
        *name = 0xFF;
        record->level = 1;
        record->score = 0;
        record->flags = 0;
        record->floor = 0;
        record->state = CPK_RECORD_STATE_DELETED;
        record->time = 0x014996FF;
        record++;
    }
}

void cpk_draw_record_glyph(Uint16 id, Uint16 x, Uint16 y)
{
    Uint8 *src, *dst;
    Uint32 *in, *out;
    Uint16 row, col, width, height;

    in = (Uint32 *)(g_cpk_record_font + g_cpk_record_glyph_rects[id * 4 + 1] * 128 + g_cpk_record_glyph_rects[id * 4]);
    src = (Uint8 *)in;
    out = (Uint32 *)(VDP2_VRAM_U8 + y * 512 + x);
    dst = (Uint8 *)out;
    width = g_cpk_record_glyph_rects[id * 4 + 2];
    height = g_cpk_record_glyph_rects[id * 4 + 3];
    for (row = 0; row < height; row++) {
        for (col = 0; col < width / 4; col++)
            *out++ = *in++;
        src += 128;
        in = (Uint32 *)src;
        dst += 512;
        out = (Uint32 *)dst;
    }
}

void cpk_blit_record_glyph(Uint16 id, Uint8 *dst, Uint16 stride, Uint16 x, Uint16 y)
{
    Uint8 *src;
    Uint32 *in, *out, *line;
    Uint16 row, col, width, height;

    in = (Uint32 *)(g_cpk_record_font + g_cpk_record_glyph_rects[id * 4 + 1] * 128 + g_cpk_record_glyph_rects[id * 4]);
    src = (Uint8 *)in;
    dst = dst + y * stride + x;
    out = (Uint32 *)dst;
    line = out;
    width = g_cpk_record_glyph_rects[id * 4 + 2];
    height = g_cpk_record_glyph_rects[id * 4 + 3];
    for (row = 0; row < height; row++) {
        for (col = 0; col < width / 4; col++)
            *out++ = *in++;
        src += 128;
        in = (Uint32 *)src;
        line += stride / 4;
        out = line;
    }
}

/* Ranking digits are tiles 19..28, followed by a blank tile. */
void cpk_draw_record_number(Uint32 value, Uint16 format, Uint16 x, Uint16 y)
{
    Uint32 divisor;
    Uint16 digit, started;

    switch (format & 0x7f) {
    case CPK_RECORD_NUMBER_ONES: divisor = 1; break;
    case CPK_RECORD_NUMBER_TENS:
        if (value > 100)
            value %= 100;
        divisor = 10;
        break;
    case CPK_RECORD_NUMBER_HUNDREDS: divisor = 100; break;
    case CPK_RECORD_NUMBER_CLOCK: divisor = 10000000; break;
    default: return;
    }
    started = format & 0x80;
    while (divisor) {
        digit = value / divisor;
        if (started || divisor == 1) {
            started++;
            cpk_draw_record_glyph(19 + digit, x, y);
        } else if (digit) {
            started = 1;
            cpk_draw_record_glyph(19 + digit, x, y);
        } else {
            cpk_draw_record_glyph(29, x, y);
        }
        x += 8;
        value %= divisor;
        divisor /= 10;
    }
}

void cpk_blit_record_number(Uint8 *dst, Uint16 stride, Sint32 value, Uint16 format, Uint16 x, Uint16 y)
{
    Uint32 divisor;
    Uint16 digit, started, negative;

    switch (format & 0x7f) {
    case CPK_RECORD_NUMBER_ONES: divisor = 1; break;
    case CPK_RECORD_NUMBER_TENS:
        if (value > 100)
            value %= 100;
        divisor = 10;
        break;
    case CPK_RECORD_NUMBER_HUNDREDS: divisor = 100; break;
    case CPK_RECORD_NUMBER_CLOCK: divisor = 10000000; break;
    default: return;
    }
    started = format & 0x80;
    if (value < 0) {
        value = -value;
        negative = 1;
    } else {
        negative = 0;
    }
    while (divisor) {
        digit = value / divisor;
        if (started || divisor == 1) {
            started++;
            cpk_blit_record_glyph(19 + digit, dst, stride, x, y);
        } else if (digit) {
            started = 1;
            cpk_blit_record_glyph(19 + digit, dst, stride, x, y);
        } else {
            cpk_blit_record_glyph(29, dst, stride, x, y);
        }
        x += 8;
        value %= divisor;
        divisor /= 10;
    }
    if (negative)
        cpk_blit_record_glyph(38, dst, stride, x - 16, y);
}

void cpk_draw_record_page(Uint16 rank, Uint16 page)
{
    CpkRecordTable *table;
    CpkRecord *record;
    Uint32 *out;
    Uint16 selected;
    Uint32 scroll;
    Uint32 hours;
    Uint16 i, y, color;
    Uint8 *str;

    scroll = g_cpk_menu_scroll_y;
    g_cpk_menu_scroll_y = 0;
    cpk_vram_fill_rect8(24, 40, 256, 160, 0);
    table = CPK_RECORD_TABLE;
    record = table->entries;
    selected = table->selected;
    record += rank - 1;
    out = (Uint32 *)g_cpk_record_score_buffer;
    i = 3200;
    do {
        *out++ = 0;
    } while (--i);
    out = (Uint32 *)g_cpk_record_time_buffer;
    i = 3200;
    do {
        *out++ = 0;
    } while (--i);
    y = 40;
    for (i = 0; i < 10; i++) {
        if (rank > 9)
            cpk_draw_record_number(rank, 2, 28, y);
        else
            cpk_draw_record_number(rank, 1, 32, y);
        if (rank == selected)
            color = 2;
        else
            color = 0;
        if (record->state != CPK_RECORD_STATE_DELETED) {
            cpk_text_set_box(56, y, 20, 0, 0);
            str = record->name;
            do {
                str = cpk_text_step_vram(g_cpk_text_font, str, color);
            } while (str);
            cpk_draw_record_number(record->level, 2, 144, y - 1);
            cpk_draw_record_number(record->score, 8, 168, y - 1);
            cpk_blit_record_number(g_cpk_record_score_buffer, 80, record->flags - 1, 3, 0, y - 40);
            switch (record->floor & 0xf00) {
            case CPK_RECORD_FLOOR_NONE:
                cpk_blit_record_glyph(30, g_cpk_record_score_buffer, 80, 44, y - 40);
                break;
            case CPK_RECORD_FLOOR_FIRST:
                if (record->floor & 0xff) {
                    cpk_blit_record_glyph(31, g_cpk_record_score_buffer, 80, 40, y - 40);
                    cpk_blit_record_number(g_cpk_record_score_buffer, 80, record->floor & 0xff, 2, 60, y - 40);
                } else {
                    cpk_blit_record_glyph(32, g_cpk_record_score_buffer, 80, 44, y - 40);
                }
                break;
            case CPK_RECORD_FLOOR_SECOND:
                cpk_blit_record_glyph(34, g_cpk_record_score_buffer, 80, 44, y - 40);
                cpk_blit_record_number(g_cpk_record_score_buffer, 80, record->floor & 0xff, 1, 68, y - 40);
                break;
            case CPK_RECORD_FLOOR_THIRD:
                cpk_blit_record_glyph(37, g_cpk_record_score_buffer, 80, 44, y - 40);
                break;
            }
            hours = record->time / 216000;
            cpk_blit_record_number(g_cpk_record_time_buffer, 80, hours, 0x82, 0, y - 40);
            cpk_blit_record_glyph(33, g_cpk_record_time_buffer, 80, 16, y - 40);
            cpk_blit_record_number(g_cpk_record_time_buffer, 80, record->time / 3600 % 60, 0x82, 24, y - 40);
            switch (record->state) {
            case CPK_RECORD_STATE_VALID:
                cpk_blit_record_glyph(35, g_cpk_record_time_buffer, 80, 48, y - 40);
                break;
            case CPK_RECORD_STATE_EMPTY:
                cpk_blit_record_glyph(36, g_cpk_record_time_buffer, 80, 48, y - 40);
                break;
            }
        }
        y += 16;
        record++;
        rank++;
    }
    if (!page)
        cpk_dma_queue_push(1, (Uint32)g_cpk_record_score_buffer, VDP2_VRAM_BASE + 39 * 512 + 240, 0, 80, 160);
    else
        cpk_dma_queue_push(1, (Uint32)g_cpk_record_time_buffer, VDP2_VRAM_BASE + 39 * 512 + 240, 0, 80, 160);
    g_cpk_menu_scroll_y = scroll;
}

void cpk_remove_record(Uint16 slot)
{
    Uint16 i = 0;
    CpkRecordTable *table = CPK_RECORD_TABLE;
    CpkRecord *record = (CpkRecord *)((Uint32)table | 0x5c);
    CpkSaveSlot *save = (CpkSaveSlot *)((Uint8 *)table + 0x534);
    CpkSaveStats *stats;
    Uint8 count, len;
    Uint32 bytes;
    Uint8 *a, *b;

    stats = &save->stats;
    count = 50;
    do {
        a = record->name;
        b = save->name;
        for (len = 6; len; len--) {
            if (*a++ != *b++)
                break;
        }
        if (!len && record->state == CPK_RECORD_STATE_REMOVED && stats->level == record->level &&
            stats->score == record->score && stats->time == record->time) {
            bytes = (49 - i) * sizeof(CpkRecord);
            a = (Uint8 *)record;
            b = (Uint8 *)(record + 1);
            while (bytes) {
                *a++ = *b++;
                bytes--;
            }
            record = table->entries;
            record += 49;
            record->state = CPK_RECORD_STATE_DELETED;
            if (table->selected == i + 1)
                table->selected = 0;
            else if (table->selected > i + 1)
                table->selected--;
            break;
        }
        record++;
        count--;
        i++;
    } while (count);
}

/* The caller supplies a rank, but the game searches all fifty records
 * by name and player stats. The table base is aligned to 0x1000. */
Uint16 cpk_insert_record(Uint16 slot, CpkSaveSlot *save, Uint8 *name)
{
    CpkRecordTable *table = CPK_RECORD_TABLE;
    CpkRecord *record = (CpkRecord *)((Uint32)table | 0x5c);
    CpkSaveStats *stats;
    Uint8 count, len;
    Uint8 *a, *b;

    count = 50;
    stats = &save->stats;
    do {
        a = record->name;
        b = save->name;
        for (len = 6; len; len--) {
            if (*a++ != *b++)
                break;
        }
        if (!len && record->state == CPK_RECORD_STATE_REMOVED && stats->level == record->level &&
            stats->score == record->score && stats->time == record->time) {
            len = 6;
            a = record->name;
            for (; len; len--)
                *a++ = *name++;
            return 1;
        }
        record++;
    } while (--count);
    return 0;
}

void cpk_draw_frame_side(Uint32 *dst, Uint16 side)
{
    Uint32 *src;
    Uint16 row;

    src = (Uint32 *)(side == 0 ? g_cpk_record_frame_tiles + 24 : g_cpk_record_frame_tiles + 16 * 48 + 24);
    for (row = 0; row < 16; row++) {
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        dst[4] = src[4];
        dst[5] = src[5];
        dst += 128;
        src += 12;
    }
}

const CpkFrameLayout g_cpk_frame_layout = {{
    {0, 0},  {8, 0},  {16, 0},
    {0, 8},  {8, 8},  {16, 8},
    {0, 16}, {8, 16}, {16, 16}
}};

void cpk_draw_frame_tile(Uint32 *dst, Uint16 tile)
{
    CpkFrameLayout layout = g_cpk_frame_layout;
    Uint32 *src;
    Uint16 row;

    src = (Uint32 *)(g_cpk_record_frame_tiles + (tile + layout.tiles)->x + (tile + layout.tiles)->y * 48);
    for (row = 0; row < 8; row++) {
        dst[0] = src[0];
        dst[1] = src[1];
        dst += 128;
        src += 12;
    }
}

void cpk_draw_record_frame(Uint16 x, Uint16 y, Uint16 width, Uint16 height)
{
    Uint16 row, col;
    Uint16 tile;
    Uint16 left = x;
    Uint16 flags = height;

    height &= 127;
    for (row = 0; row < height; row++) {
        for (col = 0; col < width; col++) {
            if (row == 0) {
                if (col == 0) tile = 0;
                else if (col == width - 1) tile = 2;
                else tile = 1;
            } else if (row == height - 1) {
                if (col == 0) tile = 6;
                else if (col == width - 1) tile = 8;
                else tile = 7;
            } else {
                if (col == 0) tile = 3;
                else if (col == width - 1) tile = 5;
                else tile = 4;
            }
            cpk_draw_frame_tile(VDP2_VRAM_PIXEL_U32((y + *(SaturnSint16Alias *)&g_cpk_menu_scroll_y) * 512, x), tile);
            if (flags & 0x80)
                cpk_draw_frame_tile(VDP2_VRAM_PIXEL_U32((y + (*(SaturnSint16Alias *)&g_cpk_menu_scroll_y ^ 256)) * 512, x), tile);
            x += 8;
        }
        y += 8;
        x = left;
    }
}

#include "record_art.inc"
