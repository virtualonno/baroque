#include "baroque/brq_internal.h"
#include "baroque/sys.h"

#define WINDOW_0      1
#define WINDOW_1      2
#define WINDOW_SPRITE 4
#define ROTATION_PARAMETER 0x4000
#define COLOR_CALCULATION  0x8000

/* 06089024 */
void SCL_SetWindow(Uint16 window, Uint16 left, Uint16 top, Uint16 right, Uint16 bottom)
{
    SCL_Open();
    SCL_SetWindowX(window, left, right);
    SCL_SetWindowY(window, top, bottom);
    SCL_Close();
}

/* 06089088 */
void SCL_SetWindowX(Uint16 window, Uint16 start, Uint16 end)
{
    SCL_Open();
    switch (g_scl_vdp2_regs.tvmd & 7) {
    case BRQ_WINDOW_TVMD_NORMAL:
    case BRQ_WINDOW_TVMD_DOUBLE:
        start <<= 1;
        end <<= 1;
        break;
    case BRQ_WINDOW_TVMD_320:
    case BRQ_WINDOW_TVMD_352:
    case BRQ_WINDOW_TVMD_640:
    case BRQ_WINDOW_TVMD_704:
        break;
    case BRQ_WINDOW_TVMD_INTERLACE:
    case BRQ_WINDOW_TVMD_INTERLACE_DOUBLE:
        start >>= 1;
        end >>= 1;
        break;
    }
    switch (window) {
    case WINDOW_0:
        g_scl_vdp2_regs.wpsx0 = start;
        g_scl_vdp2_regs.wpex0 = end;
        break;
    case WINDOW_1:
        g_scl_vdp2_regs.wpsx1 = start;
        g_scl_vdp2_regs.wpex1 = end;
        break;
    }
    SCL_Close();
}

/* 0608912c */
void SCL_SetWindowY(Uint16 window, Uint16 start, Uint16 end)
{
    SCL_Open();
    if ((g_scl_vdp2_regs.tvmd & 0xc0) == 0xc0 && (g_scl_vdp2_regs.tvmd & 7) < 4) {
        start <<= 1;
        end <<= 1;
    }
    switch (window) {
    case WINDOW_0:
        g_scl_vdp2_regs.wpsy0 = start;
        g_scl_vdp2_regs.wpey0 = end;
        break;
    case WINDOW_1:
        g_scl_vdp2_regs.wpsy1 = start;
        g_scl_vdp2_regs.wpey1 = end;
        break;
    }
    SCL_Close();
}

/* WCTL contains two surfaces per word. Each window has an area bit and
 * an enable bit; bit 7 selects the logical operation for that surface. */
#define ENABLE_WINDOW(reg, bit, shift) \
    if (windows & (bit)) { g_scl_vdp2_regs.reg |= 2U << (shift); }
#define DISABLE_WINDOW(reg, bit, shift) \
    if (windows & (bit)) { g_scl_vdp2_regs.reg &= ~(2U << (shift)); }
#define SET_WINDOW_BIT(reg, shift, value) \
    g_scl_vdp2_regs.reg = (g_scl_vdp2_regs.reg & ~(1U << (shift))) | ((value) << (shift))
#define SET_WINDOW_AREA(reg, bit, shift) \
    if (windows & (bit)) { SET_WINDOW_BIT(reg, shift, area); }

