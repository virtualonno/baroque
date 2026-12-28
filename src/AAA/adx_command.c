#include "saturn/types.h"
#include "saturn/hw.h"
#include "baroque/adx.h"

Sint32 g_adx_dsp_prefix_blocks[8] __attribute__((section(".xbss"))) = { 0 };
AdxDspSlot g_adx_dsp_slots[8] __attribute__((section(".xbss"))) = { 0 };
Sint8 g_adx_temp_usage[128] __attribute__((section(".xbss"))) = { 0 };
Sint8 g_adx_effect_usage[16] __attribute__((section(".xbss"))) = { 0 };
Sint8 g_adx_mix_usage[16] __attribute__((section(".xbss"))) = { 0 };
#include "codec/adx_data.inc"

#define SCMD_REQUEST      SCSP_CMD_REQUEST
#define SCSP_CMD_TBL_MMIO (SCSP_RAM_BASE + 0x0700UL)

typedef volatile Uint16 ScspWord;

typedef union ScspCmdSlot {
    Uint8  bytes[16];
    Uint16 words[8];
} ScspCmdSlot;

static __inline__ void restore_mask(Uint32 mask)
{
    Uint32 sr = sh2_get_sr();
    sr &= ~0xF0UL;
    sr |= mask << 4;
    sh2_set_sr(sr);
}

void adx_scmd_init(void)
{
    g_adx_command_lock = 0;
}

Sint32 adx_scmd_reserve(Sint32 ncmd)
{
    volatile Uint8 *commands = SCSP_CMD_RING;
    Uint32 mask;
    Sint32 i, count, result;

    mask = (sh2_get_sr() & 0xF0UL) >> 4;
    sh2_set_imask(15);
    if (SCMD_REQUEST) {
        restore_mask(mask);
        return 0;
    }
    count = 0;
    if (!g_adx_command_lock) {
        for (i = 0; i < 8; i++) {
            if (!commands[i * 16]) {
                count++;
                if (count >= ncmd) {
                    break;
                }
            }
        }
        if (count >= ncmd) {
            g_adx_command_lock = 1;
            result = 1;
        } else {
            result = 0;
        }
    } else {
        result = 0;
    }
    restore_mask(mask);
    return result;
}

Sint32 adx_scmd_send(const Uint16 *cmd)
{
    volatile ScspCmdSlot *cmd_tbl = (volatile ScspCmdSlot *)SCSP_CMD_TBL_MMIO;
    ScspWord *dst;
    Uint32 imask;
    Uint32 sr;
    Sint32 i;
    Sint32 j;
    Sint32 ret;

    imask = (sh2_get_sr() & 0xF0UL) >> 4;
    sh2_set_sr(sh2_get_sr() | 0xF0UL);

    for (i = 0; i < 8; i++) {
        if (cmd_tbl[i].bytes[0] == 0U) {
            break;
        }
    }

    if (i >= 8) {
        ret = 1;
    } else {
        dst = cmd_tbl[i].words;
        for (j = 7; j >= 0; j--) {
            dst[j] = cmd[j];
        }
        ret = 1;
    }

    sr = sh2_get_sr();
    sr &= ~0xF0UL;
    sr |= (imask << 4);
    sh2_set_sr(sr);
    return ret;
}

void adx_scmd_exec(void)
{
    Uint32 mask;

    mask = (sh2_get_sr() & 0xF0UL) >> 4;
    sh2_set_imask(15);
    SCMD_REQUEST = 0x80;
    g_adx_command_lock = 0;
    restore_mask(mask);
}

void adx_dsp_init(void)
{
    DSP_Stop();
    DSP_LoadProgram(0U, g_adx_dsp_program, 256U);
    memset(g_adx_dsp_slots, 0, sizeof(g_adx_dsp_slots));
    memset(g_adx_dsp_prefix_blocks, 0, sizeof(g_adx_dsp_prefix_blocks));
    DSP_WriteData(128U, (void *)((Uint32)g_adx_dsp_slots | 0x20000000UL), 48U);
    g_adx_dsp_complete = 1;
}

