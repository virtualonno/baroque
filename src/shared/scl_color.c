#include "saturn/types.h"
#include "saturn/vdp2.h"
#include "baroque/sys.h"

void SCL_SetSpecialPriorityMode(Uint16 surfaces, Uint16 mode)
{
    SCL_Open();
    if ((surfaces & SCL_NBG0) || (surfaces & SCL_RBG1)) {
        g_scl_vdp2_regs.sfprmd = (g_scl_vdp2_regs.sfprmd & 0xFFFCU) | mode;
    }
    if (surfaces & SCL_NBG1) {
        g_scl_vdp2_regs.sfprmd = (g_scl_vdp2_regs.sfprmd & 0xFFF3U) | (mode << 2);
    }
    if (surfaces & SCL_NBG2) {
        g_scl_vdp2_regs.sfprmd = (g_scl_vdp2_regs.sfprmd & 0xFFCFU) | (mode << 4);
    }
    if (surfaces & SCL_NBG3) {
        g_scl_vdp2_regs.sfprmd = (g_scl_vdp2_regs.sfprmd & 0xFF3FU) | (mode << 6);
    }
    if (surfaces & SCL_RBG0) {
        g_scl_vdp2_regs.sfprmd = (g_scl_vdp2_regs.sfprmd & 0xFCFFU) | (mode << 8);
    }
    SCL_Close();
}

void SCL_SetBlur(Uint16 surfaces)
{
    SCL_Open();
    g_scl_vdp2_regs.ccctl |= 0x8000U;
    if (surfaces & SCL_SP0) {
        g_scl_vdp2_regs.ccctl &= 0x8FFFU;
    }
    if (surfaces & SCL_RBG0) {
        g_scl_vdp2_regs.ccctl = (g_scl_vdp2_regs.ccctl & 0x8FFFU) | 0x1000U;
    }
    if ((surfaces & SCL_NBG0) || (surfaces & SCL_RBG1)) {
        g_scl_vdp2_regs.ccctl = (g_scl_vdp2_regs.ccctl & 0x8FFFU) | 0x2000U;
    }
    if (surfaces & SCL_NBG1) {
        g_scl_vdp2_regs.ccctl = (g_scl_vdp2_regs.ccctl & 0x8FFFU) | 0x4000U;
    }
    if (surfaces & SCL_NBG2) {
        g_scl_vdp2_regs.ccctl = (g_scl_vdp2_regs.ccctl & 0x8FFFU) | 0x5000U;
    }
    if (surfaces & SCL_NBG3) {
        g_scl_vdp2_regs.ccctl = (g_scl_vdp2_regs.ccctl & 0x8FFFU) | 0x6000U;
    }
    SCL_Close();
}

void SCL_DisableBlur(void)
{
    SCL_Open();
    g_scl_vdp2_regs.ccctl &= 0x7FFFU;
    SCL_Close();
}

void SCL_SetColMixMode(Uint16 ccmd, Uint16 exccen, Uint16 ccrtmd)
{
    SCL_Open();
    g_scl_vdp2_regs.ccctl = (g_scl_vdp2_regs.ccctl & 0xF0FFU) |
                            (ccmd << 10) | (exccen << 9) | (ccrtmd << 8);
    SCL_Close();
}

void SCL_EnableColMix(Uint16 surfaces)
{
    SCL_Open();
    if ((surfaces & SCL_NBG0) || (surfaces & SCL_RBG1)) {
        g_scl_vdp2_regs.ccctl |= 0x0001U;
    }
    if (surfaces & SCL_NBG1) {
        g_scl_vdp2_regs.ccctl |= 0x0002U;
    }
    if (surfaces & SCL_NBG2) {
        g_scl_vdp2_regs.ccctl |= 0x0004U;
    }
    if (surfaces & SCL_NBG3) {
        g_scl_vdp2_regs.ccctl |= 0x0008U;
    }
    if (surfaces & SCL_RBG0) {
        g_scl_vdp2_regs.ccctl |= 0x0010U;
    }
    if (surfaces & SCL_LNCL) {
        g_scl_vdp2_regs.ccctl |= 0x0020U;
    }
    if (surfaces & SCL_SP0) {
        g_scl_vdp2_regs.ccctl |= 0x0040U;
    }
    SCL_Close();
}

