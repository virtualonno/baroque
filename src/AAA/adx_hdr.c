#include "saturn/types.h"
#include "baroque/adx.h"

AdxBasic g_adxb_pool[8] __attribute__((section(".xbss"))) = { 0 };

/*
 * CRI ADX Basic Decoder (ADXB) header accessors, decode scheduling, PCM ring
 * wrap-around, and server loop.
 */

void adxb_destroy(AdxBasic *adxb);

void adxb_init_pool(void)
{
    adxpd_init();
    memset(g_adxb_pool, 0, sizeof(g_adxb_pool));
}

Sint32 adxb_get_output_window(AdxBasic *adxb, Sint32 *wpos, Sint32 *req, Sint32 *skip)
{
    *wpos = adxb->out_wpos;
    *req = *skip = adxb->pcm_buf_smpl - adxb->out_wpos;
    return (Sint32)adxb->pcm_buf;
}

void adxb_default_done_cb(void *obj, Sint32 nbyte, Sint32 nsmpl)
{
    AdxBasic *adxb = (AdxBasic *)obj;

    adxb->out_wpos += nsmpl;
}

AdxBasic *adxb_create(const AdxBasicPrm *prm)
{
    Sint32 i;
    AdxBasic *adxb;

    for (i = 0; i < 8; i++) {
        if (g_adxb_pool[i].used == 0) {
            break;
        }
    }
    if (i == 8) {
        return NULL;
    }

    adxb = &g_adxb_pool[i];
    memset(adxb, 0, sizeof(*adxb));
    adxb->used = 1;
    adxb->pd = adxpd_create();
    if (adxb->pd == NULL) {
        adxb_destroy(adxb);
        return NULL;
    }

    adxb->max_nch = 2;
    adxb->pcm_buf = prm->pcm_buf;
    adxb->pcm_buf_smpl = prm->pcm_buf_smpl;
    adxb->pcm_buf_dist = prm->pcm_buf_dist;
    adxb->cb_get = (AdxBasicGetCb)adxb_get_output_window;
    adxb->cb_get_obj = adxb;
    adxb->cb_done = adxb_default_done_cb;
    adxb->cb_done_obj = adxb;
    return adxb;
}

void adxb_destroy(AdxBasic *adxb)
{
    if (adxb != NULL) {
        adxpd_destroy(adxb->pd);
        memset(adxb, 0, sizeof(*adxb));
        adxb->used = 0;
    }
}

Sint32 adxb_parse_hdr(AdxBasic *adxb, const AdxHdrRaw *hdr_buf, Sint32 nbyte)
{
    Sint16 hdr_size;

    adxb->format = 1;
    if (adx_parse_header(hdr_buf, nbyte, &hdr_size,
                     &adxb->code_type, &adxb->bit_depth, &adxb->blk_bytes,
                     &adxb->nch, &adxb->sfreq, &adxb->total_smpl,
                     &adxb->blk_smpl) < 0) {
        return 0;
    }
    if (adx_parse_cutoff(hdr_buf, nbyte, &adxb->cutoff) < 0) {
        return 0;
    }
    adx_parse_loop(hdr_buf, nbyte, &adxb->lp_ins, &adxb->lp_flg,
                 &adxb->lp_type, &adxb->lp_start_smpl, &adxb->lp_start_byte,
                 &adxb->lp_end_smpl, &adxb->lp_end_byte);

    adxb->xfer.dec_nch = adxb->nch;
    adxb->xfer.blk_bytes = adxb->blk_bytes;
    adxb->xfer.blk_smpl = adxb->blk_smpl;
    adxb->xfer.out_buf = adxb->pcm_buf;
    adxb->xfer.out_max_smpl = adxb->pcm_buf_smpl;
    adxb->xfer.out_dist = adxb->pcm_buf_dist;
    adxb->xfer_k0 = adxb->filter_k0;
    adxb->xfer_k1 = adxb->filter_k1;
    adxb->dec_work_ptr = adxb->dec_work;
    adxb->out_wpos = 0;
    adxb->dec_state = 0;
    memset(adxb->dec_work, 0, 4U);
    return hdr_size;
}

Sint32 adxb_entry_hdr(AdxBasic *adxb, void *hdr_buf, Sint32 nbyte)
{
    return adxb_parse_hdr(adxb, (const AdxHdrRaw *)hdr_buf, nbyte);
}

void adxb_set_get_cb(AdxBasic *adxb, AdxBasicGetCb cb, void *obj)
{
    adxb->cb_get = cb;
    adxb->cb_get_obj = obj;
}

void adxb_set_done_cb(AdxBasic *adxb, AdxBasicDoneCb cb, void *obj)
{
    adxb->cb_done = cb;
    adxb->cb_done_obj = obj;
}

