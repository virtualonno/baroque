#include "baroque/brq_internal.h"
#include "saturn/types.h"
#include "saturn/sh2.h"
#include "saturn/vdp2.h"
#include "baroque/brq_vram.h"
#include "baroque/sys.h"
#include "baroque/bright.h"
#include "baroque/brq_player.h"

void brq_scroll_messages(void);
void brq_update_messages(void);
void text_clear_sub_window(void);

/* File-local text engine state */
static Uint8  *g_text_ptr;
static Uint8  *g_text_start;
static Uint16  g_text_next_tile;
static Uint16  g_text_flags;
static Uint16  g_text_base_tile;
static Uint16  g_text_color;
static Uint16  g_text_speed;
static Uint16  g_text_timer;
static Uint16  g_text_param;
static Uint16  g_text_col;
static Uint16  g_text_row;
static Uint16  g_text_margin;
static Uint32 *g_text_vram_cursor;
static Uint16  g_glyph_cache_code[BRIGHT_GLYPH_CACHE_SIZE];
static Uint16  g_glyph_cache_tile[BRIGHT_GLYPH_CACHE_SIZE];
static Uint16  g_text_bcd_saved;
static Uint16  g_text_bcd_cur;
static Uint16  s_text_msg_timer;
static Uint16  s_text_msg_slot;
static Uint16  s_text_msg_row;

/* The four message lines share the main text engine and cycle through
 * separate glyph slots. The line cursor advances two tile rows at a time. */

#define TEXT_ADVANCE_PRESSED (g_brq_pad_trigger & *(SaturnUint16Alias *)g_brq_player_work)

static __inline__ void brq_finish_text(void)
{
    if (!(g_text_flags & 0x10)) {
        text_clear_and_flush(0, 0, 63, 63);
        brq_finish_text_command();
    } else {
        Uint32 saved = g_brq_text_command_address;
        brq_finish_text_command();
        g_brq_text_command_address = saved;
    }
}

void text_init(void)
{
    Uint16 i;
    Uint32 *cell_dst;

    g_text_ptr = NULL;
    g_text_flags = 0;
    g_text_base_tile = 0;

    cell_dst = (Uint32 *)BAROQUE_LWRAM_TEXT_CELLS;
    for (i = 0; i < 32; i++) {
        *cell_dst++ = 0;
    }

    text_clear_rect(0, 0, 63, 63);

    g_glyph_cache_code[0] = 0;
    g_glyph_cache_tile[0] = g_text_base_tile;
    for (i = 1; i < BRIGHT_GLYPH_CACHE_SIZE; i++) {
        g_glyph_cache_tile[i] = 0xFFFFU;
        g_glyph_cache_code[i] = 0xFFFFU;
    }

    g_brq_text_command_address = 0;
    DMA_CpuAllCopy4((Uint32 *)VDP2_VRAM_A0, (const Uint32 *)BAROQUE_LWRAM_TEXT_CELLS, 0x1500U);
    while (DMA_CpuAllResult() == DMA_CPU_BUSY) {
    }

    DMA_CpuAllCopy4((Uint32 *)VDP2_VRAM_B0, (const Uint32 *)BAROQUE_LWRAM_TEXT_MAP, 0x0800U);
    while (DMA_CpuAllResult() == DMA_CPU_BUSY) {
    }

    SCL_SetColRam(0, (const Rgb15 *)BAROQUE_LWRAM_PALETTE, 16, 1);
    text_clear_sub_window();
}

