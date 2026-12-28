#include "saturn/types.h"
#include "baroque/adx.h"

AdxPd g_adx_packet_decoders[8] __attribute__((section(".xbss"))) = { 0 };

/* CRI ADX Packet Decoder (ADXPD) and ADX bitstream header parser. */

void adxpd_init(void)
{
    memset(g_adx_packet_decoders, 0, sizeof(g_adx_packet_decoders));
    adx_dsp_init();
}

AdxPd *adxpd_create(void)
{
    Sint32 i;
    AdxPd *pd;

    for (i = 0; i < 8; i++) {
        if (g_adx_packet_decoders[i].used == ADXPD_UNUSED) {
            break;
        }
    }
    if (i == 8) {
        return NULL;
    }

    pd = &g_adx_packet_decoders[i];
    memset(pd, 0, sizeof(*pd));
    pd->used = ADXPD_USED;
    pd->id = i;
    pd->mode = ADXPD_MODE_DSP;
    pd->stat = ADXPD_STAT_STOP;
    return pd;
}

void adxpd_destroy(AdxPd *pd)
{
    if (pd != NULL) {
        pd->used = ADXPD_UNUSED;
        memset(pd, 0, sizeof(*pd));
    }
}

void adxpd_set_mode(AdxPd *pd, Sint32 mode)
{
    pd->mode = mode;
}

Sint32 adxpd_get_stat(const AdxPd *pd)
{
    return pd->stat;
}

Sint32 adxpd_entry_mono(AdxPd *pd, void *in_buf, Sint32 nblk, Sint16 *out_l)
{
    if (pd->stat == ADXPD_STAT_STOP) {
        pd->nch = 1;
        pd->in_buf = in_buf;
        pd->nblk = nblk;
        pd->out_l = out_l;
        pd->out_r = NULL;
        return 1;
    }
    return 0;
}

Sint32 adxpd_decode_stereo(AdxPd *pd, void *in_buf, Sint32 nblk_right, Sint16 *out_l, Sint16 *out_r)
{
    if (pd->stat == ADXPD_STAT_STOP) {
        pd->nch = 2;
        pd->in_buf = in_buf;
        pd->nblk = nblk_right;
        pd->out_l = out_l;
        pd->out_r = out_r;
        return 1;
    }
    return 0;
}

void adxpd_start(AdxPd *pd)
{
    if (pd->stat == ADXPD_STAT_STOP) {
        pd->ndec = 0;
        pd->stat = ADXPD_STAT_START;
    }
}

void adxpd_stop(AdxPd *pd)
{
    pd->stat = ADXPD_STAT_STOP;
    adx_dsp_reset(pd->id);
}

void adxpd_reset(AdxPd *pd)
{
    if (pd->stat == ADXPD_STAT_END) {
        pd->stat = ADXPD_STAT_STOP;
    }
}

Sint32 adxpd_get_num_blk(const AdxPd *pd)
{
    return pd->ndec;
}

void adxpd_exec_cpu(AdxPd *pd)
{
    if (pd->stat == ADXPD_STAT_START) {
        pd->stat = ADXPD_STAT_BUSY;
    }
    if (pd->stat == ADXPD_STAT_BUSY) {
        if (pd->nch == 1) {
            pd->ndec = adx_unpack_mono(pd->in_buf, pd->nblk, pd->out_l);
        } else {
            pd->ndec = adx_unpack_stereo(pd->in_buf, pd->nblk, pd->out_l, pd->out_r);
        }
        pd->stat = ADXPD_STAT_END;
    }
}

void adxpd_exec_dsp(AdxPd *pd)
{
    if (pd->stat == ADXPD_STAT_START) {
        if (adx_dsp_check_end() != 0) {
            if (pd->nch == 1) {
                adx_dsp_entry_mono(pd->id, pd->in_buf, pd->nblk, pd->out_l);
            } else {
                adx_dsp_prepare_stereo(pd->id, pd->in_buf, pd->nblk, pd->out_l, pd->out_r);
            }
        }
    }
    if (pd->stat == ADXPD_STAT_BUSY) {
        if (adx_dsp_check_end() != 0) {
            pd->ndec = adx_dsp_get_num_blk(pd->id);
            adx_dsp_reset(pd->id);
            pd->stat = ADXPD_STAT_END;
        }
    }
}

void adxpd_exec_server(void)
{
    Sint32 i;
    Sint32 need_start;
    AdxPd *pd;

    for (i = 0; i < 8; i++) {
        pd = &g_adx_packet_decoders[i];
        if (pd->used == ADXPD_USED) {
            if (pd->mode == ADXPD_MODE_DSP) {
                adxpd_exec_dsp(pd);
            } else {
                adxpd_exec_cpu(pd);
            }
        }
    }

    need_start = 0;
    for (i = 0; i < 8; i++) {
        if (g_adx_packet_decoders[i].used == ADXPD_USED &&
            g_adx_packet_decoders[i].stat == ADXPD_STAT_START) {
            g_adx_packet_decoders[i].stat = ADXPD_STAT_BUSY;
            need_start = 1;
        }
    }
    if (need_start == 1 && adx_dsp_check_end() != 0) {
        adx_dsp_start();
    }
}
