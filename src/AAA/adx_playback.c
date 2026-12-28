#include "adx_player.h"
#include "saturn/sh2.h"

void adxs_finish_dsp(void)
{
    adx_dsp_finish();
}

void adxs_init_dsp(void)
{
    adx_dsp_init();
}

Sint32 adxs_lock(AdxStream *st)
{
    Sint32 mask = (sh2_get_sr() & 0xf0) >> 4;

    sh2_set_sr(sh2_get_sr() | 0xf0);
    return mask;
}

void adxs_unlock(AdxStream *st, Sint32 mask)
{
    Uint32 sr = sh2_get_sr();

    sr &= ~0xf0UL;
    sr |= (Uint32)mask << 4;
    sh2_set_sr(sr);
}

AdxStream *adxs_create(AdxPlayerParams *params)
{
    Sint32 i, ch;
    AdxStream *st;

    for (i = 0; i < 16; i++) {
        if (g_adx_streams[i].used == 0) {
            break;
        }
    }
    if (i >= 16) {
        return NULL;
    }
    st = &g_adx_streams[i];
    st->stat = 0;
    st->ring = adx_ring_create(params->buffer, params->size, params->sectors, 1);
    st->adxb = adxb_create((const AdxBasicPrm *)params);
    st->snd = adxsnd_create();
    adxsnd_set_buf(st->snd, params->work, params->samples);
    adxsnd_set_bits(st->snd, 16);
    adxsnd_set_level(st->snd, 0);
    adxsnd_set_id(st->snd, params->sound_id);
    for (ch = 0; ch < params->channels; ch++) {
        adxsnd_set_ef_route(st->snd, ch, params->channel[ch], 7);
        st->filter[ch] = adx_scsp_find_filter(params->channel[ch]);
    }
    st->max_nch = params->channels;
    st->stop_req = 0;
    st->pause_flg = 0;
    st->total_dec_smpl = 0;
    st->ready_flg = 0;
    st->sector_size = 2048;
    adxs_set_level(st, 0);
    st->pan[0] = -128;
    st->pan[1] = -128;
    st->last_time = 0;
    st->last_rpos = 0;
    st->interp_smpl = 0;
    st->smpl_per_tick = 0;
    st->open_mode = params->open_mode;
    st->prep_smpl = params->samples / 2;
    st->vsync_hz = 60;
    st->lp_cb = adx_player_noop_callback;
    st->lp_cb_obj = NULL;
    st->lp_cnt = 0;
    st->loop_en = 1;
    st->used = 1;
    return &g_adx_streams[i];
}

void adxs_destroy(AdxStream *st)
{
    if (st != NULL) {
        st->used = 0;
        adx_ring_destroy(st->ring);
        adxsnd_destroy(st->snd);
        adxb_destroy(st->adxb);
        memset(st, 0, sizeof(*st));
    }
}

void adxs_toggle_pause(AdxStream *st)
{
    if (st->pause_flg == 0) {
        st->pause_flg = 1;
    } else if (st->pause_flg == 1) {
        st->pause_flg = 0;
    }
}

void adxs_start(AdxStream *st)
{
    if (st->stat == 0) {
        st->total_dec_smpl = 0;
        st->last_time = 0;
        st->last_rpos = 0;
        st->interp_smpl = 0;
        st->smpl_per_tick = 0;
        st->ready_flg = 0;
        st->stop_req = 0;
        st->cur_smpl = 0;
        st->cur_byte = 0;
        st->stat = 1;
    }
}

void adxs_stop(AdxStream *st)
{
    if (st->stat != 0) {
        adxsnd_stop(st->snd);
        adx_ring_reset(st->ring);
        adxb_stop(st->adxb);
        st->stat = 0;
    }
}
