#include "saturn/types.h"
#include "saturn/sh2.h"
#include "saturn/hw.h"
#include "baroque/adx.h"
#include "baroque/audio.h"

struct AdxPlayer *g_aaa_pcm_handles[5] __attribute__((section(".b0"))) = { 0 };
Uint8 g_aaa_pcm_ring_0[0x1028] __attribute__((section(".b1"))) = { 0 };
Uint8 g_aaa_pcm_ring_1[0x1028] __attribute__((section(".b1"))) = { 0 };
Uint8 g_aaa_pcm_ring_2[0x1028] __attribute__((section(".b1"))) = { 0 };
Uint8 g_aaa_pcm_ring_3[0x1028] __attribute__((section(".b1"))) = { 0 };
Uint8 g_aaa_bgm_ring[0x1028] __attribute__((section(".b1"))) = { 0 };
Uint16 g_aaa_pending_pcm_ids[4] __attribute__((section(".b1"))) = { 0 };
Uint16 g_aaa_pending_bgm_file __attribute__((section(".b1"))) = 0;
Uint16 g_aaa_channel_priorities[8] __attribute__((section(".b2"))) = { 0 };
Uint16 g_aaa_channel_status[4] __attribute__((section(".b2"))) = { 0 };
Uint16 g_aaa_bgm_status __attribute__((section(".b2"))) = 0;
Uint16 g_aaa_channel_reservations[8] __attribute__((section(".b3"))) = { 0 };
Uint16 g_aaa_channel_bank_slots[8] __attribute__((section(".b3"))) = { 0 };
Uint16 g_aaa_open_bank_ids[8] __attribute__((section(".b3"))) = { 0 };
Uint16 g_aaa_requested_bank_ids[6] __attribute__((section(".b3"))) = { 0 };
Uint16 g_aaa_bgm_fade __attribute__((section(".b3"))) = 0;
Uint16 g_aaa_queued_bgm __attribute__((section(".b3"))) = 0;
Uint16 g_aaa_sequence_cursor __attribute__((section(".b3"))) = 0;
Sint8 g_aaa_debug_pan __attribute__((section(".b3"))) = 0;
BrqPlayerWork *g_aaa_sound_map_work __attribute__((section(".b3"))) = 0;
void *g_aaa_sound_work __attribute__((section(".b3"))) = 0;
void *g_aaa_sound_aux_work __attribute__((section(".b3"))) = 0;

Uint16 g_aaa_bank_file_ids[6] __attribute__((section(".b4"))) = { 0 };
SoundChannelState g_aaa_sound_channels[9] __attribute__((section(".cbss"))) = { 0 };
Uint8 g_aaa_effects_volume __attribute__((section(".cbss"))) = 0;

Uint16 g_aaa_debug_bank_delays[5] __attribute__((section(".b5"))) = { 0 };
SoundTableEntry **g_aaa_sound_table __attribute__((section(".b5"))) = 0;
Uint8 g_aaa_sequence_volume __attribute__((section(".b5"))) = 0;

void adxsnd_copy_words(Uint32 *dst, const Uint32 *src, Sint32 bytes)
{
    Uint32 *end = dst + bytes / 4;

    while (dst < end) {
        *dst++ = *src++;
    }
}

void adxsnd_init(void)
{
    memset(g_adx_sound_pool, 0, sizeof(g_adx_sound_pool));
}

void adxsnd_fill16(Sint16 *dst, Sint16 val, Sint32 count)
{
    Sint16 *end;

    end = dst + count;
    while (dst < end) {
        *dst++ = val;
    }
}

void adxsnd_clear_pcm(AdxSnd *snd, Sint32 pos, Sint32 count)
{
    if (count == 0) {
        return;
    }
    if (snd->bits == 8) {
        memset(snd->buf8 + pos, 0, (unsigned int)count);
        if (snd->nch == 2) {
            memset(snd->buf8 + (snd->buf_dist + pos), 0, (unsigned int)count);
        }
    } else {
        adxsnd_fill16(snd->buf16 + pos, 0, count);
        if (snd->nch == 2) {
            adxsnd_fill16(snd->buf16 + (snd->buf_dist + pos), 0, count);
        }
    }
}

Sint32 adxsnd_get_play_pos(const AdxSnd *snd)
{
    return (Sint32)(SCSP_PLAY_POS_TABLE_RO[snd->id * 2] & 0x0FU) << 12;
}

void adxsnd_set_play_pos(const AdxSnd *snd, Sint32 pos)
{
    SCSP_PLAY_POS_TABLE[snd->id * 2] = (Uint8)(pos >> 12);
}

