#include "baroque/brq_internal.h"
#include "baroque/sys.h"
#include "baroque/brq_vram.h"
#include "baroque/brq_hud.h"
#include "baroque/brq_items.h"
#include "hud_tiles.inc"

#define HP_GAUGE BRQ_LWRAM_HP_GAUGE_U32
#define VT_GAUGE BRQ_LWRAM_VT_GAUGE_U32
#define GAUGE_REVERSE 0x100
#define GAUGE_DAMAGE  BRQ_HUD_GAUGE_DAMAGE
#define GAUGE_EMPTY   BRQ_HUD_GAUGE_EMPTY

Uint16 g_brq_hud_flags __attribute__((section(".b0"))) = 0;
Uint16 g_brq_hud_timer __attribute__((section(".b0"))) = 0;
Uint16 g_brq_hud_icon_frame __attribute__((section(".b0"))) = 0;
Uint16 g_brq_hud_hp __attribute__((section(".b0"))) = 0;
Uint16 g_brq_hud_vitality __attribute__((section(".b0"))) = 0;

/* 06073c08 */
void brq_flush_hud(void)
{
    SCL_CopyReg(BRQ_VRAM_HUD_MAP_PTR, BRQ_LWRAM_HUD_MAP_PTR, 0x2000);
}

/* 06073c30 */
void brq_upload_gauge_top(void)
{
    SCL_CopyReg(BRQ_VRAM_HP_GAUGE_PTR, BRQ_LWRAM_HP_GAUGE_PTR, 0x400);
}

/* 06073c58 */
void brq_upload_gauge_bottom(void)
{
    SCL_CopyReg(BRQ_VRAM_VT_GAUGE_PTR, BRQ_LWRAM_VT_GAUGE_PTR, 0x400);
}

/* 06073c80 */
void brq_init_hud(void)
{
    Uint16 *tiles;
    Uint16 i, base;
    Uint32 *hp, *vt;

    tiles = BRQ_LWRAM_HUD_MAP_U16;
    for (i = 0; i < 4096; i++) {
        *tiles++ = 0x400;
    }
    tiles = BRQ_LWRAM_HUD_MAP_AT_U16(0x128UL);
    base = 0x25a0;
    for (i = 0; i < 32; i++) {
        *tiles++ = base++;
    }
    tiles = BRQ_LWRAM_HUD_MAP_AT_U16(0x228UL);
    base = 0x35c0;
    for (i = 0; i < 32; i++) {
        *tiles++ = base++;
    }
    brq_draw_hud_number(g_brq_hud_level_format, BRQ_PLAYER->level);
    brq_set_gauge_tiles(0x2000, 0x2000);
    brq_draw_gauge_values(BRQ_PLAYER->hp, BRQ_PLAYER->hp_limit, 128, 0x2000);
    brq_draw_gauge_values(BRQ_PLAYER->vitality, BRQ_PLAYER->vitality_limit, 256, 0x3000);
    hp = HP_GAUGE;
    vt = VT_GAUGE;
    for (i = 0; i < 256; i++) {
        *hp++ = 0;
        *vt++ = 0;
    }
    brq_paint_gauge(HP_GAUGE, 0, BRQ_PLAYER->hp_limit, 0x480);
    brq_paint_gauge(HP_GAUGE, 0, BRQ_PLAYER->hp, 0x80);
    brq_paint_gauge(VT_GAUGE, 0, BRQ_PLAYER->vitality_limit, 0x480);
    brq_paint_gauge(VT_GAUGE, 0, BRQ_PLAYER->vitality, 0x80);
    SCL_CopyReg(BRQ_VRAM_HUD_TILES_PTR, BRQ_LWRAM_HUD_TILES_PTR, 0x4000);
    SCL_SetColRam(16, BRQ_LWRAM_HUD_PAL, 80, 4);
    brq_flush_hud();
    g_brq_hud_flags = 0;
    g_brq_hud_timer = 60;
    g_brq_hud_icon_frame = 0;
}

/* 06073e2c */
void brq_draw_hud_number(const Uint16 *frame, Uint16 value)
{
    Uint8 digits[2];

    brq_blit_hud(frame, 3, 2, 6, 6);
    if (value < 10) {
        brq_blit_hud(g_brq_hud_digit_base[value], 4, 4, 4, 2);
    } else {
        brq_u32_to_digits(value, digits, 2);
        brq_blit_hud(g_brq_hud_number_tiles[9 + digits[0]], 4, 4, 2, 2);
        brq_blit_hud(g_brq_hud_number_tiles[digits[1]], 6, 4, 2, 2);
    }
}

