#include "baroque/adx.h"
#include "saturn/sh2.h"

Sint32 adxs_status(AdxStream *st)
{
    return st->stat;
}

Sint32 adxs_is_ready(const AdxStream *st)
{
    return st->ready_flg;
}

Sint32 adxs_decoded_samples(const AdxStream *st)
{
    return st->total_dec_smpl;
}

void adxs_get_time(AdxStream *st, Sint32 *time, Sint32 *scale)
{
    if (st->stat <= 2) {
        *time = 0;
        *scale = 1;
        return;
    }
    *scale = adxb_get_sfreq(st->adxb);
    if (st->stat == 5) {
        *time = st->total_dec_smpl;
    } else {
        *time = st->total_dec_smpl - adxsnd_get_nsmpl(st->snd) + st->interp_smpl;
    }
    if (*time < st->last_time) {
        *time = st->last_time;
    } else {
        st->last_time = *time;
    }
}

void adxs_advance_write(AdxStream *st, Sint32 size)
{
    adx_ring_advance_write(st->ring, size);
}

Sint32 adxs_write_space(AdxStream *st)
{
    return adx_ring_get_space(st->ring);
}

Sint8 *adxs_write_ptr(AdxStream *st, Sint32 *size)
{
    return adx_ring_get_write_ptr(st->ring, size);
}

Sint8 *adxs_read_ptr(AdxStream *st, Sint32 *size)
{
    return adx_ring_get_read_ptr(st->ring, size);
}

void adxs_seek_ring(AdxStream *st, Sint32 pos)
{
    adx_ring_seek(st->ring, pos);
}

Sint8 *adxs_ring_buffer(AdxStream *st)
{
    return adx_ring_get_buf(st->ring);
}

Sint32 adxs_ring_size(AdxStream *st)
{
    return adx_ring_get_bsize(st->ring);
}

void adxs_reset_ring(AdxStream *st)
{
    adx_ring_reset(st->ring);
}

Sint32 adxs_get_sfreq(const AdxStream *st)
{
    return adxb_get_sfreq(st->adxb);
}

Sint32 adxs_code_type(AdxStream *st)
{
    return adxb_get_code_type(st->adxb);
}

Sint32 adxs_get_total_smpl(const AdxStream *st)
{
    return adxb_get_total_smpl(st->adxb);
}

Sint32 adxs_loop_flag(AdxStream *st)
{
    return adxb_get_lp_flg(st->adxb);
}

Sint32 adxs_loop_type(AdxStream *st)
{
    return adxb_get_lp_type(st->adxb);
}

Sint32 adxs_loop_start_sample(AdxStream *st)
{
    return adxb_get_lp_start_smpl(st->adxb);
}

Sint32 adxs_loop_start_byte(AdxStream *st)
{
    return adxb_get_lp_start_byte(st->adxb);
}

Sint32 adxs_loop_end_sample(AdxStream *st)
{
    return adxb_get_lp_end_smpl(st->adxb);
}

void adxs_set_level(AdxStream *st, Sint32 level)
{
    if (level >= 0) {
        st->vol = 0;
    } else if (level <= -959) {
        st->vol = 255;
    } else {
        st->vol = (level * 255 - 128) / -959;
    }
    if (st->stat > 2) {
        adxsnd_set_vol(st->snd, st->vol);
    }
}

Sint32 adxs_attenuation(AdxStream *st)
{
    return st->vol;
}

void adxs_set_pan(AdxStream *st, Sint32 ch, Sint32 pan)
{
    st->pan[ch] = pan;
    if (st->stat > 2) {
        if (pan == -128) {
            if (adxs_code_type(st) == 1) {
                adxsnd_set_out_pan(st->snd, 0, 7, 0);
            } else if (ch == 0) {
                adxsnd_set_out_pan(st->snd, 0, 7, -15);
            } else {
                adxsnd_set_out_pan(st->snd, 1, 7, 15);
            }
        } else {
            adxsnd_set_out_pan(st->snd, ch, 7, pan);
        }
    }
}

Sint32 adxs_get_pan(const AdxStream *st, Sint32 channel)
{
    return st->pan[channel];
}

void adxs_set_prep_smpl(AdxStream *st, Sint32 samples)
{
    st->prep_smpl = samples;
}

void adxs_set_vsync_hz(AdxStream *st, Sint32 hz)
{
    st->vsync_hz = hz;
}

void adxs_set_sector_size(AdxStream *st, Uint32 size)
{
    st->sector_size = size;
}

Sint32 adxs_sector_size(AdxStream *st)
{
    return st->sector_size;
}

Sint32 adxs_get_loop_count(const AdxStream *st)
{
    return st->lp_cnt;
}

AdxBasic *adxs_get_decoder(const AdxStream *st)
{
    return st->adxb;
}

void adxs_set_decoder_mode(AdxStream *st, Sint32 mode)
{
    AdxPd *pd = adxb_get_pd(adxs_get_decoder(st));

    if (mode == 1) {
        adxpd_set_mode(pd, mode);
    } else {
        adxpd_set_mode(pd, 0);
    }
}

void adxs_set_loop_callback(AdxStream *st, AdxStreamLoopCb callback, struct AdxPlayer *player)
{
    st->lp_cb = callback;
    st->lp_cb_obj = player;
}

void adxs_enable_loop(AdxStream *st, Sint32 loop)
{
    st->loop_en = loop;
}