void SCL_DisableColMix(Uint16 surfaces)
{
    SCL_Open();
    if ((surfaces & SCL_NBG0) || (surfaces & SCL_RBG1)) {
        g_scl_vdp2_regs.ccctl &= 0xFFFEU;
    }
    if (surfaces & SCL_NBG1) {
        g_scl_vdp2_regs.ccctl &= 0xFFFDU;
    }
    if (surfaces & SCL_NBG2) {
        g_scl_vdp2_regs.ccctl &= 0xFFFBU;
    }
    if (surfaces & SCL_NBG3) {
        g_scl_vdp2_regs.ccctl &= 0xFFF7U;
    }
    if (surfaces & SCL_RBG0) {
        g_scl_vdp2_regs.ccctl &= 0xFFEFU;
    }
    if (surfaces & SCL_LNCL) {
        g_scl_vdp2_regs.ccctl &= 0xFFDFU;
    }
    if (surfaces & SCL_SP0) {
        g_scl_vdp2_regs.ccctl &= 0xFFBFU;
    }
    SCL_Close();
}

void SCL_SetSpecialColMixMode(Uint16 surfaces, Uint16 mode)
{
    SCL_Open();
    if ((surfaces & SCL_NBG0) || (surfaces & SCL_RBG1)) {
        g_scl_vdp2_regs.sfccmd = (g_scl_vdp2_regs.sfccmd & 0xFFFCU) | mode;
    }
    if (surfaces & SCL_NBG1) {
        g_scl_vdp2_regs.sfccmd = (g_scl_vdp2_regs.sfccmd & 0xFFF3U) | (mode << 2);
    }
    if (surfaces & SCL_NBG2) {
        g_scl_vdp2_regs.sfccmd = (g_scl_vdp2_regs.sfccmd & 0xFFCFU) | (mode << 4);
    }
    if (surfaces & SCL_NBG3) {
        g_scl_vdp2_regs.sfccmd = (g_scl_vdp2_regs.sfccmd & 0xFF3FU) | (mode << 6);
    }
    if (surfaces & SCL_RBG0) {
        g_scl_vdp2_regs.sfccmd = (g_scl_vdp2_regs.sfccmd & 0xFCFFU) | (mode << 8);
    }
    SCL_Close();
}

void SCL_SetPriority(Uint16 surfaces, Uint16 priority)
{
    SCL_Open();
    if ((surfaces & SCL_NBG0) || (surfaces & SCL_RBG1)) {
        g_scl_vdp2_regs.prina = (g_scl_vdp2_regs.prina & 0xFFF0U) | priority;
    }
    if (surfaces & SCL_NBG1) {
        g_scl_vdp2_regs.prina = (g_scl_vdp2_regs.prina & 0xF0FFU) | (priority << 8);
    }
    if (surfaces & SCL_NBG2) {
        g_scl_vdp2_regs.prinb = (g_scl_vdp2_regs.prinb & 0xFFF0U) | priority;
    }
    if (surfaces & SCL_NBG3) {
        g_scl_vdp2_regs.prinb = (g_scl_vdp2_regs.prinb & 0xF0FFU) | (priority << 8);
    }
    if (surfaces & SCL_RBG0) {
        g_scl_vdp2_regs.prir = (g_scl_vdp2_regs.prir & 0xFFF0U) | priority;
    }
    if (surfaces & SCL_SP0) {
        g_scl_vdp2_regs.prisa = (g_scl_vdp2_regs.prisa & 0xFFF0U) | priority;
    }
    if (surfaces & SCL_SP1) {
        g_scl_vdp2_regs.prisa = (g_scl_vdp2_regs.prisa & 0xF0FFU) | (priority << 8);
    }
    if (surfaces & SCL_SP2) {
        g_scl_vdp2_regs.prisb = (g_scl_vdp2_regs.prisb & 0xFFF0U) | priority;
    }
    if (surfaces & SCL_SP3) {
        g_scl_vdp2_regs.prisb = (g_scl_vdp2_regs.prisb & 0xF0FFU) | (priority << 8);
    }
    if (surfaces & SCL_SP4) {
        g_scl_vdp2_regs.prisc = (g_scl_vdp2_regs.prisc & 0xFFF0U) | priority;
    }
    if (surfaces & SCL_SP5) {
        g_scl_vdp2_regs.prisc = (g_scl_vdp2_regs.prisc & 0xF0FFU) | (priority << 8);
    }
    if (surfaces & SCL_SP6) {
        g_scl_vdp2_regs.prisd = (g_scl_vdp2_regs.prisd & 0xFFF0U) | priority;
    }
    if (surfaces & SCL_SP7) {
        g_scl_vdp2_regs.prisd = (g_scl_vdp2_regs.prisd & 0xF0FFU) | (priority << 8);
    }
    SCL_Close();
}