/* 06073ec8 */
void brq_set_gauge_tiles(Uint16 top, Uint16 bottom)
{
    Uint16 *tiles;

    tiles = BRQ_LWRAM_HUD_MAP_AT_U16(0x112UL);
    tiles[0] = 0x420 + top;
    tiles[1] = 0x421 + top;
    tiles[2] = 0x440 + top;
    tiles[6] = 0x441 + top;
    tiles = BRQ_LWRAM_HUD_MAP_AT_U16(0x212UL);
    tiles[0] = 0x430 + bottom;
    tiles[1] = 0x431 + bottom;
    tiles[2] = 0x440 + bottom;
    tiles[6] = 0x441 + bottom;
}

/* 06073f30 */
void brq_draw_gauge_values(Uint16 value, Uint16 limit, Uint16 row, Uint16 color)
{
    Uint8 digits[3];
    Uint16 *tiles;
    Uint16 hundreds;

    if (row == 128) {
        if (g_brq_objects[0].flags & 0x4000000) {
            color = 0x5000;
        } else if (value <= 33) {
            color = 0x4000;
        }
        brq_set_gauge_tiles(color, 0x2000);
    }
    tiles = BRQ_LWRAM_HUD_MAP_U16;
    tiles += row + 12;
    brq_u32_to_digits(value, digits, 3);
    hundreds = 0;
    if (digits[0]) {
        hundreds = 1;
        tiles[0] = (Uint16)(g_brq_hud_digit_codes[digits[0]] + 0x400) + color;
    } else {
        tiles[0] = 0x400;
    }
    if (digits[1] || hundreds) {
        tiles[1] = (Uint16)(g_brq_hud_digit_codes[digits[1]] + 0x400) + color;
    } else {
        tiles[1] = 0x400;
    }
    tiles[2] = (Uint16)(g_brq_hud_digit_codes[digits[2]] + 0x400) + color;
    brq_u32_to_digits(limit, digits, 3);
    hundreds = 0;
    if (digits[0]) {
        hundreds = 1;
        tiles[4] = (Uint16)(g_brq_hud_digit_codes[digits[0]] + 0x400) + color;
    } else {
        tiles[4] = 0x400;
    }
    if (digits[1] || hundreds) {
        tiles[5] = (Uint16)(g_brq_hud_digit_codes[digits[1]] + 0x400) + color;
    } else {
        tiles[5] = 0x400;
    }
    tiles[6] = (Uint16)(g_brq_hud_digit_codes[digits[2]] + 0x400) + color;
}

/* 06074090 */
void brq_blit_hud(const Uint16 *tiles, Uint16 x, Uint16 y, Uint16 w, Uint16 h)
{
    text_blit_tilemap(BRQ_LWRAM_HUD_MAP_U16, tiles, 0x1400, x, y, w, h);
}

/* 060740c8 */
void brq_paint_gauge(Uint32 *tile, Uint16 start, Uint16 end, Uint16 flags)
{
    Uint32 pattern[8];
    Uint32 mask;
    Uint16 i, bit;

    /* Four points per pixel. The mask selects one column of eight
     * packed pixels; wrap to the adjacent tile at either edge. */
    start >>= 2;
    end >>= 2;
    if (start >= end) {
        return;
    }
    brq_gauge_pattern(pattern, flags);
    mask = 0xf0000000;
    bit = 0x80;
    while (!(flags & bit)) {
        mask >>= 4;
        for (i = 0; i < 8; i++) {
            pattern[i] >>= 4;
        }
        bit >>= 1;
    }
    mask = ~mask;
    while (start <= end) {
        for (i = 0; i < 8; i++) {
            tile[i] = (tile[i] & mask) | pattern[i];
        }
        if (flags & GAUGE_REVERSE) {
            for (i = 0; i < 8; i++) {
                pattern[i] <<= 4;
            }
            mask = (mask << 4) | 15;
        } else {
            for (i = 0; i < 8; i++) {
                pattern[i] >>= 4;
            }
            mask = (mask >> 4) | 0xf0000000;
        }
        if (mask == 0xffffffff) {
            brq_gauge_pattern(pattern, flags);
            if (flags & GAUGE_REVERSE) {
                tile -= 8;
                mask = 0xfffffff0;
                for (i = 0; i < 8; i++) {
                    pattern[i] >>= 28;
                }
            } else {
                tile += 8;
                mask = 0x0fffffff;
            }
        }
        start++;
    }
}

