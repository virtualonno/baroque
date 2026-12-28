/*
 * Sega Saturn Cinepak 1.20 — Audio Output & Async PCM DMA Copy Module
 * Address range: 0x06064E7C .. 0x06065474 (14 functions, 1,528 bytes)
 */

#include "saturn/types.h"
#include "saturn/sh2.h"
#include "saturn/cpk.h"

/* 0x06064E7C */
void cpk_snd_init(void)
{
}

/* 0x06064E88 */
void cpk_snd_finish(void)
{
}

/* 0x06064E94 */
void cpk_snd_vbl_stub(void)
{
}

/* 0x06064EA0 */
void cpk_snd_freq_stub(CpkHn hn, Sint32 *freq, Sint32 *ch)
{
}

/* 0x06064EAC */
void cpk_snd_param_stub(CpkHn hn, Sint32 a, Sint32 b)
{
}

/* 0x06064EB8 */
void cpk_snd_pause_stub(void *a, Sint32 b, void *c, Sint32 d, Sint32 e)
{
}

/* 0x06064EC4 */
void cpk_snd_notify_read_ring(CpkHn hn, Sint32 size)
{
    CpkStatus *st;

    st = &(*hn)->status;
    st->ring_read_total += size;
    st->ring_read_ptr += size;
    if (st->ring_read_ptr >= st->ring_buf_end) {
        st->ring_read_ptr -= st->ring_buf_size;
    }
}

/* 0x06064EF8 */
void cpk_snd_start(CpkHn hn)
{
    Uint32 imask;
    AdxStream *pcm;
    Sint32 i;

    imask = cpk_get_imask();
    cpk_set_imask(15);

    pcm = cpk_pcm_get_handle(hn);
    while (adxs_is_ready(pcm) == 0) {
        adxs_exec_server();
        for (i = 0; i < 100000; i++) {
        }
    }
    adxs_toggle_pause(pcm);

    cpk_set_imask(imask);
}

/* 0x06064F78 */
void cpk_snd_stop(CpkHn hn)
{
    Uint32 imask;
    AdxStream *pcm;

    imask = cpk_get_imask();
    cpk_set_imask(15);

    pcm = cpk_pcm_get_handle(hn);
    adxs_stop(pcm);

    cpk_set_imask(imask);
}

/* 0x06064FC4 */
void cpk_snd_notify_write(CpkHn hn, Sint32 size)
{
    AdxStream *pcm;

    pcm = cpk_pcm_get_handle(hn);
    adxs_advance_write(pcm, size);
}

/* 0x06064FEC */
void cpk_snd_get_write_buf(CpkHn hn, Uint8 **buf_l, Uint8 **buf_r,
                           Sint32 *size_one, Sint32 *size_total)
{
    AdxStream *pcm;

    pcm = cpk_pcm_get_handle(hn);
    *size_total = adxs_write_space(pcm);
    *buf_l = (Uint8 *)adxs_write_ptr(pcm, size_one);
    *buf_r = NULL;
}

/* 0x06065040 */
void cpk_snd_dma_task(CpkHn hn)
{
    CpkStatus *st;
    Sint32 mode;
    Uint32 res;
    Sint32 idx;

    st = &(*hn)->status;
    mode = st->key_out_range;
    if (mode == 0) {
        return;
    }
    if (st->dma_busy == 0) {
        return;
    }

    if (mode == 1) {
        res = DMA_CpuResult();
        switch (res) {
        case DMA_CPU_BUSY:
            return;
        case DMA_CPU_END:
            break;
        case DMA_CPU_FAIL:
            CPK_ERR_SetCode(0x0802L);
            break;
        }
    } else {
        if (cpk_dsp_is_idle() == 0) {
            return;
        }
    }

    if (st->dma_idx == 0) {
        cpk_snd_notify_write(hn, st->dma_pending_write);
        cpk_snd_notify_read_ring(hn, st->dma_pending_read);
        st->dma_pending_write = 0;
        st->dma_pending_read = 0;
        st->dma_busy = 0;
        if (st->key_out_range == 1) {
            g_cpk_vbl_flag = 0;
        } else {
            g_cpk_scu_dma_busy = 0;
        }
    } else {
        idx = --st->dma_idx;
        if (st->key_out_range == 1) {
            DMA_CpuMemCopy4(st->dma_ent[idx].dst, st->dma_ent[idx].src,
                         (Uint32)st->dma_ent[idx].size);
        } else {
            if (g_cpk_scu_dma_val == 0) {
                g_cpk_scu_dma_val = 1;
                cpk_dsp_load_copy_program();
            }
            idx = st->dma_idx;
            cpk_dsp_start_copy(st->dma_ent[idx].dst, st->dma_ent[idx].src,
                         st->dma_ent[idx].size);
        }
    }
}