/* 060891b8 */
void SCL_EnableWindow(Uint16 surfaces, Uint16 windows)
{
    SCL_Open();
    if ((surfaces & SCL_NBG0) || (surfaces & SCL_RBG1)) {
        ENABLE_WINDOW(wctla, WINDOW_0, 0);
        ENABLE_WINDOW(wctla, WINDOW_1, 2);
        ENABLE_WINDOW(wctla, WINDOW_SPRITE, 4);
    }
    if (surfaces & SCL_NBG1) {
        ENABLE_WINDOW(wctla, WINDOW_0, 8);
        ENABLE_WINDOW(wctla, WINDOW_1, 10);
        ENABLE_WINDOW(wctla, WINDOW_SPRITE, 12);
    }
    if (surfaces & SCL_NBG2) {
        ENABLE_WINDOW(wctlb, WINDOW_0, 0);
        ENABLE_WINDOW(wctlb, WINDOW_1, 2);
        ENABLE_WINDOW(wctlb, WINDOW_SPRITE, 4);
    }
    if (surfaces & SCL_NBG3) {
        ENABLE_WINDOW(wctlb, WINDOW_0, 8);
        ENABLE_WINDOW(wctlb, WINDOW_1, 10);
        ENABLE_WINDOW(wctlb, WINDOW_SPRITE, 12);
    }
    if (surfaces & SCL_RBG0) {
        ENABLE_WINDOW(wctlc, WINDOW_0, 0);
        ENABLE_WINDOW(wctlc, WINDOW_1, 2);
        ENABLE_WINDOW(wctlc, WINDOW_SPRITE, 4);
    }
    if (surfaces & SCL_SPR) {
        ENABLE_WINDOW(wctlc, WINDOW_0, 8);
        ENABLE_WINDOW(wctlc, WINDOW_1, 10);
        ENABLE_WINDOW(wctlc, WINDOW_SPRITE, 12);
    }
    if (surfaces & ROTATION_PARAMETER) {
        ENABLE_WINDOW(wctld, WINDOW_0, 0);
        ENABLE_WINDOW(wctld, WINDOW_1, 2);
    }
    if (surfaces & COLOR_CALCULATION) {
        ENABLE_WINDOW(wctld, WINDOW_0, 8);
        ENABLE_WINDOW(wctld, WINDOW_1, 10);
        ENABLE_WINDOW(wctld, WINDOW_SPRITE, 12);
    }
    SCL_Close();
}

/* 06089484 */
void SCL_DisableWindow(Uint16 surfaces, Uint16 windows)
{
    SCL_Open();
    if ((surfaces & SCL_NBG0) || (surfaces & SCL_RBG1)) {
        DISABLE_WINDOW(wctla, WINDOW_0, 0);
        DISABLE_WINDOW(wctla, WINDOW_1, 2);
        DISABLE_WINDOW(wctla, WINDOW_SPRITE, 4);
    }
    if (surfaces & SCL_NBG1) {
        DISABLE_WINDOW(wctla, WINDOW_0, 8);
        DISABLE_WINDOW(wctla, WINDOW_1, 10);
        DISABLE_WINDOW(wctla, WINDOW_SPRITE, 12);
    }
    if (surfaces & SCL_NBG2) {
        DISABLE_WINDOW(wctlb, WINDOW_0, 0);
        DISABLE_WINDOW(wctlb, WINDOW_1, 2);
        DISABLE_WINDOW(wctlb, WINDOW_SPRITE, 4);
    }
    if (surfaces & SCL_NBG3) {
        DISABLE_WINDOW(wctlb, WINDOW_0, 8);
        DISABLE_WINDOW(wctlb, WINDOW_1, 10);
        DISABLE_WINDOW(wctlb, WINDOW_SPRITE, 12);
    }
    if (surfaces & SCL_RBG0) {
        DISABLE_WINDOW(wctlc, WINDOW_0, 0);
        DISABLE_WINDOW(wctlc, WINDOW_1, 2);
        DISABLE_WINDOW(wctlc, WINDOW_SPRITE, 4);
    }
    if (surfaces & SCL_SPR) {
        DISABLE_WINDOW(wctlc, WINDOW_0, 8);
        DISABLE_WINDOW(wctlc, WINDOW_1, 10);
        DISABLE_WINDOW(wctlc, WINDOW_SPRITE, 12);
    }
    if (surfaces & ROTATION_PARAMETER) {
        DISABLE_WINDOW(wctld, WINDOW_0, 0);
        DISABLE_WINDOW(wctld, WINDOW_1, 2);
    }
    if (surfaces & COLOR_CALCULATION) {
        DISABLE_WINDOW(wctld, WINDOW_0, 8);
        DISABLE_WINDOW(wctld, WINDOW_1, 10);
        DISABLE_WINDOW(wctld, WINDOW_SPRITE, 12);
    }
    SCL_Close();
}