void text_begin_box(Uint8 *str, Uint16 col, Uint16 row, Uint16 flags,
                    Uint32 win_rect, Uint16 speed, Uint16 param)
{
    Uint16 max_len = 0;
    Uint16 cur_len;
    Uint16 lines = 0;

    g_brq_player_work[6] |= 0x10UL;
    SCL_SetWindowScale(1, FIXED_ONE, FIXED_ONE);
    g_text_color = ((flags >> 10) & 0x3CU);
    g_text_ptr = g_text_start = str;

    max_len = 0;
    cur_len = 0;
    do {
        if (*g_text_ptr == 0xFEU) {
            if (cur_len > max_len) {
                max_len = cur_len;
            }
            cur_len = 0;
            g_text_ptr++;
        } else {
            cur_len++;
            if ((*g_text_ptr & 0xF8U) == 0xF8U) {
                g_text_ptr += 2;
            } else {
                g_text_ptr++;
            }
        }
    } while (*g_text_ptr != 0xFFU);
    if (cur_len > max_len) {
        max_len = cur_len;
    }

    g_text_ptr = str;
    lines = 1;
    do {
        if (*g_text_ptr == 0xFEU) {
            lines++;
        }
        if ((*g_text_ptr & 0xF8U) == 0xF8U) {
            g_text_ptr += 2;
        } else {
            g_text_ptr++;
        }
    } while (*g_text_ptr != 0xFFU);

    if (flags & 4U) {
        cur_len = max_len;
        max_len = lines;
        lines = cur_len;
    }

    if (col == 0xFFFFU) {
        g_text_col = (Uint16)(22 - max_len);
    } else {
        g_text_col = col;
    }

    if (row == 0xFFFFU) {
        g_text_row = (Uint16)(14 - lines);
    } else {
        g_text_row = row;
    }

    if (flags & 2U) {
        g_text_margin = g_text_col;
    } else {
        g_text_margin = g_text_row;
    }

    if (win_rect != 0) {
        if (col == 0xFFFFU) {
            max_len = ((max_len + g_text_col + g_text_col) << 3) - ((max_len & 1) << 3);
        } else {
            max_len = (max_len + g_text_col + g_text_col) << 3;
        }

        if (row == 0xFFFFU) {
            lines = ((lines + g_text_row + g_text_row) << 3) - ((lines & 1) << 3);
        } else {
            lines = (lines + g_text_row + g_text_row) << 3;
        }

        SCL_SetWindowPos(1,
                         (Sint32)((win_rect & 0xFFFF0000UL) >> 8),
                         (Sint32)((win_rect & 0x0000FFFFUL) << 8),
                         (Sint16)max_len,
                         (Sint16)lines);
    }

    g_text_ptr = str;
    g_text_speed = speed;
    g_text_timer = 0;
    g_text_param = param;
    g_text_flags = flags & 0x3EU;
    if (!(flags & 1U)) {
        text_reset_glyph_cursor(0);
        text_clear_rect(0, 0, 63, 63);
    }
}

Uint16 text_get_flags(void)
{
    return g_text_flags;
}

void text_set_speed(Uint16 speed)
{
    g_text_speed = speed;
    g_text_timer = 0;
}

void text_set_param(Uint16 param)
{
    g_text_param = param;
}

Uint16 text_get_param(void)
{
    return g_text_param;
}

void text_set_flags(Uint16 flags)
{
    g_text_flags = flags;
}

void text_clear_and_flush(Uint16 x0, Uint16 y0, Uint16 x1, Uint16 y1)
{
    text_clear_rect(x0, y0, x1, y1);
    SCL_CopyReg((Uint32 *)VDP2_VRAM_B0, (const Uint32 *)BAROQUE_LWRAM_TEXT_MAP, 0x2000);
    g_text_flags = 0;
}

void text_clear_rect(Uint16 x0, Uint16 y0, Uint16 x1, Uint16 y1)
{
    Uint16 x;
    Uint16 y;
    Uint16 *row_ptr;

    for (y = y0; y <= y1; y++) {
        row_ptr = (Uint16 *)BAROQUE_LWRAM_TEXT_MAP;
        row_ptr += (y << 6) + x0;
        for (x = x0; x <= x1; x++) {
            *row_ptr++ = g_text_base_tile;
        }
    }
}