void adx_dsp_finish(void)
{
    DSP_Stop();
}

void adx_dsp_entry_mono(Sint32 ch, void *in_buf, Sint32 nblk, Sint16 *out_l)
{
    Sint32 ndec;

    memset(&g_adx_dsp_slots[ch], 0, sizeof(AdxDspSlot));
    if (*(Uint16 *)in_buf == 0x8001U) {
        return;
    }

    if (((Sint32)in_buf % 4) > 0) {
        ndec = adx_unpack_mono(in_buf, 1, out_l);
        nblk -= ndec;
        in_buf = (Sint8 *)in_buf + ndec * 18;
        out_l += ndec * 32;
        g_adx_dsp_prefix_blocks[ch] = ndec;
    } else {
        g_adx_dsp_prefix_blocks[ch] = 0;
    }

    if (nblk != 1) {
        nblk = (nblk / 2) * 2;
    }

    g_adx_dsp_slots[ch].src_word = ((Sint32)in_buf | 0x20000000) >> 2;
    g_adx_dsp_slots[ch].nblk = nblk;
    g_adx_dsp_slots[ch].dst_l_word = ((Sint32)out_l) >> 2;
    g_adx_dsp_slots[ch].dst_r_word = ((Sint32)(out_l + 32)) >> 2;
    g_adx_dsp_slots[ch].stride = 32;
    g_adx_dsp_slots[ch].rem = -1;
}

/* The left output pointer is saved on the stack across the slot clear. */
void adx_dsp_prepare_stereo(Sint32 ch, void *in_buf, Sint32 nblk, Sint16 *volatile out_l, Sint16 *out_r)
{
    memset(&g_adx_dsp_slots[ch], 0, sizeof(AdxDspSlot));
    g_adx_dsp_prefix_blocks[ch] = 0;
    if (*(Uint16 *)in_buf == 0x8001U)
        return;
    if (nblk != 1)
        nblk = (nblk / 2) * 2;
    g_adx_dsp_slots[ch].src_word = ((Sint32)in_buf | 0x20000000) >> 2;
    g_adx_dsp_slots[ch].nblk = nblk;
    g_adx_dsp_slots[ch].dst_l_word = (Sint32)out_l >> 2;
    g_adx_dsp_slots[ch].dst_r_word = (Sint32)out_r >> 2;
    g_adx_dsp_slots[ch].stride = 16;
    g_adx_dsp_slots[ch].rem = -1;
}

void adx_dsp_start(void)
{
    Sint32 i;
    Sint32 active;

    active = 0;
    for (i = 0; i < 8; i++) {
        if (g_adx_dsp_slots[i].src_word == -1) {
            g_adx_dsp_slots[i].src_word = 0;
            DSP_WriteData((Uint8)((i * 6) | 0x80),
                         (void *)((Uint32)&g_adx_dsp_slots[i] | 0x20000000UL), 6U);
        }
        if (g_adx_dsp_slots[i].src_word != 0) {
            active = 1;
            DSP_WriteData((Uint8)((i * 6) | 0x80),
                         (void *)((Uint32)&g_adx_dsp_slots[i] | 0x20000000UL), 6U);
        }
    }
    if (active == 1) {
        DSP_Start(0U);
        g_adx_dsp_complete = 0;
    }
}

Sint32 adx_dsp_check_end(void)
{
    if (g_adx_dsp_complete == 0) {
        if ((Uint8)DSP_CheckEnd() == 1U) {
            g_adx_dsp_complete = 1;
        }
    }
    return g_adx_dsp_complete;
}

Sint32 adx_dsp_get_num_blk(Sint32 ch)
{
    Sint32 total;
    Sint32 rem;

    DSP_ReadData((Uint32 *)&total, (Uint8)((ch * 6 + 1) | 0x80), 1U);
    DSP_ReadData((Uint32 *)&rem, (Uint8)((ch * 6 + 5) | 0x80), 1U);
    return total - rem + g_adx_dsp_prefix_blocks[ch];
}

