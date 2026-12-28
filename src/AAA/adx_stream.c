/* CRI ADX Stream Player (ADXS / ADXD) state machine. */

#include "saturn/types.h"
#include "baroque/adx.h"

AdxStream g_adx_streams[16] __attribute__((section(".xbss"))) = { 0 };

void adxs_apply_snd_params(AdxStream *st, Sint32 sfreq)
{
    Sint32 nch;
    Sint32 i;

    adxsnd_set_sfreq(st->snd, sfreq);
    nch = adxb_get_code_type(st->adxb);
    if (nch > st->max_nch) {
        nch = st->max_nch;
    }
    adxsnd_set_nch(st->snd, nch);
    adxsnd_set_clear_unit(st->snd, st->prep_smpl);

    for (i = 0; i < nch; i++) {
        if (st->filter[i] != NULL) {
            adx_scsp_set_filter_rate(st->filter[i], adxb_get_sfreq(st->adxb));
        }
    }

    if (nch == 1) {
        if (st->pan[0] == -128) {
            adxsnd_set_out_pan(st->snd, 0, 7, 0);
        } else {
            adxsnd_set_out_pan(st->snd, 0, 7, st->pan[0]);
        }
    } else {
        if (st->pan[0] == -128) {
            adxsnd_set_out_pan(st->snd, 0, 7, -15);
        } else {
            adxsnd_set_out_pan(st->snd, 0, 7, st->pan[0]);
        }
        if (st->pan[1] == -128) {
            adxsnd_set_out_pan(st->snd, 1, 7, 15);
        } else {
            adxsnd_set_out_pan(st->snd, 1, 7, st->pan[1]);
        }
    }
    adxsnd_set_vol(st->snd, st->vol);
}

Sint32 adxs_cb_get_out(AdxStream *st, Sint32 *wpos, Sint32 *req_smpl, Sint32 *skip_smpl)
{
    AdxStream *stream = st;

    *wpos = adxsnd_get_wpos(stream->snd);
    *req_smpl = (adxsnd_get_space(stream->snd) < stream->prep_smpl)
                ? adxsnd_get_space(stream->snd)
                : stream->prep_smpl;

    if (adxb_get_lp_flg(stream->adxb) > 0 && stream->loop_en != 0) {
        *skip_smpl = adxb_get_lp_start_byte(stream->adxb) - stream->cur_smpl;
    } else {
        *skip_smpl = 0x1FFFFFFF;
    }
    return adxb_get_lp_end_byte(stream->adxb);
}

void adxs_loop_notify_nop(Sint32 cur, Sint32 end)
{
}

Sint32 adxs_exec_dec(AdxStream *st)
{
    Sint32 nbyte;
    AdxBasic *adxb;
    Sint32 last_bytes;
    Sint32 last_smpl;
    Sint32 imask;
    Sint8 *rptr;
    Sint32 blk_smpl;

    adxb = st->adxb;
    if (adxb_get_stat(adxb) == 3) {
        last_bytes = adxb_get_last_bytes(adxb);
        last_smpl = adxb_get_last_smpl(adxb);
        adx_ring_advance_read(st->ring, last_bytes);

        imask = adxs_lock(st);
        adxsnd_advance_write_cursor(st->snd, last_smpl);
        st->total_dec_smpl += last_smpl;
        adxs_unlock(st, imask);

        st->cur_smpl += last_smpl;
        st->cur_byte += last_bytes;

        if (adxb_get_lp_flg(st->adxb) > 0 && st->loop_en != 0 &&
            st->cur_smpl >= adxb_get_lp_start_byte(st->adxb)) {
            adx_ring_advance_read(st->ring, st->lp_skip_bytes);
            adxs_loop_notify_nop(st->cur_smpl, adxb_get_lp_start_byte(st->adxb));
            st->cur_smpl = adxb_get_lp_type(st->adxb);
            st->cur_byte = adxb_get_lp_start_smpl(st->adxb);
            st->lp_cnt++;
            st->lp_cb(st->lp_cb_obj);
        }
        adxb_reset_end(adxb);
    }

    if (adxb_get_stat(adxb) == 0) {
        rptr = adx_ring_get_read_ptr(st->ring, &nbyte);
        if (*(SaturnSint16Alias *)rptr == (Sint16)0x8001) {
            return 0;
        }
        blk_smpl = adxb_get_blk_size(st->adxb);
        if (adxsnd_get_space(st->snd) < blk_smpl) {
            return 1;
        }
        if (adx_ring_get_ndata(st->ring) <= adxb_get_nch(st->adxb) * 2) {
            st->underrun_flg = -1;
            st->underrun_cnt++;
        } else {
            st->underrun_flg = 0;
            st->underrun_cnt = 0;
        }
        adxb_entry_data(adxb, rptr, nbyte);
        adxb_start(adxb);
    }
    return 1;
}