/* 06072f0c */
void brq_tick_text(void)
{
    brq_update_messages();
    if (!g_text_flags)
        return;
    if (!g_text_ptr) {
        brq_execute_text_command();
        if (g_text_param) {
            g_text_param--;
            if (TEXT_ADVANCE_PRESSED && !(g_text_flags & 0x20))
                g_text_param = 0;
            if (!g_text_param)
                brq_finish_text();
        } else if (TEXT_ADVANCE_PRESSED && !(g_text_flags & 0x20)) {
            brq_finish_text();
        }
    } else {
        if (TEXT_ADVANCE_PRESSED && !(g_text_flags & 0x20))
            text_set_speed(0);
        if (g_text_timer && --g_text_timer)
            return;
        g_text_timer = g_text_speed;
        if (g_text_flags & 6)
            text_render_string(g_text_flags & 8);
        if (*g_text_ptr == 0xff)
            g_text_ptr = NULL;
        text_flush_vram();
    }
}

void text_flush_vram(void)
{
    SCL_CopyReg((Uint32 *)VDP2_VRAM_A0, (const Uint32 *)BAROQUE_LWRAM_TEXT_CELLS, 0x5400);
    SCL_CopyReg((Uint32 *)VDP2_VRAM_B0, (const Uint32 *)BAROQUE_LWRAM_TEXT_MAP, 0x2000);
}

/* 060730b4 */
void brq_execute_text_command(void)
{
    BrqPlayerRecord *record;

    if (g_brq_text_command_address != g_brq_text_start_address || (Uint16)(g_brq_text_command & (Sint16)0x8000))
        return;
    if (g_brq_text_command & 1) {
        record = &BRQ_PLAYER->records[g_brq_text_record_index];
        record->state = (record->state + 1) | 0x8000UL;
    }
    /* The command selects both the operation and its byte, word or long width. */
    switch (g_brq_text_command & 0xff00) {
    case BRQ_TEXT_COMMAND_INC_BYTE: (*(Uint8 *)g_brq_text_operand)++; break;
    case BRQ_TEXT_COMMAND_INC_WORD: (*(SaturnUint16Alias *)g_brq_text_operand)++; break;
    case BRQ_TEXT_COMMAND_INC_LONG: (*(SaturnUint32Alias *)g_brq_text_operand)++; break;
    case BRQ_TEXT_COMMAND_SET_BYTE: *(Uint8 *)g_brq_text_operand = g_brq_text_value_byte; break;
    case BRQ_TEXT_COMMAND_SET_WORD: *(SaturnUint16Alias *)g_brq_text_operand = g_brq_text_value_word; break;
    case BRQ_TEXT_COMMAND_SET_LONG: *(SaturnUint32Alias *)g_brq_text_operand = g_brq_text_value; break;
    case BRQ_TEXT_COMMAND_COPY_BYTE: *(Uint8 *)g_brq_text_operand = *(Uint8 *)g_brq_text_value; break;
    case BRQ_TEXT_COMMAND_COPY_WORD: *(SaturnUint16Alias *)g_brq_text_operand = *(SaturnUint16Alias *)g_brq_text_value; break;
    case BRQ_TEXT_COMMAND_COPY_LONG: *(SaturnUint32Alias *)g_brq_text_operand = *(SaturnUint32Alias *)g_brq_text_value; break;
    case BRQ_TEXT_COMMAND_OR_BYTE: *(Uint8 *)g_brq_text_operand |= g_brq_text_value_byte; break;
    case BRQ_TEXT_COMMAND_OR_WORD: *(SaturnUint16Alias *)g_brq_text_operand |= g_brq_text_value_word; break;
    case BRQ_TEXT_COMMAND_OR_LONG: *(SaturnUint32Alias *)g_brq_text_operand |= g_brq_text_value; break;
    case BRQ_TEXT_COMMAND_AND_NOT_BYTE: *(Uint8 *)g_brq_text_operand &= ~g_brq_text_value_byte; break;
    case BRQ_TEXT_COMMAND_AND_NOT_WORD: *(SaturnUint16Alias *)g_brq_text_operand &= ~g_brq_text_value_word; break;
    case BRQ_TEXT_COMMAND_AND_NOT_LONG: *(SaturnUint32Alias *)g_brq_text_operand &= ~g_brq_text_value; break;
    }
    if (g_brq_text_command & 4) {
        void (*callback)(BrqObject *) = g_brq_text_callback;
        callback(g_brq_text_callback_object);
    }
    if (g_brq_text_command & 2)
        BRQ_PLAYER->records[g_brq_text_record_index].state |= 0x8000;
    g_brq_text_command |= 0x8000;
}