/* 06074210 */
void brq_gauge_pattern(Uint32 *pattern, Uint16 flags)
{
    Uint16 i;

    switch (flags & 0x600) {
    case BRQ_HUD_GAUGE_FILL:
        for (i = 0; i < 8; i++) {
            pattern[i] = BRQ_LWRAM_GAUGE_FILL_PAT[i];
        }
        break;
    case GAUGE_DAMAGE:
        for (i = 0; i < 8; i++) {
            pattern[i] = BRQ_LWRAM_GAUGE_DAMAGE_PAT[i];
        }
        break;
    case GAUGE_EMPTY:
        for (i = 0; i < 8; i++) {
            pattern[i] = BRQ_LWRAM_GAUGE_EMPTY_PAT[i];
        }
        break;
    }
}

/* 060742a4 */
void brq_update_hud(void)
{
    Uint32 *tile;
    Uint16 mask, old, dirty;

    dirty = 0;
    if (g_brq_hud_flags & 0x1024) {
        if (g_brq_hud_flags & 0x1004) {
            brq_draw_gauge_values(BRQ_PLAYER->hp, BRQ_PLAYER->hp_limit, 128, 0x2000);
        }
        if (g_brq_hud_flags & 0x1020) {
            brq_draw_gauge_values(BRQ_PLAYER->vitality, BRQ_PLAYER->vitality_limit, 256, 0x3000);
        }
        g_brq_hud_flags &= ~0x24;
        dirty = 1;
    }
    /* Alternate the level and floor readouts after a period of inactivity. */
    if (!(g_brq_hud_flags & 0x80)) {
        if (g_brq_stage_key & 255) {
            if (g_brq_pads[0].held | g_brq_pads[0].analog_dir_held) {
                if (g_brq_hud_flags & 0x40) {
                    g_brq_hud_flags |= 0x80;
                }
                g_brq_hud_timer = 60;
            } else if (!(g_brq_hud_flags & 0x40)) {
                if (--g_brq_hud_timer == 0) {
                    g_brq_hud_flags |= 0x80;
                    g_brq_hud_timer = 60;
                }
            }
        }
    } else {
        if (g_brq_hud_icon_frame > 4) {
            g_brq_hud_icon_frame = 0;
            g_brq_hud_flags ^= 0xc0;
            if (g_brq_hud_flags & 0x40) {
                if (g_brq_hud_flags & 0x1000) {
                    g_brq_hud_flags = (g_brq_hud_flags & ~0x1000) | 0x80;
                    brq_blit_hud(g_brq_hud_icon_tiles, 3, 2, 6, 6);
                } else {
                    brq_draw_hud_number(g_brq_hud_icon_tiles, g_brq_stage_key & 255);
                }
            } else {
                brq_draw_hud_number(g_brq_hud_level_format, BRQ_PLAYER->level);
            }
        } else {
            brq_blit_hud((g_brq_hud_flags & 0x40) ? g_brq_hud_alt_icon_frames[g_brq_hud_icon_frame] :
                         g_brq_hud_icon_frames[g_brq_hud_icon_frame], 3, 2, 6, 6);
            g_brq_hud_icon_frame++;
        }
        dirty = 1;
    }
    if (dirty) {
        brq_flush_hud();
    }
    brq_tick_vitals();

    /* Increases advance by 16, decreases by 8. The high nibble of the
     * HP cursor delays erasure so the damage pattern remains visible. */
    if (g_brq_hud_flags & 1) {
        tile = HP_GAUGE;
        brq_gauge_cursor(&tile, &mask, g_brq_hud_hp);
        old = g_brq_hud_hp;
        g_brq_hud_hp += 16;
        if ((Sint16)g_brq_hud_hp > BRQ_PLAYER->hp) {
            g_brq_hud_hp = BRQ_PLAYER->hp;
            g_brq_hud_flags &= ~1;
        }
        brq_paint_gauge(tile, old, g_brq_hud_hp, mask);
        brq_upload_gauge_top();
    } else if (g_brq_hud_flags & 2) {
        if (g_brq_hud_hp & 0xf000) {
            g_brq_hud_hp -= 0x1000;
        } else {
            tile = HP_GAUGE;
            brq_gauge_cursor(&tile, &mask, g_brq_hud_hp);
            old = g_brq_hud_hp;
            g_brq_hud_hp -= 8;
            if ((Sint16)g_brq_hud_hp < BRQ_PLAYER->hp) {
                g_brq_hud_hp = BRQ_PLAYER->hp;
                g_brq_hud_flags &= ~2;
            }
            brq_paint_gauge(tile, g_brq_hud_hp, old, mask | 0x500);
        }
        brq_upload_gauge_top();
    }
    if (g_brq_hud_flags & 8) {
        tile = VT_GAUGE;
        brq_gauge_cursor(&tile, &mask, g_brq_hud_vitality);
        old = g_brq_hud_vitality;
        g_brq_hud_vitality += 16;
        if ((Sint16)g_brq_hud_vitality > BRQ_PLAYER->vitality) {
            g_brq_hud_vitality = BRQ_PLAYER->vitality;
            g_brq_hud_flags &= ~8;
        }
        brq_paint_gauge(tile, old, g_brq_hud_vitality, mask);
        brq_upload_gauge_bottom();
    } else if (g_brq_hud_flags & 0x10) {
        tile = VT_GAUGE;
        brq_gauge_cursor(&tile, &mask, g_brq_hud_vitality);
        old = g_brq_hud_vitality;
        g_brq_hud_vitality -= 8;
        if ((Sint16)g_brq_hud_vitality < BRQ_PLAYER->vitality) {
            g_brq_hud_vitality = BRQ_PLAYER->vitality;
            g_brq_hud_flags &= ~0x10;
        }
        brq_paint_gauge(tile, g_brq_hud_vitality, old, mask | 0x500);
        brq_upload_gauge_bottom();
    }
}