Sint32 adxsnd_get_write_space(AdxSnd *snd, Sint32 *len_out, void **ptr_l, void **ptr_r)
{
    Uint32 imask;
    Uint32 sr;
    Sint32 free_smpl;
    Sint32 rem;
    Sint32 len0;
    Sint32 len1;

    imask = (sh2_get_sr() & 0xF0UL) >> 4;
    sh2_set_sr(sh2_get_sr() | 0xF0UL);

    free_smpl = snd->buf_smpl - snd->nsmpl;
    len0 = snd->buf_smpl - snd->wpos;
    if (len0 > free_smpl) {
        len0 = free_smpl;
    }
    len_out[0] = len0;

    rem = free_smpl - len0;
    len1 = snd->wpos;
    if (len1 > rem) {
        len1 = rem;
    }
    len_out[1] = len1;

    if (snd->bits == 8) {
        ptr_l[0] = snd->buf8 + snd->wpos;
        ptr_l[1] = snd->buf8;
        if (snd->nch == 2) {
            ptr_r[0] = snd->buf8 + (snd->buf_dist + snd->wpos);
            ptr_r[1] = snd->buf8 + snd->buf_dist;
        } else {
            ptr_r[1] = NULL;
            ptr_r[0] = NULL;
        }
    } else {
        ptr_l[0] = snd->buf16 + snd->wpos;
        ptr_l[1] = snd->buf16;
        if (snd->nch == 2) {
            ptr_r[0] = snd->buf16 + (snd->buf_dist + snd->wpos);
            ptr_r[1] = snd->buf16 + snd->buf_dist;
        } else {
            ptr_r[1] = NULL;
            ptr_r[0] = NULL;
        }
    }

    sr = sh2_get_sr();
    sr &= ~0xF0UL;
    sr |= (imask << 4);
    sh2_set_sr(sr);
    return free_smpl;
}

void adxsnd_advance_write_cursor(AdxSnd *snd, Sint32 nsmpl)
{
    Sint32 capacity, pos;

    capacity = snd->buf_smpl;
    pos = snd->wpos;
    pos += nsmpl;
    /* Preserve the initial cursor store even when the cursor wraps. */
    do {
        snd->wpos = pos;
    } while (0U);
    if (pos >= capacity) {
        snd->wpos = pos % capacity;
    }

    /* Mirror the first sample past the ring end for interpolation. */
    if (snd->bits == 8) {
        snd->buf8[snd->buf_smpl] = snd->buf8[0];
        if (snd->nch == 2)
            snd->buf8[snd->buf_dist + snd->buf_smpl] = snd->buf8[snd->buf_dist];
    } else {
        snd->buf16[snd->buf_smpl] = snd->buf16[0];
        if (snd->nch == 2)
            snd->buf16[snd->buf_dist + snd->buf_smpl] = snd->buf16[snd->buf_dist];
    }
    snd->nsmpl += nsmpl;
}

Sint32 adxsnd_write_pcm(AdxSnd *snd, const void *src, Sint32 nsmpl)
{
    Sint32 len[2];
    void *left[2], *right[2];
    Sint32 avail, first, bytes;
    const Uint8 *data = src;

    avail = adxsnd_get_write_space(snd, len, left, right);
    if (avail > nsmpl) {
        avail = nsmpl;
    }
    nsmpl = avail;
    if (snd->bits == 8) {
        bytes = nsmpl;
        first = len[0];
    } else {
        first = len[0] * 2;
        bytes = nsmpl * 2;
    }
    if (nsmpl < len[0]) {
        adxsnd_copy_words(left[0], (const Uint32 *)data, bytes);
    } else {
        adxsnd_copy_words(left[0], (const Uint32 *)data, first);
        data += first;
        bytes -= first;
        adxsnd_copy_words(left[1], (const Uint32 *)data, bytes);
    }
    return nsmpl;
}

Sint32 adxsnd_write_pcm_wrap(AdxSnd *snd, const void *src, Sint32 nsmpl)
{
    return adxsnd_write_pcm(snd, src, nsmpl);
}

void adxsnd_start_clear(AdxSnd *snd)
{
    snd->clear_rem = 0;
}

void adxsnd_start_clear_wrap(AdxSnd *snd)
{
    adxsnd_start_clear(snd);
}

volatile Uint8 *adxsnd_wait_cmd_slot(Sint32 slot)
{
    volatile Uint8 *p;
    Sint32 i;
    Sint32 w;

    p = SCSP_CMD_RING + slot * 16;
    for (i = 0; i < 5000; i++) {
        if (adxsnd_command_ready() == 1) {
            if (*p == 0U) {
                break;
            }
        }
        for (w = 0; w < 7000; w++) {
        }
    }
    if (i >= 5000) {
        return NULL;
    }
    return p;
}