/* 0x06065194 */
void cpk_snd_noop(void)
{
}

/* 0x060651A0 */
Sint32 cpk_snd_copy_pcm(CpkHn hn)
{
    Uint8 *buf_l;
    Uint8 *buf_r;
    Sint32 size_one;
    Sint32 size_total;
    CpkPara *para;
    CpkHeader *hdr;
    AdxStream *pcm;
    CpkWork *work;
    CpkStatus *st;
    Sint32 file_pos;
    Uint8 *src;
    Sint32 sample_size;
    Sint32 copy_size;
    Sint32 tail_size;
    Sint32 idx;

    work = *hn;
    para = &work->para;
    st = &work->status;
    hdr = work->hdr;
    pcm = cpk_pcm_get_handle(hn);

    file_pos = (Sint32)(st->header_size + hdr->sample_info[st->play_err].offset);
    if ((Uint32)file_pos < (Uint32)st->ring_buf_size) {
        src = st->ring_buf_start + (file_pos - st->ring_hdr_aligned);
    } else {
        src = st->ring_buf_start
            + ((file_pos - st->ring_hdr_aligned >= 0)
               ? (Sint32)((Uint32)(file_pos - st->ring_hdr_aligned) % (Uint32)st->ring_buf_size)
               : -(Sint32)((Uint32)(st->ring_hdr_aligned - file_pos) % (Uint32)st->ring_buf_size));
    }

    sample_size = (Sint32)hdr->sample_info[st->play_err].size;
    if (sample_size == 0) {
        return 0;
    }
    if ((Uint32)(file_pos + sample_size) > (Uint32)st->ring_write_total) {
        st->err_cnt[4]++;
        return -1;
    }

    if ((st->key_out_range == 1 && g_cpk_vbl_flag != 0)
        || (st->key_out_range == 3 && g_cpk_scu_dma_busy != 0)) {
        st->err_cnt[3]++;
        return -1;
    }

    copy_size = sample_size;
    cpk_snd_get_write_buf(hn, &buf_l, &buf_r, &size_one, &size_total);
    if ((Uint32)size_total < (Uint32)sample_size) {
        st->err_cnt[3]++;
        return -1;
    }

    cpk_mng_wrap_copy(hn, src, sample_size);
    if ((Uint32)sample_size <= (Uint32)size_one) {
        st->dma_idx = 0;
        st->dma_ent[0].dst = (Uint8 *)buf_l;
        st->dma_ent[0].src = src;
        st->dma_ent[0].size = sample_size >> 2;
    } else {
        st->dma_idx = 1;
        st->dma_ent[1].dst = (Uint8 *)buf_l;
        st->dma_ent[1].src = src;
        st->dma_ent[1].size = (Sint32)((Uint32)size_one >> 2);
        tail_size = sample_size - size_one;
        src += size_one;
        buf_l = (Uint8 *)adxs_ring_buffer(pcm);
        st->dma_ent[0].dst = (Uint8 *)buf_l;
        st->dma_ent[0].src = src;
        st->dma_ent[0].size = tail_size >> 2;
    }

    if (st->key_out_range == 1) {
        st->dma_pending_write = copy_size;
        st->dma_pending_read = sample_size;
        st->dma_busy = 1;
        g_cpk_vbl_flag = 1;
        idx = st->dma_idx;
        DMA_CpuMemCopy4(st->dma_ent[idx].dst, st->dma_ent[idx].src,
                     (Uint32)st->dma_ent[idx].size);
        return 0;
    } else if (st->key_out_range == 3) {
        st->dma_pending_write = copy_size;
        st->dma_pending_read = sample_size;
        st->dma_busy = 1;
        g_cpk_scu_dma_busy = 1;
        if (g_cpk_scu_dma_val == 0) {
            g_cpk_scu_dma_val = 1;
            cpk_dsp_load_copy_program();
        }
        idx = st->dma_idx;
        cpk_dsp_start_copy(st->dma_ent[idx].dst, st->dma_ent[idx].src,
                     st->dma_ent[idx].size);
        return 0;
    } else {
        for (;;) {
            idx = st->dma_idx;
            cpk_copy_ring_words(st->dma_ent[idx].dst, st->dma_ent[idx].src,
                         st->dma_ent[idx].size);
            cpk_mng_mirror_dma_sample(st, para, hdr);
            if (st->dma_idx == 0) {
                break;
            }
            st->dma_idx--;
        }
        cpk_snd_notify_write(hn, copy_size);
        cpk_snd_notify_read_ring(hn, sample_size);
        return 0;
    }
}