/* 0607463c */
void brq_flash_gauges(void)
{
    g_brq_hud_flags |= 0x1080;
    g_brq_hud_timer = 60;
}

/* 06074660 */
void brq_gain_hp(Uint16 amount)
{
    brq_erase_hp_tail();
    brq_paint_gauge(HP_GAUGE, 0, BRQ_PLAYER->hp, 0x80);
    g_brq_hud_hp = BRQ_PLAYER->hp;
    brq_change_hp(g_brq_objects, amount);
    g_brq_hud_flags = (g_brq_hud_flags & ~2) | 5;
}

/* 060746dc */
void brq_lose_hp(Uint16 amount)
{
    Uint32 *tile;
    Uint16 mask;

    brq_erase_hp_tail();
    if (g_brq_hud_flags & 1) {
        brq_paint_gauge(HP_GAUGE, 0, BRQ_PLAYER->hp, 0x80);
    }
    g_brq_hud_hp = BRQ_PLAYER->hp;
    brq_change_hp(g_brq_objects, -amount);
    if (amount > 4) {
        tile = HP_GAUGE;
        brq_gauge_cursor(&tile, &mask, BRQ_PLAYER->hp);
        brq_paint_gauge(tile, BRQ_PLAYER->hp, g_brq_hud_hp, mask | GAUGE_DAMAGE);
        g_brq_hud_hp |= 0x8000;
    }
    g_brq_hud_flags = (g_brq_hud_flags & ~1) | 6;
}

/* 060747b0 */
void brq_gain_vitality(Uint16 amount)
{
    brq_erase_vitality_tail();
    brq_paint_gauge(VT_GAUGE, 0, BRQ_PLAYER->vitality, 0x80);
    g_brq_hud_vitality = BRQ_PLAYER->vitality;
    brq_change_vitality(amount);
    g_brq_hud_flags = (g_brq_hud_flags & ~0x10) | 0x28;
}

/* 06074828 */
void brq_lose_vitality(Uint16 amount)
{
    brq_erase_vitality_tail();
    if (g_brq_hud_flags & 8) {
        brq_paint_gauge(VT_GAUGE, 0, BRQ_PLAYER->vitality, 0x80);
    }
    g_brq_hud_vitality = BRQ_PLAYER->vitality;
    brq_change_vitality(-amount);
    g_brq_hud_flags = (g_brq_hud_flags & ~8) | 0x30;
}

/* 060748a0 */
void brq_gauge_cursor(Uint32 **tile, Uint16 *mask, Uint16 value)
{
    Uint16 bit;

    value >>= 2;
    *tile += value & 0xfff8;
    value &= 7;
    bit = 0x80;
    while (value) {
        bit >>= 1;
        value--;
    }
    *mask = bit;
}

/* 060748d4 */
void brq_erase_hp_tail(void)
{
    Uint32 *tile = HP_GAUGE;
    Uint16 mask;

    brq_gauge_cursor(&tile, &mask, BRQ_PLAYER->hp);
    brq_paint_gauge(tile, BRQ_PLAYER->hp, BRQ_PLAYER->hp_limit, mask | GAUGE_EMPTY);
}

/* 0607493c */
void brq_erase_vitality_tail(void)
{
    Uint32 *tile = VT_GAUGE;
    Uint16 mask;

    brq_gauge_cursor(&tile, &mask, BRQ_PLAYER->vitality);
    brq_paint_gauge(tile, BRQ_PLAYER->vitality, BRQ_PLAYER->vitality_limit, mask | GAUGE_EMPTY);
}