Sint32 adxb_get_lp_end_byte(const AdxBasic *adxb)
{
    return (Sint32)adxb->pcm_buf;
}

Sint32 adxb_get_sfreq(const AdxBasic *adxb)
{
    return adxb->sfreq;
}

Sint32 adxb_get_code_type(const AdxBasic *adxb)
{
    return adxb->nch;
}

Sint32 adxb_get_blk_size(const AdxBasic *adxb)
{
    return adxb->blk_smpl;
}

Sint32 adxb_get_nch(const AdxBasic *adxb)
{
    return adxb->blk_bytes;
}

Sint32 adxb_get_total_smpl(const AdxBasic *adxb)
{
    return adxb->total_smpl;
}

Sint32 adxb_get_hdr_size(const AdxBasic *adxb)
{
    return adxb->cutoff;
}

Sint32 adxb_get_total_blk(const AdxBasic *adxb)
{
    return adxb->lp_ins;
}

Sint32 adxb_get_lp_flg(const AdxBasic *adxb)
{
    return adxb->lp_flg;
}

Sint32 adxb_get_lp_type(const AdxBasic *adxb)
{
    return adxb->lp_start_smpl;
}

Sint32 adxb_get_lp_start_smpl(const AdxBasic *adxb)
{
    return adxb->lp_start_byte;
}

Sint32 adxb_get_lp_start_byte(const AdxBasic *adxb)
{
    return adxb->lp_end_smpl;
}

Sint32 adxb_get_lp_end_smpl(const AdxBasic *adxb)
{
    return adxb->lp_end_byte;
}

Sint32 adxb_get_stat(const AdxBasic *adxb)
{
    return adxb->stat;
}

void adxb_entry_data(AdxBasic *adxb, void *buf, Sint32 nbyte)
{
    adxb->xfer.in_buf = buf;
    adxb->xfer.in_bytes = ((nbyte / adxb->blk_bytes) / 2) * 2;
    adxb->dec_total_smpl = 0;
    adxb->last_smpl = 0;
    adxb->last_bytes = 0;
}

void adxb_start(AdxBasic *adxb)
{
    if (adxb->stat == ADXB_STAT_STOP) {
        adxb->stat = ADXB_STAT_START;
    }
}

void adxb_stop(AdxBasic *adxb)
{
    adxpd_stop(adxb->pd);
    adxb->stat = ADXB_STAT_STOP;
}

void adxb_reset_end(AdxBasic *adxb)
{
    if (adxb->stat == ADXB_STAT_END) {
        adxpd_reset(adxb->pd);
        adxb->stat = ADXB_STAT_STOP;
    }
}

Sint32 adxb_get_last_bytes(const AdxBasic *adxb)
{
    return adxb->last_bytes;
}

Sint32 adxb_get_last_smpl(const AdxBasic *adxb)
{
    return adxb->last_smpl;
}

struct AdxPd *adxb_get_pd(const AdxBasic *adxb)
{
    return adxb->pd;
}

void adxb_decode_blocks(AdxBasic *adxb, Sint32 nblk)
{
    AdxBasicXfer *p = &adxb->xfer;
    AdxPd *pd = adxb->pd;
    void *in_buf = p->in_buf;
    Sint16 *out = p->out_buf;
    Sint32 pos = p->out_wpos;

    out += pos;
    adxpd_entry_mono(pd, in_buf, nblk, out);
    adxpd_start(pd);
}

void adxb_start_dec_st(AdxBasic *adxb, Sint32 nblk)
{
    AdxBasicXfer *p = &adxb->xfer;
    struct AdxPd *pd = adxb->pd;
    void *in_buf = p->in_buf;
    Sint16 *out_l = p->out_buf + p->out_wpos;
    Sint16 *out_r = out_l + p->out_dist;

    adxpd_decode_stereo(pd, in_buf, nblk * 2, out_l, out_r);
    adxpd_start(pd);
}

void adxb_prepare_decode(AdxBasic *adxb)
{
    AdxBasicXfer *p = &adxb->xfer;
    Sint32 max, skip, wpos, blk, pad, rem, size, room, last, avail, adjusted;
    Sint32 nblk, nblk_skip, nblk_room, nblk_req, req;

    nblk = p->in_bytes / p->dec_nch;
    max = p->out_max_smpl;
    wpos = p->out_wpos;
    blk = p->blk_smpl;
    req = p->out_req_smpl;
    skip = p->out_skip_smpl;

    /* Round the skip and the remaining output space up to whole blocks. */
    size = skip + blk - 1;
    nblk_skip = size / blk;
    rem = size - nblk_skip * blk + 1;
    pad = blk - rem;

    avail = max - wpos;
    nblk_room = (avail + blk - 1) / blk;
    room = nblk_room * blk;
    if (nblk_skip < nblk_room) {
        last = wpos + room - pad;
        if (last < max)
            nblk_room++;
    }
    if (skip < req)
        req += pad;
    adjusted = req;
    nblk_req = adjusted / blk;

    if (nblk > nblk_req)
        nblk = nblk_req;
    if (nblk > nblk_skip)
        nblk = nblk_skip;
    if (nblk > nblk_room)
        nblk = nblk_room;

    if (p->dec_nch == 2)
        adxb_start_dec_st(adxb, nblk);
    else
        adxb_decode_blocks(adxb, nblk);
}

