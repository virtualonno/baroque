#include "video_data.h"
#include "saturn/scl.h"

static __inline__ volatile SclShadow *scl_scroll_shadow(void)
{
    return &g_scl_scroll_shadow;
}

#define SCROLL_SHADOW (*scl_scroll_shadow())

void SCL_SetLineScroll(Uint16 surfaces, Uint16 interval, Uint16 zoom, Uint16 vertical, Uint16 horizontal)
{
    SCL_Open();
    if (surfaces & SCL_NBG0) {
        SCL_REGS.scrctl = (SCL_REGS.scrctl & 0xff00) | (interval << 4) |
                          (zoom << 3) | (vertical << 2) | (horizontal << 1);
    }
    if (surfaces & SCL_NBG1) {
        SCL_REGS.scrctl = (SCL_REGS.scrctl & 0xff) | (interval << 12) |
                          (zoom << 11) | (vertical << 10) | (horizontal << 9);
    }
    SCL_Close();
}

Uint16 SCL_GetLineZoom(Uint16 surface)
{
    switch (surface) {
    case SCL_NBG0:
        return (SCROLL_SHADOW.regs.scrctl >> 3) & 1;
    case SCL_NBG1:
        return (SCROLL_SHADOW.regs.scrctl >> 11) & 1;
    }
    return 0;
}

Uint16 SCL_GetLineScrollX(Uint16 surface)
{
    switch (surface) {
    case SCL_NBG0:
        return (SCROLL_SHADOW.regs.scrctl >> 1) & 1;
    case SCL_NBG1:
        return (SCROLL_SHADOW.regs.scrctl >> 9) & 1;
    }
    return 0;
}

Uint16 SCL_GetLineScrollY(Uint16 surface)
{
    switch (surface) {
    case SCL_NBG0:
        return (SCROLL_SHADOW.regs.scrctl >> 2) & 1;
    case SCL_NBG1:
        return (SCROLL_SHADOW.regs.scrctl >> 10) & 1;
    }
    return 0;
}

void SCL_EnableVerticalCellScroll(Uint16 surfaces)
{
    SCL_Open();
    if (surfaces & SCL_NBG0) {
        SCL_REGS.scrctl |= 1U;
    }
    if (surfaces & SCL_NBG1) {
        SCL_REGS.scrctl |= 0x100U;
    }
    SCL_Close();
}

void SCL_DisableVerticalCellScroll(Uint16 surfaces)
{
    SCL_Open();
    if (surfaces & SCL_NBG0) {
        SCL_REGS.scrctl &= 0xFFFEU;
    }
    if (surfaces & SCL_NBG1) {
        SCL_REGS.scrctl &= 0xFEFFU;
    }
    SCL_Close();
}

Uint16 SCL_GetVerticalCellScroll(Uint16 surface)
{
    switch (surface) {
    case SCL_NBG0:
        return SCROLL_SHADOW.regs.scrctl & 1;
    case SCL_NBG1:
        return (SCROLL_SHADOW.regs.scrctl >> 8) & 1;
    }
    return 0xFFFF;
}

void SCL_SetVerticalCellTable(Uint8 *table)
{
    Uint32 offset;

    SCL_Open();
    scl_vertical_cell = table;
    offset = (Uint32)table - VDP2_VRAM_BASE;
    SCROLL_SHADOW.pairs.cell_table = (offset >> 2) << 1;
    SCL_Close();
}

Uint8 *SCL_GetVerticalCellTable(void)
{
    return (Uint8 *)(VDP2_VRAM_BASE + SCL_PAIRS.cell_table * 2);
}

void SCL_SetLineScrollTable(Uint16 surfaces, Uint8 *table)
{
    Uint32 offset;

    SCL_Open();
    offset = (((Uint32)table - VDP2_VRAM_BASE) >> 2) << 1;
    if (surfaces & SCL_NBG0) {
        scl_line_scroll_0 = table;
        SCL_PAIRS.line_table0 = offset;
    }
    if (surfaces & SCL_NBG1) {
        scl_line_scroll_1 = table;
        SCL_PAIRS.line_table1 = offset;
    }
    SCL_Close();
}