void brq_finish_text_command(void)
{
    BrqPlayerRecord *record;

    if (g_brq_text_command_address == g_brq_text_start_address) {
        switch (g_brq_text_command & 0x7f00) {
        case BRQ_TEXT_COMMAND_RECORD_INC:
            record = &BRQ_PLAYER->records[g_brq_text_record_index];
            record->value = (record->value & 0x7fff) + 1;
            break;
        case BRQ_TEXT_COMMAND_RECORD_SET:
            BRQ_PLAYER->records[g_brq_text_record_index].value = g_brq_text_value_word;
            break;
        }
        g_brq_text_command = 0;
        g_brq_text_command_address = 0;
    }
}

void text_render_string(Uint16 use_cache)
{
    Uint16 tile;
    Uint16 *map;
    Uint16 *map_base;

    if (use_cache & 0x40U) {
        map_base = BAROQUE_LWRAM_TEXT_SUBMAP_U16;
    } else {
        map_base = (Uint16 *)BAROQUE_LWRAM_TEXT_MAP;
    }
    use_cache &= (Uint16)~0x40U;

    do {
        if (*g_text_ptr == 0xFEU) {
            if (g_text_flags & 2U) {
                g_text_col = g_text_margin;
                g_text_row += 2;
            } else {
                g_text_row = g_text_margin;
                g_text_col -= 2;
            }
            g_text_ptr++;
        } else {
            tile = text_decode_next_char(use_cache);
            if (tile != 0xFFFFU) {
                map = map_base;
                map += (g_text_row << 6) + g_text_col;
                map[0] = tile;
                map[1] = tile + 1;
                map[64] = tile + 2;
                map[65] = tile + 3;
                if (g_text_flags & 2U) {
                    g_text_col += 2;
                } else {
                    g_text_row += 2;
                }
            }
        }
    } while (g_text_speed == 0 && *g_text_ptr != 0xFFU);
}

Uint16 text_decode_next_char(Uint16 use_cache)
{
    Uint16 idx;
    Uint16 glyph;
    Uint16 digit;

    glyph = 0;
    if (*g_text_ptr == 0xFDU) {
        g_text_ptr++;
        g_text_color = (Uint16)((*g_text_ptr) << 2);
        g_text_ptr++;
    }

    if (*g_text_ptr == 0xFCU) {
        idx = 0xF000U;
        while (idx != 0) {
            digit = g_text_bcd_cur & idx;
            if (digit != idx) {
                g_text_bcd_cur |= idx;
                while ((idx & 0x000FU) == 0) {
                    digit >>= 4;
                    idx >>= 4;
                }
                glyph = (Uint16)(digit + 0xA2U);
                break;
            }
            idx >>= 4;
        }
        if (idx == 0) {
            g_text_ptr++;
            g_text_bcd_cur = g_text_bcd_saved;
            return 0xFFFFU;
        }
    } else {
        if ((*g_text_ptr & 0xF8U) == 0xF8U) {
            glyph = ((*g_text_ptr & 7U) + 1U) << 8;
            glyph |= *(++g_text_ptr);
        } else {
            glyph = *g_text_ptr;
        }
        g_text_ptr++;
    }

    if (use_cache != 0) {
        for (idx = 0; ; idx++) {
            if (g_glyph_cache_code[idx] == 0xFFFFU) {
                g_glyph_cache_code[idx] = glyph;
                g_glyph_cache_tile[idx] = g_text_next_tile;
                text_upload_glyph(glyph);
                g_text_next_tile += 4;
                break;
            }
            if (g_glyph_cache_code[idx] == glyph) {
                break;
            }
        }
        return g_glyph_cache_tile[idx];
    } else if (glyph == 0) {
        return g_text_base_tile;
    } else {
        idx = g_text_next_tile;
        text_upload_glyph(glyph);
        g_text_next_tile += 4;
        return idx;
    }
}