void adxb_copy_pcm(Sint16 *dst, const Sint16 *src, Sint32 nsmpl)
{
    for (; nsmpl > 0; nsmpl--) {
        *dst++ = *src++;
    }
}

void adxb_wrap_pcm_st(Sint16 *buf, Sint32 pos, Sint32 dist, Sint32 nsmpl)
{
    adxb_copy_pcm(buf, buf + pos, nsmpl);
    adxb_copy_pcm(buf + dist, buf + (pos + dist), nsmpl);
}

void adxb_wrap_pcm_mono(Sint16 *buf, Sint32 pos, Sint32 dist, Sint32 nsmpl)
{
    adxb_copy_pcm(buf, buf + pos, nsmpl);
}

void adxb_decode_finish(AdxBasic *adxb)
{
    AdxBasicXfer *p = &adxb->xfer;
    Sint32 blk_smpl = p->blk_smpl;
    Sint32 blk_bytes = p->blk_bytes;
    Sint32 skip = p->out_skip_smpl;
    Sint32 wpos = p->out_wpos;
    Sint16 *out_buf = p->out_buf;
    Sint32 pcm_smpl = adxb->pcm_buf_smpl;
    Sint32 pcm_dist = adxb->pcm_buf_dist;
    Sint32 b1;
    Sint32 r;
    Sint32 rem;
    Sint32 ndec;
    Sint32 nsmpl;

    b1 = (skip + blk_smpl - 1) / blk_smpl;
    r = (skip + blk_smpl - 1) % blk_smpl + 1;
    rem = blk_smpl - r;
    ndec = adxpd_get_num_blk(adxb->pd);
    nsmpl = (ndec * blk_smpl) / p->dec_nch;
    if (b1 <= ndec) {
        nsmpl -= rem;
    }
    adxb->last_smpl = nsmpl;
    adxb->last_bytes = ndec * blk_bytes;
    wpos += nsmpl;
    if (wpos >= pcm_smpl) {
        wpos -= pcm_smpl;
        if (p->dec_nch == 2) {
            adxb_wrap_pcm_st(out_buf, pcm_smpl, pcm_dist, wpos);
        } else {
            adxb_wrap_pcm_mono(out_buf, pcm_smpl, pcm_dist, wpos);
        }
    }
}

void adxb_poll_decode(AdxBasic *adxb)
{
    AdxBasicXfer *p = &adxb->xfer;
    Sint32 block;
    AdxBasicGetCb cb;
    AdxBasicGetCb *slot = &cb;
    AdxBasicGetCb *loc;
    Sint32 count;
    Sint32 *pos, *req, *skip;

    if (adxb->stat == ADXB_STAT_START && adxpd_get_stat(adxb->pd) == ADXPD_STAT_STOP) {
        /* Keep a local copy of the output query callback across dispatch. */
        loc = &adxb->cb_get;
        skip = &p->out_skip_smpl;
        req = &p->out_req_smpl;
        pos = &p->out_wpos;
        *slot = *loc;
        (*slot)(adxb->cb_get_obj, pos, req, skip);

        /* Decode only complete pairs of sample blocks. */
        block = adxb->blk_smpl;
        count = p->out_req_smpl / (block * 2);
        p->out_req_smpl = (count << 1) * block;
        adxb_prepare_decode(adxb);
        adxb->stat = ADXB_STAT_BUSY;
    }
    if (adxb->stat == ADXB_STAT_BUSY && adxpd_get_stat(adxb->pd) == ADXPD_STAT_END) {
        adxb_decode_finish(adxb);
        adxpd_reset(adxb->pd);
        adxb->cb_done(adxb->cb_done_obj, adxb->last_bytes, adxb->last_smpl);
        adxb->stat = ADXB_STAT_END;
    }
}

void adxb_exec_hndl(AdxBasic *adxb)
{
    adxb_poll_decode(adxb);
}

void adxb_exec_server(void)
{
    Sint32 i;
    AdxBasic *p;

    adxpd_exec_server();
    for (i = 0; i < 8; i++) {
        p = &g_adxb_pool[i];
        if (p->used == 1) {
            adxb_exec_hndl(p);
        }
    }
    adxpd_exec_server();
}