void SCL_SetColMixRate(Uint16 surfaces, Uint16 rate)
{
    SCL_Open();
    if (surfaces & SCL_SP0) {
        g_scl_vdp2_regs.ccrsa = (g_scl_vdp2_regs.ccrsa & 0xFF00U) | rate;
    }
    if (surfaces & SCL_SP1) {
        g_scl_vdp2_regs.ccrsa = (g_scl_vdp2_regs.ccrsa & 0x00FFU) | (rate << 8);
    }
    if (surfaces & SCL_SP2) {
        g_scl_vdp2_regs.ccrsb = (g_scl_vdp2_regs.ccrsb & 0xFF00U) | rate;
    }
    if (surfaces & SCL_SP3) {
        g_scl_vdp2_regs.ccrsb = (g_scl_vdp2_regs.ccrsb & 0x00FFU) | (rate << 8);
    }
    if (surfaces & SCL_SP4) {
        g_scl_vdp2_regs.ccrsc = (g_scl_vdp2_regs.ccrsc & 0xFF00U) | rate;
    }
    if (surfaces & SCL_SP5) {
        g_scl_vdp2_regs.ccrsc = (g_scl_vdp2_regs.ccrsc & 0x00FFU) | (rate << 8);
    }
    if (surfaces & SCL_SP6) {
        g_scl_vdp2_regs.ccrsd = (g_scl_vdp2_regs.ccrsd & 0xFF00U) | rate;
    }
    if (surfaces & SCL_SP7) {
        g_scl_vdp2_regs.ccrsd = (g_scl_vdp2_regs.ccrsd & 0x00FFU) | (rate << 8);
    }
    if ((surfaces & SCL_NBG0) || (surfaces & SCL_RBG1)) {
        g_scl_vdp2_regs.ccrna = (g_scl_vdp2_regs.ccrna & 0xFF00U) | rate;
    }
    if (surfaces & SCL_NBG1) {
        g_scl_vdp2_regs.ccrna = (g_scl_vdp2_regs.ccrna & 0x00FFU) | (rate << 8);
    }
    if (surfaces & SCL_NBG2) {
        g_scl_vdp2_regs.ccrnb = (g_scl_vdp2_regs.ccrnb & 0xFF00U) | rate;
    }
    if (surfaces & SCL_NBG3) {
        g_scl_vdp2_regs.ccrnb = (g_scl_vdp2_regs.ccrnb & 0x00FFU) | (rate << 8);
    }
    if (surfaces & SCL_RBG0) {
        g_scl_vdp2_regs.ccrr = (g_scl_vdp2_regs.ccrr & 0xFF00U) | rate;
    }
    if (surfaces & SCL_LNCL) {
        g_scl_vdp2_regs.ccrlb = (g_scl_vdp2_regs.ccrlb & 0xFF00U) | rate;
    }
    if (surfaces & SCL_BACK) {
        g_scl_vdp2_regs.ccrlb = (g_scl_vdp2_regs.ccrlb & 0x00FFU) | (rate << 8);
    }
    SCL_Close();
}