void text_upload_glyph(Uint16 glyph_id)
{
    const Uint16 *src;

    src = (const Uint16 *)(BAROQUE_LWRAM_FONT_2BPP + ((Uint32)glyph_id << 6));
    text_unpack_2bpp_to_4bpp(g_text_vram_cursor, src, g_text_color, 4);
    g_text_vram_cursor += 32;
}

void text_unpack_2bpp_to_4bpp(Uint32 *dst, const Uint16 *src,
                              Uint16 color_nibble, Uint16 tile_count)
{
    Uint16 row;
    Uint32 work;
    Uint32 out;
    Uint32 col_bits;

    do {
        for (row = 0; row < 8; row++, src++) {
            work = *src;
            out = (((work & 0xC000UL) << 14) |
                   ((work & 0x3000UL) << 12) |
                   ((work & 0x0C00UL) << 10) |
                   ((work & 0x0300UL) <<  8) |
                   ((work & 0x00C0UL) <<  6) |
                   ((work & 0x0030UL) <<  4) |
                   ((work & 0x000CUL) <<  2) |
                   ((work & 0x0003UL)));
            col_bits = color_nibble;
            for (work = 0x0000000FUL; work != 0; work <<= 4) {
                if (out & work) {
                    out |= col_bits;
                }
                col_bits <<= 4;
            }
            *dst++ = out;
        }
    } while (--tile_count != 0);
}

void text_reset_glyph_cursor(Uint16 slot)
{
    slot++;
    slot <<= 2;
    g_text_next_tile = (Uint16)(g_text_base_tile + slot);
    g_text_vram_cursor = (Uint32 *)(BAROQUE_LWRAM_TEXT_CELLS + ((Uint32)slot << 5));
}

Uint16 text_draw_string(Uint8 *str, Uint16 col, Uint16 row,
                        Uint16 attr, Uint16 use_cache)
{
    g_text_color = (Uint16)((attr >> 10) & 0x3CU);
    g_text_ptr = str;
    g_text_start = NULL;
    g_text_col = g_text_margin = col;
    g_text_row = row;
    g_text_flags = 2;
    g_text_speed = 0;
    text_render_string(use_cache);
    g_text_ptr = NULL;
    return g_text_col;
}

/* 060737dc */
void brq_set_message_number(Uint16 number)
{
    Uint8 digits[4];

    brq_u32_to_digits(number, digits, 4);
    g_text_bcd_saved = 0xffff;
    if (digits[0]) {
        g_text_bcd_saved &= 0x0fff;
        g_text_bcd_saved |= digits[0] << 12;
    }
    if (digits[1] || g_text_bcd_saved != 0xffff) {
        g_text_bcd_saved &= 0xf0ff;
        g_text_bcd_saved |= digits[1] << 8;
    }
    if (digits[2] || g_text_bcd_saved != 0xffff) {
        g_text_bcd_saved &= 0xff0f;
        g_text_bcd_saved |= digits[2] << 4;
    }
    g_text_bcd_saved &= 0xfff0;
    g_text_bcd_saved |= digits[3];
    g_text_bcd_cur = g_text_bcd_saved;
}

void text_blit_tilemap(Uint16 *dst, const Uint16 *src, Uint16 base_tile,
                       Uint16 x, Uint16 y, Uint16 w, Uint16 h)
{
    Uint16 i;

    dst += (y * 64) + x;
    do {
        for (i = 0; i < w; i++) {
            dst[i] = (Uint16)(*src++ + base_tile);
        }
        dst += 64;
    } while (--h != 0);
}

