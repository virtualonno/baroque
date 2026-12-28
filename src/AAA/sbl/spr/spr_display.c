#include "saturn/spr.h"

Uint16 g_spr_tv_field_mode __attribute__((section(".cbss"))) = 0;
Uint16 g_spr_tv_interlace __attribute__((section(".cbss"))) = 0;

#define SPR_REGS g_spr_vdp1_regs

void SPR_2SelectTvMode(Uint16 mode, Uint16 erase)
{
    SPR_REGS.tvmr = mode & 7;
    VDP1_REGS->tvmr = SPR_REGS.tvmr;
    g_spr_tv_field_mode = 0;
    g_spr_tv_interlace = 0;
    if ((SPR_REGS.tvmr == 0 || SPR_REGS.tvmr == 1) && erase) {
        g_spr_tv_field_mode = 8;
    }
}

/* The resident entry sets erase/write data and its inclusive rectangle.
 * Horizontal coordinates use units of 8 or 16 pixels depending on TVMR. */
void SPR_2SetTvMode(Sint32 data, Sint32 x0, Sint32 y0, Sint32 x1, Sint32 y1)
{
    Uint16 color = data;
    Uint16 left = x0;
    Uint16 top = y0;
    Uint16 right = x1;
    Uint16 bottom = y1;

    g_spr_clear_color = color;
    g_spr_clip_left = left;
    g_spr_clip_top = top;
    g_spr_clip_right = right;
    g_spr_clip_bottom = bottom;
    right++;
    if (SPR_REGS.tvmr & 1) {
        left >>= 4;
        right >>= 4;
    } else {
        left >>= 3;
        right >>= 3;
    }
    SPR_REGS.ewdr = color;
    *(volatile Uint16 *)(VDP1_REG_BASE + 6) = SPR_REGS.ewdr;
    SPR_REGS.ewlr = ((left & 63) << 9) | (top & 0x1FF);
    SPR_REGS.ewrr = ((right & 127) << 9) | (bottom & 0x1FF);
    *(volatile Uint16 *)(VDP1_REG_BASE + 8) = SPR_REGS.ewlr;
    *(volatile Uint16 *)(VDP1_REG_BASE + 10) = SPR_REGS.ewrr;
}