void SCL_SetColOffset(Uint16 surfaces, Uint16 offset_sel)
{
    SCL_Open();
    if ((surfaces & SCL_NBG0) || (surfaces & SCL_RBG1)) {
        g_scl_vdp2_regs.clofen |= 0x0001U;
        g_scl_vdp2_regs.clofsl = (g_scl_vdp2_regs.clofsl & 0xFFFEU) | offset_sel;
    }
    if (surfaces & SCL_NBG1) {
        g_scl_vdp2_regs.clofen |= 0x0002U;
        g_scl_vdp2_regs.clofsl = (g_scl_vdp2_regs.clofsl & 0xFFFDU) | (offset_sel << 1);
    }
    if (surfaces & SCL_NBG2) {
        g_scl_vdp2_regs.clofen |= 0x0004U;
        g_scl_vdp2_regs.clofsl = (g_scl_vdp2_regs.clofsl & 0xFFFBU) | (offset_sel << 2);
    }
    if (surfaces & SCL_NBG3) {
        g_scl_vdp2_regs.clofen |= 0x0008U;
        g_scl_vdp2_regs.clofsl = (g_scl_vdp2_regs.clofsl & 0xFFF7U) | (offset_sel << 3);
    }
    if (surfaces & SCL_RBG0) {
        g_scl_vdp2_regs.clofen |= 0x0010U;
        g_scl_vdp2_regs.clofsl = (g_scl_vdp2_regs.clofsl & 0xFFEFU) | (offset_sel << 4);
    }
    if (surfaces & SCL_BACK) {
        g_scl_vdp2_regs.clofen |= 0x0020U;
        g_scl_vdp2_regs.clofsl = (g_scl_vdp2_regs.clofsl & 0xFFDFU) | (offset_sel << 5);
    }
    if (surfaces & SCL_SP0) {
        g_scl_vdp2_regs.clofen |= 0x0040U;
        g_scl_vdp2_regs.clofsl = (g_scl_vdp2_regs.clofsl & 0xFFBFU) | (offset_sel << 6);
    }
    SCL_Close();
}

void SCL_DisableColOffset(Uint16 surfaces)
{
    SCL_Open();
    if ((surfaces & SCL_NBG0) || (surfaces & SCL_RBG1)) {
        g_scl_vdp2_regs.clofen &= 0xFFFEU;
    }
    if (surfaces & SCL_NBG1) {
        g_scl_vdp2_regs.clofen &= 0xFFFDU;
    }
    if (surfaces & SCL_NBG2) {
        g_scl_vdp2_regs.clofen &= 0xFFFBU;
    }
    if (surfaces & SCL_NBG3) {
        g_scl_vdp2_regs.clofen &= 0xFFF7U;
    }
    if (surfaces & SCL_RBG0) {
        g_scl_vdp2_regs.clofen &= 0xFFEFU;
    }
    if (surfaces & SCL_BACK) {
        g_scl_vdp2_regs.clofen &= 0xFFDFU;
    }
    if (surfaces & SCL_SP0) {
        g_scl_vdp2_regs.clofen &= 0xFFBFU;
    }
    SCL_Close();
}

void SCL_SetColOffsetA(Uint16 r, Uint16 g, Uint16 b)
{
    SCL_Open();
    g_scl_vdp2_regs.coar = r;
    g_scl_vdp2_regs.coag = g;
    g_scl_vdp2_regs.coab = b;
    SCL_Close();
}

void SCL_SetColOffsetB(Uint16 r, Uint16 g, Uint16 b)
{
    SCL_Open();
    g_scl_vdp2_regs.cobr = r;
    g_scl_vdp2_regs.cobg = g;
    g_scl_vdp2_regs.cobb = b;
    SCL_Close();
}