Sint32 adxs_exec_dec_wrap(AdxStream *st)
{
    return adxs_exec_dec(st);
}

void adxs_exec_decinfo(AdxStream *st)
{
    Sint32 nbyte;
    AdxRingBuf *ring;
    Sint8 *rptr;
    Sint16 hdr_size;
    Sint32 lp_end_byte;
    Sint32 sfreq;

    if (st->stop_req == 1) {
        adx_ring_reset(st->ring);
        st->stat = 0;
        return;
    }

    ring = st->ring;
    rptr = adx_ring_get_read_ptr(ring, &nbyte);
    if (nbyte < 16) {
        return;
    }
    hdr_size = (Sint16)adxb_entry_hdr(st->adxb, rptr, nbyte);
    if (adx_ring_get_ndata(ring) < hdr_size || hdr_size == 0) {
        return;
    }
    if (adx_scmd_reserve(2) == 0) {
        return;
    }

    adxb_set_get_cb(st->adxb, (AdxBasicGetCb)adxs_cb_get_out, st);
    lp_end_byte = adxb_get_lp_end_smpl(st->adxb);
    st->lp_skip_bytes = st->sector_size - (lp_end_byte % st->sector_size);
    st->lp_skip_bytes = st->lp_skip_bytes % st->sector_size;
    adx_ring_advance_read(st->ring, hdr_size);
    st->cur_byte += hdr_size;

    sfreq = adxb_get_sfreq(st->adxb);
    if (adxb_get_lp_flg(st->adxb) > 0 && st->loop_en != 0) {
        st->prep_smpl = (sfreq / st->vsync_hz) * 3;
    } else {
        st->prep_smpl = ((sfreq / st->vsync_hz) * 3) / 2;
    }
    st->smpl_per_tick = sfreq / st->vsync_hz;
    adxs_apply_snd_params(st, sfreq);
    adx_scmd_exec();
    st->stat = 2;
}

void adxs_exec_prep(AdxStream *st)
{
    Sint32 blk_smpl;

    if (st->stop_req == 1) {
        adx_ring_reset(st->ring);
        st->stat = 0;
        return;
    }

    blk_smpl = adxb_get_blk_size(st->adxb);
    if (adxs_exec_dec_wrap(st) == 0 ||
        adxsnd_get_nsmpl(st->snd) >= st->prep_smpl ||
        adxsnd_get_space(st->snd) <= blk_smpl) {
        st->ready_flg = 1;
        if (st->pause_flg == 0) {
            if (adxsnd_start(st->snd) == 1) {
                st->last_rpos = adxsnd_get_rpos(st->snd);
                st->stat = 3;
                st->lp_cnt = 0;
            }
        }
    }
}

void adxs_exec_play(AdxStream *st)
{
    if (st->stop_req == 1) {
        adxsnd_stop(st->snd);
        adx_ring_reset(st->ring);
        return;
    }

    if (adxs_exec_dec_wrap(st) == 0) {
        adxsnd_start_clear(st->snd);
        st->stat = 4;
    }
}

void adxs_exec_decend(AdxStream *st)
{
    if (st->stop_req == 1) {
        adxsnd_stop(st->snd);
        adx_ring_reset(st->ring);
        return;
    }

    if (adxsnd_get_nsmpl(st->snd) == 0) {
        adx_ring_reset(st->ring);
        adxsnd_stop(st->snd);
        st->stat = 5;
    }
}

void adxs_exec_playend(AdxStream *st)
{
    if (st->stop_req == 1) {
        st->stat = 0;
    }
}

void adxs_exec_hndl(AdxStream *st)
{
    if (st->stat == 3) {
        adxs_exec_play(st);
    } else if (st->stat == 1) {
        adxs_exec_decinfo(st);
    } else if (st->stat == 2) {
        adxs_exec_prep(st);
    } else if (st->stat == 4) {
        adxs_exec_decend(st);
    } else if (st->stat == 5) {
        adxs_exec_playend(st);
    }

    if (st->stat >= 3) {
        if (adxsnd_get_rpos(st->snd) != st->last_rpos) {
            st->last_rpos = adxsnd_get_rpos(st->snd);
            st->interp_smpl = 0;
        } else {
            st->interp_smpl += st->smpl_per_tick;
        }
    }
}

void adxs_exec_server(void)
{
    Sint32 i;
    AdxStream *p;

    adxsnd_exec_server();
    adxb_exec_server();
    for (i = 0; i < 16; i++) {
        p = &g_adx_streams[i];
        if (p->used == 1) {
            adxs_exec_hndl(p);
        }
    }
    adxb_exec_server();
}