Sint32 adxsnd_start(AdxSnd *snd)
{
    Uint16 cmd[8];
    Uint8 *cmdb = (Uint8 *)cmd;
    Sint32 i;

    if (snd->stat == 1) {
        return 0;
    }

    memset(cmd, 0, sizeof(cmd));
    snd->clear_rem = snd->buf_smpl;
    if (snd->nch == 1) {
        snd->cmd_prm[4] = (Uint16)((Uint32)snd->ef_pan[0] << 8);
    } else {
        snd->cmd_prm[4] = (Uint16)(((Uint32)snd->ef_pan[0] << 8) | (Uint32)snd->ef_pan[1]);
    }

    for (i = 0; i < 6; i++) {
        cmd[i + 1] = snd->cmd_prm[i];
    }
    cmdb[0] = 0x85U;

    if (adx_scmd_reserve(1) == 0) {
        return 0;
    }
    if (adx_scmd_send(cmd) == 0) {
        return 0;
    }
    adx_scmd_exec();
    adxsnd_set_play_pos(snd, 0);
    snd->rpos = 0;
    snd->stat = 1;
    return 1;
}

void adxsnd_stop(AdxSnd *snd)
{
    Uint16 cmd[8];
    Uint8 *cmdb = (Uint8 *)cmd;
    Sint32 i;

    if (snd->stat == 0) {
        return;
    }
    snd->stat = 0;
    memset(cmd, 0, sizeof(cmd));
    for (i = 0; i < 6; i++) {
        cmd[1] = (Uint16)((Uint32)snd->id << 8);
    }
    cmdb[0] = 0x86U;
    adx_scmd_reserve(1);
    adx_scmd_send(cmd);
    adx_scmd_exec();
    snd->nsmpl = 0;
    snd->wpos = 0;
    snd->rpos = 0;
}

void adxsnd_set_out_pan(AdxSnd *snd, Sint32 ch, Sint32 vol, Sint32 pan)
{
    Uint16 cmd[8];
    Uint8 *opcode = (Uint8 *)cmd;
    Sint32 pos;

    memset(cmd, 0, sizeof(cmd));
    pos = pan >= 0 ? pan & 15 : (-pan & 15) | 16;
    cmd[1] = ((Uint8)snd->mixs[ch] << 8) | ((vol & 7) << 5) | pos;
    *opcode = 0x88;
    adx_scmd_send(cmd);
}

Sint32 adxsnd_get_nsmpl(const AdxSnd *snd)
{
    return snd->nsmpl;
}

Sint32 adxsnd_get_space(const AdxSnd *snd)
{
    return snd->buf_smpl - snd->nsmpl;
}

Sint32 adxsnd_get_wpos(const AdxSnd *snd)
{
    return snd->wpos;
}

Sint32 adxsnd_get_rpos(const AdxSnd *snd)
{
    return snd->rpos;
}

Sint16 *adxsnd_get_buf16(const AdxSnd *snd)
{
    return snd->buf16;
}

Sint32 adxsnd_get_buf_smpl(const AdxSnd *snd)
{
    return snd->buf_smpl;
}

void adxsnd_set_buf(AdxSnd *snd, void *buf, Sint32 nsmpl)
{
    snd->buf8 = (Sint8 *)buf;
    snd->buf16 = (Sint16 *)buf;
    snd->buf_smpl = (nsmpl / 4096) * 4096;
    snd->buf_dist = (nsmpl / 4096) * 4096 + 32;
    snd->cmd_prm[1] = (Uint16)(((Uint32)buf - 0x25A00000UL) >> 4);
    snd->cmd_prm[2] = (Uint16)(nsmpl + 1);
    snd->cmd_prm[5] |= 0x001FU;
}

void adxsnd_set_vol(AdxSnd *snd, Sint32 vol)
{
    Uint16 cmd[8];

    snd->cmd_prm[5] = (Uint16)((snd->cmd_prm[5] & 0x00FFU) | ((Uint32)vol << 8));
    if (snd->stat == 1) {
        memset(cmd, 0, sizeof(cmd));
        cmd[1] = (Uint16)(snd->cmd_prm[0] & 0x07FFU);
        cmd[2] = snd->cmd_prm[3];
        cmd[3] = snd->cmd_prm[4];
        cmd[4] = (Uint16)((Uint32)vol << 8);
        ((Uint8 *)cmd)[0] = 0x8AU;
        adx_scmd_reserve(1);
        adx_scmd_send(cmd);
        adx_scmd_exec();
    }
}

void adxsnd_set_sfreq(AdxSnd *snd, Sint32 sfreq)
{
    snd->cmd_prm[3] = adxsnd_pitch(sfreq);
}

void adxsnd_set_bits(AdxSnd *snd, Sint32 bits)
{
    if (bits == 8) {
        snd->cmd_prm[0] = (Uint16)((snd->cmd_prm[0] & ~0x0800U) | 0x0800U);
    } else {
        snd->cmd_prm[0] = (Uint16)(snd->cmd_prm[0] & ~0x0800U);
    }
    snd->bits = (Sint8)bits;
}

