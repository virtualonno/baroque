#include "saturn/scl.h"

void SCL_SetRotationBanks(Uint16 bank_a0, Uint16 bank_a1, Uint16 bank_b0, Uint16 bank_b1)
{
    SCL_Open();
    SCL_REGS.ramctl = (SCL_REGS.ramctl & 0xFF00) | bank_a0 | (bank_a1 << 2) |
                      (bank_b0 << 4) | (bank_b1 << 6);
    SCL_Close();
}

void SCL_SetScreenOverPattern(Uint16 surfaces, Uint16 pattern)
{
    SCL_Open();
    if (surfaces & SCL_RBG0) {
        SCL_REGS.ovpnra = pattern;
    }
    if (surfaces & SCL_RBG1) {
        SCL_REGS.ovpnrb = pattern;
    }
    SCL_Close();
}

void SCL_SetRotationMode(Uint16 mode)
{
    SCL_Open();
    SCL_REGS.rpmd = mode;
    SCL_Close();
}

void SCL_SetRotationTableAddress(Uint32 offset)
{
    Uint16 low;
    Uint32 high;

    SCL_Open();
    offset -= VDP2_VRAM_BASE;
    low = offset >> 1;
    high = (offset >> 8) & 0xfff;
    SCL_PAIRS.rotation_table = (high << 7) + (low & 62);
    SCL_Close();
}

void SCL_CopyRotationTable(Uint8 *table, Uint16 surface)
{
    SCL_SetRotationTableAddress((Uint32)table);
    if (surface == SCL_RBG0) {
        SCL_CopyReg(table, g_scl_rot_table_a, 96);
    } else {
        SCL_CopyReg(table, g_scl_rot_table_b, 96);
    }
}

void SCL_InitRotationConfig(SclRotationConfig *cfg)
{
    cfg->split_a = 0;
    cfg->split_b = 0;
    cfg->bank_a0 = 0;
    cfg->bank_a1 = 0;
    cfg->bank_b0 = 0;
    cfg->bank_b1 = 0;
    cfg->mode = 0;
}

void SCL_SetRotationConfig(const SclRotationConfig *cfg)
{
    /* The resident routine uses the A flag for both banks. */
    SCL_SetBankA(cfg->split_a);
    SCL_SetBankB(cfg->split_a);
    SCL_SetRotationBanks(cfg->bank_a0, cfg->bank_a1, cfg->bank_b0, cfg->bank_b1);
    SCL_SetRotationMode(cfg->mode);
}