void adx_dsp_reset(Sint32 ch)
{
    memset(&g_adx_dsp_slots[ch], 0, sizeof(AdxDspSlot));
    g_adx_dsp_slots[ch].src_word = -1;
}

Sint32 adx_dsp_dec_mono(void *in_buf, Sint32 nblk, Sint16 *out_l)
{
    Sint32 ndec;

    adx_dsp_entry_mono(0, in_buf, nblk, out_l);
    adx_dsp_start();
    while (adx_dsp_check_end() == 0) {
    }
    ndec = adx_dsp_get_num_blk(0);
    adx_dsp_reset(0);
    return ndec;
}

Sint32 adx_dsp_dec_st(void *in_buf, Sint32 nblk, Sint16 *out_l, Sint16 *out_r)
{
    Sint32 ndec;

    adx_dsp_prepare_stereo(0, in_buf, nblk, out_l, out_r);
    adx_dsp_start();
    while (adx_dsp_check_end() == 0) {
    }
    ndec = adx_dsp_get_num_blk(0);
    adx_dsp_reset(0);
    return ndec;
}

void adx_scsp_scan_temp(const Sint8 *mpro, Sint8 *used_map)
{
    Sint32 i;

    for (i = 0; i < 128; i++) {
        used_map[i] = 0;
    }
    for (i = 0; i < 128; i++) {
        used_map[mpro[0] & 0x7F] = 1;
        used_map[mpro[1] & 0x7F] = 1;
        mpro += 8;
    }
}

void adx_scsp_scan_mixs(const Sint8 *mpro, Sint8 *used_map)
{
    Sint32 i;
    Sint32 idx;

    for (i = 0; i < 16; i++) {
        used_map[i] = 0;
    }
    for (i = 0; i < 128; i++) {
        if ((mpro[2] & 0x0C) == 8) {
            idx = ((mpro[2] & 3) << 2) | ((mpro[3] & 0xC0) >> 6);
            used_map[idx] = 1;
        }
        mpro += 8;
    }
}

void adx_scsp_scan_efreg(const Sint8 *mpro, Sint8 *used_map)
{
    Sint32 i;

    for (i = 0; i < 16; i++) {
        used_map[i] = 0;
    }
    for (i = 0; i < 128; i++) {
        if ((mpro[4] & 0x10) != 0) {
            used_map[mpro[4] & 0x0F] = 1;
        }
        mpro += 8;
    }
}

void adx_scsp_scan_all(const Sint8 *mpro)
{
    adx_scsp_scan_temp(mpro, g_adx_temp_usage);
    adx_scsp_scan_mixs(mpro, g_adx_mix_usage);
    adx_scsp_scan_efreg(mpro, g_adx_effect_usage);
}

Sint32 adx_scsp_alloc_temp(Sint32 count)
{
    Sint32 i;
    Sint32 j;

    for (i = 128 - count; i >= 0; i--) {
        for (j = 0; j < count; j++) {
            if (g_adx_temp_usage[i + j] != 0) {
                break;
            }
        }
        if (j == count) {
            break;
        }
    }
    if (i >= 0) {
        g_adx_temp_usage[i] = 1;
    }
    return i;
}

void adx_scsp_patch_filter(Sint8 *dst, Sint32 mixs, Sint32 efreg, Sint8 delay_a,
                           Sint8 delay_b, Sint8 delay_c, Sint8 tap_a, Sint8 tap_b,
                           Sint8 tap_c, Sint8 tap_d)
{
    memcpy(dst, g_adx_filter_template, sizeof(g_adx_filter_template));

    dst[0] = delay_c;
    dst[6] = (Sint8)(tap_c * 2);
    dst += 8;

    dst[0] = delay_b;
    dst[6] = (Sint8)(tap_b * 2);
    dst += 8;

    dst[2] = (Sint8)((dst[2] & ~3) | (((Uint32)mixs >> 2) & 3));
    dst[3] = (Sint8)((dst[3] & 0x3F) | (mixs << 6));
    dst[6] = (Sint8)(tap_a * 2);
    dst += 8;

    dst[1] = (Sint8)(delay_a | 0x80);
    dst += 8;

    dst[0] = delay_a;
    dst[6] = (Sint8)(tap_d * 2);
    dst += 8;

    dst[4] = (Sint8)((dst[4] & ~0x0F) | (efreg & 0x0F));
}