/* 06089728 */
void SCL_SetWindowMode(Uint16 surfaces, Uint16 windows, Uint16 logic, Uint16 area)
{
    SCL_Open();
    if ((surfaces & SCL_NBG0) || (surfaces & SCL_RBG1)) {
        SET_WINDOW_BIT(wctla, 7, logic);
        SET_WINDOW_AREA(wctla, WINDOW_0, 0);
        SET_WINDOW_AREA(wctla, WINDOW_1, 2);
        SET_WINDOW_AREA(wctla, WINDOW_SPRITE, 4);
    }
    if (surfaces & SCL_NBG1) {
        SET_WINDOW_BIT(wctla, 15, logic);
        SET_WINDOW_AREA(wctla, WINDOW_0, 8);
        SET_WINDOW_AREA(wctla, WINDOW_1, 10);
        SET_WINDOW_AREA(wctla, WINDOW_SPRITE, 12);
    }
    if (surfaces & SCL_NBG2) {
        SET_WINDOW_BIT(wctlb, 7, logic);
        SET_WINDOW_AREA(wctlb, WINDOW_0, 0);
        SET_WINDOW_AREA(wctlb, WINDOW_1, 2);
        SET_WINDOW_AREA(wctlb, WINDOW_SPRITE, 4);
    }
    if (surfaces & SCL_NBG3) {
        SET_WINDOW_BIT(wctlb, 15, logic);
        SET_WINDOW_AREA(wctlb, WINDOW_0, 8);
        SET_WINDOW_AREA(wctlb, WINDOW_1, 10);
        SET_WINDOW_AREA(wctlb, WINDOW_SPRITE, 12);
    }
    if (surfaces & SCL_RBG0) {
        SET_WINDOW_BIT(wctlc, 7, logic);
        SET_WINDOW_AREA(wctlc, WINDOW_0, 0);
        SET_WINDOW_AREA(wctlc, WINDOW_1, 2);
        SET_WINDOW_AREA(wctlc, WINDOW_SPRITE, 4);
    }
    if (surfaces & SCL_SPR) {
        SET_WINDOW_BIT(wctlc, 15, logic);
        SET_WINDOW_AREA(wctlc, WINDOW_0, 8);
        SET_WINDOW_AREA(wctlc, WINDOW_1, 10);
        SET_WINDOW_AREA(wctlc, WINDOW_SPRITE, 12);
    }
    if (surfaces & ROTATION_PARAMETER) {
        SET_WINDOW_BIT(wctld, 7, logic);
        SET_WINDOW_AREA(wctld, WINDOW_0, 0);
        SET_WINDOW_AREA(wctld, WINDOW_1, 2);
    }
    if (surfaces & COLOR_CALCULATION) {
        SET_WINDOW_BIT(wctld, 15, logic);
        SET_WINDOW_AREA(wctld, WINDOW_0, 8);
        SET_WINDOW_AREA(wctld, WINDOW_1, 10);
        SET_WINDOW_AREA(wctld, WINDOW_SPRITE, 12);
    }
    SCL_Close();
}

#define LWTA0 (g_scl_vdp2_regs.lwta0)
#define LWTA1 (g_scl_vdp2_regs.lwta1)

/* 06089ac0 */
void SCL_SetLineWindowTable(Uint16 windows, Uint32 address)
{
    Uint32 offset;

    SCL_Open();
    offset = ((address - VDP2_VRAM_BASE) >> 2) << 1;
    if (windows & WINDOW_0) {
        g_scl_line_window_0 = address;
        LWTA0 = (LWTA0 & 0x80000000) | offset;
    }
    if (windows & WINDOW_1) {
        g_scl_line_window_1 = address;
        LWTA1 = (LWTA1 & 0x80000000) | offset;
    }
    SCL_Close();
}

/* 06089b48 */
void SCL_EnableLineWindow(Uint16 windows)
{
    SCL_Open();
    if (windows & WINDOW_0) {
        LWTA0 |= 0x80000000;
    }
    if (windows & WINDOW_1) {
        LWTA1 |= 0x80000000;
    }
    SCL_Close();
}

/* 06089ba8 */
void SCL_DisableLineWindow(Uint16 windows)
{
    SCL_Open();
    if (windows & WINDOW_0) {
        LWTA0 &= 0x7fffffff;
    }
    if (windows & WINDOW_1) {
        LWTA1 &= 0x7fffffff;
    }
    SCL_Close();
}