void adxsnd_set_nch(AdxSnd *snd, Sint32 nch)
{
    snd->nch = (Sint8)nch;
    snd->cmd_prm[0] &= 0x7FFFU;
    if (nch == 2) {
        snd->cmd_prm[0] |= 0x8000U;
    }
}

void adxsnd_set_ef_route(AdxSnd *snd, Sint32 ch, Sint32 mixs, Sint32 level)
{
    Uint8 val;

    val = (Uint8)(((mixs & 0x0F) << 3) | (level & 7));
    if (ch == 0) {
        snd->cmd_prm[4] = (Uint16)((snd->cmd_prm[4] & 0xFF00U) | val);
    } else {
        snd->cmd_prm[4] = (Uint16)((snd->cmd_prm[4] & 0x00FFU) | ((Uint32)val << 8));
    }
    snd->ef_pan[ch] = val;
    snd->mixs[ch] = (Sint8)mixs;
}

void adxsnd_set_level(AdxSnd *snd, Sint32 level)
{
    snd->cmd_prm[0] = (Uint16)((snd->cmd_prm[0] & ~0x00E0U) | ((level & 7) << 5));
}

void adxsnd_set_pan(AdxSnd *snd, Sint32 pan)
{
    Sint32 p;

    if (pan >= 0) {
        p = pan & 0x0F;
    } else {
        p = (-pan & 0x0F) | 0x10;
    }
    snd->cmd_prm[0] = (Uint16)(p | ((Sint16)snd->cmd_prm[0] & -32));
}

void adxsnd_set_id(AdxSnd *snd, Sint32 id)
{
    snd->id = (Sint8)id;
    snd->cmd_prm[0] = (Uint16)((snd->cmd_prm[0] & ~0x0700U) | ((id << 8) & 0x0700));
}

void adxsnd_set_clear_unit(AdxSnd *snd, Sint32 unit)
{
    snd->clear_unit = unit;
}

AdxSnd *adxsnd_create(void)
{
    AdxSnd *snd;

    snd = adxsnd_alloc();
    if (snd == NULL) {
        return NULL;
    }

    snd->nsmpl = 0;
    snd->wpos = 0;
    snd->rpos = 0;
    snd->stat = 0;
    snd->clear_unit = 4096;
    snd->clear_rem = 0x7FFFFFFF;

    adxsnd_set_buf(snd, SCSP_ADX_PCM_BUF, 8192);
    adxsnd_set_sfreq(snd, 44100);
    adxsnd_set_bits(snd, 16);
    adxsnd_set_nch(snd, 2);
    adxsnd_set_id(snd, 7);
    adxsnd_set_pan(snd, 0);
    adxsnd_set_level(snd, 7);
    adxsnd_set_ef_route(snd, 0, 14, 7);
    adxsnd_set_ef_route(snd, 1, 15, 7);
    snd->cmd_prm[5] = 0U;
    return snd;
}

void adxsnd_destroy(AdxSnd *snd)
{
    adxsnd_stop(snd);
    adxsnd_release(snd);
}

void adxsnd_clear_played_samples(AdxSnd *snd)
{
    Sint32 available, count, pos, first, old, current;

    if (!snd->stat) {
        return;
    }
    if (snd->clear_rem < snd->buf_smpl) {
        available = snd->buf_smpl - snd->nsmpl;
        count = snd->clear_unit;
        if (count > available - snd->clear_rem) {
            count = available - snd->clear_rem;
        }
        count = count < 0 ? 0 : count;
        pos = (snd->wpos + snd->clear_rem) % snd->buf_smpl;
        snd->clear_rem += count;
        first = snd->buf_smpl - pos;
        if (first > count) {
            first = count;
        }
        count -= first;
        adxsnd_clear_pcm(snd, pos, first);
        adxsnd_clear_pcm(snd, 0, count);
    }
    old = snd->rpos;
    current = adxsnd_get_play_pos(snd);
    if (old == current) {
        return;
    }
    count = (current < old ? snd->buf_smpl + current : current) - old;
    snd->rpos += count;
    if (snd->rpos >= snd->buf_smpl) {
        snd->rpos -= snd->buf_smpl;
    }
    snd->nsmpl -= count;
    if (snd->nsmpl < 0) {
        snd->nsmpl = 0;
        snd->rpos = 0;
        snd->wpos = 0;
    }
}

void adxsnd_exec_server(void)
{
    Sint32 i;

    for (i = 0; i < 8; i++) {
        if (g_adx_sound_pool[i].used == 1) {
            adxsnd_clear_played_samples(&g_adx_sound_pool[i]);
        }
    }
}