void SCL_SetPositionX(Uint16 surfaces, Uint16 x)
{
    SCL_Open();
    if (surfaces & SCL_NBG0) {
        SCL_PAIRS.x0 = (Uint32)x << 16;
    }
    if (surfaces & SCL_NBG1) {
        SCL_PAIRS.x1 = (Uint32)x << 16;
    }
    if (surfaces & SCL_NBG2) {
        SCL_REGS.scxn2 = x;
    }
    if (surfaces & SCL_NBG3) {
        SCL_REGS.scxn3 = x;
    }
    SCL_Close();
}

void SCL_SetPositionY(Uint16 surfaces, Uint16 y)
{
    SCL_Open();
    if (surfaces & SCL_NBG0) {
        SCL_PAIRS.y0 = (Uint32)y << 16;
    }
    if (surfaces & SCL_NBG1) {
        SCL_PAIRS.y1 = (Uint32)y << 16;
    }
    if (surfaces & SCL_NBG2) {
        SCL_REGS.scyn2 = y;
    }
    if (surfaces & SCL_NBG3) {
        SCL_REGS.scyn3 = y;
    }
    SCL_Close();
}

void SCL_SetPosition(Sint32 surface, Fixed32 x, Fixed32 y)
{
    Uint16 surfaces = surface;
    Uint16 pos_x = x;
    Uint16 pos_y = y;

    SCL_SetPositionX(surfaces, pos_x);
    SCL_SetPositionY(surfaces, pos_y);
}

void SCL_SetScaleX(Uint16 surfaces, Fixed32 scale)
{
    SCL_Open();
    if (surfaces & SCL_NBG0) {
        SCL_PAIRS.zoom_x0 = scale;
    }
    if (surfaces & SCL_NBG1) {
        SCL_PAIRS.zoom_x1 = scale;
    }
    SCL_Close();
}

void SCL_SetScaleY(Uint16 surfaces, Fixed32 scale)
{
    SCL_Open();
    if (surfaces & SCL_NBG0) {
        SCL_PAIRS.zoom_y0 = scale;
    }
    if (surfaces & SCL_NBG1) {
        SCL_PAIRS.zoom_y1 = scale;
    }
    SCL_Close();
}

void SCL_SetWindowScale(Sint32 surface, Fixed32 sx, Fixed32 sy)
{
    Uint16 surfaces = surface;

    SCL_SetScaleX(surfaces, sx);
    SCL_SetScaleY(surfaces, sy);
}

/* Change the coordinate increments around a fixed point on the screen. */
void SCL_SetWindowPos(Uint16 surfaces, Sint32 sx, Sint32 sy, Sint16 x, Sint16 y)
{

    SCL_SetScaleX(surfaces, sx);
    SCL_SetScaleY(surfaces, sy);
    SCL_Open();
    sx = TO_FIXED(x) - sx * x;
    sy = TO_FIXED(y) - sy * y;
    if (surfaces & SCL_NBG0) {
        SCL_PAIRS.x0 += sx;
        SCL_PAIRS.y0 += sy;
    }
    if (surfaces & SCL_NBG1) {
        SCL_PAIRS.x1 += sx;
        SCL_PAIRS.y1 += sy;
    }
    SCL_Close();
}

void SCL_SetReduction(Uint16 surfaces, Uint16 mode)
{
    SCL_Open();
    if (surfaces & SCL_NBG0) {
        SCL_REGS.zmctl = (SCL_REGS.zmctl & 0xFFFC) | mode;
    }
    if (surfaces & SCL_NBG1) {
        SCL_REGS.zmctl = (SCL_REGS.zmctl & 0xFCFF) | (mode << 8);
    }
    SCL_Close();
}

Uint16 SCL_GetReduction(Uint16 surface)
{
    switch (surface) {
    case SCL_NBG0:
        return SCROLL_SHADOW.regs.zmctl & 3;
    case SCL_NBG1:
        return (SCROLL_SHADOW.regs.zmctl >> 8) & 3;
    }
    return 0;
}