Sint32 adx_scsp_sfreq_to_coef(Sint32 sfreq)
{
    if (sfreq == 22050) {
        return 59;
    } else if (sfreq == 11025) {
        return 58;
    } else if (sfreq == 8820) {
        return 57;
    } else if (sfreq == 7350) {
        return 56;
    } else if (sfreq == 6300) {
        return 55;
    } else if (sfreq == 5512) {
        return 54;
    } else {
        return 60;
    }
}

void adx_scsp_init_coefs(Uint16 *coef_ram)
{
    coef_ram[54] = 0x0228U;
    coef_ram[55] = 0x0288U;
    coef_ram[56] = 0x0318U;
    coef_ram[57] = 0x0400U;
    coef_ram[58] = 0x0598U;
    coef_ram[59] = 0x11E0U;
    coef_ram[60] = 0x4000U;
    coef_ram[61] = 0x7298U;
    coef_ram[62] = 0xCCB0U;
    coef_ram[63] = 0x7FF8U;
}

/* CRI ADX: install de-emphasis filters in the SCSP DSP program. */
void adx_scsp_setup_filters(Uint16 *coef_ram, Sint8 *mpro, Sint32 count,
                            const Sint32 *mixs, const Sint32 *efreg, const Sint32 *sfreq)
{
    Sint8 delay_reg[3], coef[3];
    Sint32 i;
    Sint32 first;
    Sint8 index;
    Sint8 *dst;
    Sint32 x, y, off, last;

    adx_scsp_scan_all(mpro);
    adx_scsp_init_coefs(coef_ram);
    for (i = 0; i < count; i++) {
        if (g_adx_mix_usage[mixs[i]] == 1 || g_adx_effect_usage[efreg[i]] == 1)
            continue;
        first = adx_scsp_alloc_temp(3);
        index = delay_reg[0] = first;
        if ((Sint8)index < 0)
            break;
        delay_reg[1] = first + 1;
        delay_reg[2] = first + 2;
        coef[0] = adx_scsp_sfreq_to_coef(sfreq[i]);
        coef[1] = 61;
        coef[2] = 62;
        last = 63;
        y = efreg[i];
        x = mixs[i];
        off = (i + 1) * 48;
        dst = mpro + 1024;
        adx_scsp_patch_filter(dst - off, x, y, delay_reg[0], delay_reg[1], delay_reg[2],
                              coef[0], coef[1], coef[2], last);
    }
}

Sint8 *adx_scsp_find_filter(Sint32 mixs)
{
    Sint8 *p;
    Sint32 i;
    Sint32 idx;

    p = SCSP_DSP_MPRO_TAIL;
    for (i = 0; i < 16; i++, p -= 48) {
        if ((p[18] & 0x0C) == 8) {
            idx = ((p[18] & 3) << 2) | ((p[19] & 0xC0) >> 6);
            if (idx == mixs) {
                break;
            }
        }
    }
    if (i >= 16) {
        return NULL;
    }
    return p;
}

void adx_scsp_nop(void)
{
}

void adx_scsp_set_filter_rate(Sint8 *mpro, Sint32 sfreq)
{
    Sint8 *filter = (Sint8 *)((Uint32)mpro + 16);
    Sint32 coef;

    if (mpro != NULL) {
        if (sfreq == 22050) {
            coef = 59;
        } else if (sfreq == 11025) {
            coef = 58;
        } else if (sfreq == 8820) {
            coef = 57;
        } else if (sfreq == 7350) {
            coef = 56;
        } else if (sfreq == 6300) {
            coef = 55;
        } else if (sfreq == 5512) {
            coef = 54;
        } else {
            coef = 60;
        }
        filter[6] = coef * 2;
    }
}

__asm__(".balignw 4, 0");