void text_clear_sub_window(void)
{
    Uint16 *dst;
    Uint16 i;

    dst = BAROQUE_LWRAM_TEXT_SUBMAP_U16;
    for (i = 0x0200U; i != 0U; i--) {
        *dst++ = 0U;
    }
    s_text_msg_timer = 0U;
    s_text_msg_slot = 0U;
    s_text_msg_row = 0U;
}

/* The message strip borrows the renderer while the main text box is paused. */
void brq_draw_message(const Uint32 *message, Uint16 number, Uint32 text)
{
    Uint8 *saved_ptr;
    Uint8 *saved_start;
    Uint32 saved_next_tile;
    Uint32 saved_flags;
    Uint32 saved_color;
    Uint32 saved_speed;
    Uint32 saved_timer;
    Uint32 saved_param;
    Uint32 saved_col;
    Uint32 saved_row;
    Uint32 saved_margin;
    Uint32 *saved_vram_cursor;
    Uint16 col, row;
    Uint32 token;

    saved_ptr = g_text_ptr;
    saved_start = g_text_start;
    saved_next_tile = g_text_next_tile;
    saved_flags = g_text_flags;
    saved_color = g_text_color;
    saved_speed = g_text_speed;
    saved_timer = g_text_timer;
    saved_param = g_text_param;
    saved_col = g_text_col;
    saved_row = g_text_row;
    saved_margin = g_text_margin;
    saved_vram_cursor = g_text_vram_cursor;

    text_reset_glyph_cursor(g_brq_text_glyph_starts[s_text_msg_slot]);
    if (s_text_msg_row == 8)
        brq_scroll_messages();
    s_text_msg_timer = 60;
    col = 3;
    row = s_text_msg_row;
    brq_set_message_number(number);
    while ((token = *message++) != 0) {
        if (token == 1) {
            if (text & 1) {
                text &= ~1UL;
                col = text_draw_string(((Uint8 **)text)[0], col, row, 0, 64) - 2;
                col = text_draw_string(((Uint8 **)text)[1], col, row, 0, 64);
            } else {
                col = text_draw_string((Uint8 *)text, col, row, 0, 64);
            }
        } else {
            col = text_draw_string((Uint8 *)token, col, row, 0, 64);
        }
    }
    SCL_CopyReg(BRQ_VRAM_MSG_CELLS_U32, BAROQUE_LWRAM_MSG_CELLS_U32, 0x2c00);
    SCL_CopyReg(BRQ_VRAM_MSG_MAP_U32, BAROQUE_LWRAM_TEXT_SUBMAP_U32, 0x400);
    s_text_msg_slot = (s_text_msg_slot + 1) & 3;
    s_text_msg_row += 2;
    if (s_text_msg_row > 8)
        s_text_msg_row = 8;

    g_text_ptr = saved_ptr;
    g_text_start = saved_start;
    g_text_next_tile = saved_next_tile;
    g_text_flags = saved_flags;
    g_text_color = saved_color;
    g_text_speed = saved_speed;
    g_text_timer = saved_timer;
    g_text_param = saved_param;
    g_text_col = saved_col;
    g_text_row = saved_row;
    g_text_margin = saved_margin;
    g_text_vram_cursor = saved_vram_cursor;
}

/* 06073b5c */
void brq_scroll_messages(void)
{
    Uint16 *dst, *src;
    Uint16 i;

    dst = BAROQUE_LWRAM_TEXT_SUBMAP_U16;
    src = BAROQUE_LWRAM_TEXT_SUBMAP_NEXT_U16;
    for (i = 0; i < 384; i++) {
        *dst++ = *src++;
    }
    for (i = 0; i < 128; i++) {
        *dst++ = 0;
    }
    if (s_text_msg_row) {
        s_text_msg_row -= 2;
        s_text_msg_timer = 15;
    }
}

/* 06073bbc */
void brq_update_messages(void)
{
    if (s_text_msg_timer && --s_text_msg_timer == 0) {
        brq_scroll_messages();
        SCL_CopyReg(BRQ_VRAM_MSG_MAP_U32, BAROQUE_LWRAM_TEXT_SUBMAP_U32, 0x400);
    }
}
