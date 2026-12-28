/*
 * Sega Saturn Cinepak 1.20 — Core Movie Manager, Ring Buffer & Playback Engine
 * Address range: 0x0606326C .. 0x06064E7C (53 routines)
 */

#include "saturn/types.h"
#include "saturn/sh2.h"
#include "saturn/vdp2.h"
#include "saturn/cpk.h"

volatile Sint32 g_cpk_vbl_cnt __attribute__((section(".cbss"))) = 0;
CpkPcmEntry g_cpk_pcm_entries[1] __attribute__((section(".b0"))) = { 0 };
CpkErrFunc g_cpk_err_func __attribute__((section(".b0"))) = 0;
Uint32 g_cpk_init_flag __attribute__((section(".b0"))) = 0;
volatile Sint32 g_cpk_cpu_mode __attribute__((section(".b0"))) = 0;
volatile Uint32 g_cpk_handle_mask __attribute__((section(".b0"))) = 0;
CpkHn g_cpk_next_handle __attribute__((section(".b0"))) = 0;
volatile Sint32 g_cpk_scu_dma_busy __attribute__((section(".b0"))) = 0;
volatile Sint32 g_cpk_scu_dma_val __attribute__((section(".b0"))) = 0;
volatile Sint32 g_cpk_vbl_flag __attribute__((section(".b0"))) = 0;
CpkWorkPtr g_cpk_handle_tbl[32] __attribute__((section(".b0"))) = { 0 };
char g_cpk_version_str[32] __attribute__((section(".b0"))) = { 0 };
CpkErrCode g_cpk_err_code __attribute__((section(".b0"))) = 0;
Sint32 g_cpk_scu_dma_alloc __attribute__((section(".b0"))) = 0;
void *g_cpk_err_obj __attribute__((section(".b0"))) = 0;
volatile Sint32 g_cpk_lib_flag __attribute__((section(".b0"))) = 0;
CpkDbgSys g_cpk_dbg_sys __attribute__((section(".b0"))) = { 0 };
volatile Uint8 *g_cpk_slv_smpc_cmd __attribute__((section(".b0"))) = 0;
void (*g_cpk_slv_func)(void) __attribute__((section(".b0"))) = 0;
volatile Uint8 *g_cpk_slv_smpc_sf __attribute__((section(".b0"))) = 0;
volatile Uint8 *g_cpk_slv_smpc_oreg __attribute__((section(".b0"))) = 0;
Sint32 g_cpk_slv_flag_34 __attribute__((section(".b0"))) = 0;
Sint32 g_cpk_slv_flag_38 __attribute__((section(".b0"))) = 0;
Uint32 g_cpk_slv_vbr __attribute__((section(".b0"))) = 0;

/* 0x0606326C */
void cpk_mng_set_cpu(CpkCpu cpu)
{
    g_cpk_cpu_mode = (Sint32)cpu;
    if (g_cpk_cpu_mode == CPK_CPU_DUAL) {
        cpk_start_slave();
    }
}

/* 0x06063294 */
void cpk_mng_init_stub(void)
{
}

/* 0x060632A0 */
void cpk_mng_set_tr_mode(CpkHn hn, Sint32 mode)
{
    CpkWork *work;
    CpkStatus *st;

    work = *hn;
    st = &work->status;
    st->key_out_range = mode;
}

/* 0x060632D0 */
void cpk_mng_init(void)
{
    Sint32 i;

    cpk_debug_init();
    cpk_init_frt();
    cpk_init_clamp_tables();
    cpk_mng_init_stub();
    CPK_ERR_Init();

    g_cpk_cpu_mode = CPK_CPU_MAIN;
    g_cpk_handle_mask = 0;
    g_cpk_vbl_cnt = 0;
    g_cpk_next_handle = NULL;
    g_cpk_vbl_flag = 0;
    g_cpk_scu_dma_busy = 0;
    g_cpk_scu_dma_val = 0;
    g_cpk_scu_dma_alloc = 0;

    strncpy(g_cpk_version_str, "CPK Version 1.20 1995-10-05", 32);
    for (i = 0; i < CPK_HANDLE_MAX; i++) {
        g_cpk_handle_tbl[i] = (CpkWorkPtr)((i << 24) | (i << 16) | (i << 8) | i);
    }
    g_cpk_init_flag = CPK_INIT_MAGIC;
}

/* 0x060633A4 */
void cpk_mng_finish(void)
{
    Uint32 i;

    for (i = 0; i < CPK_HANDLE_MAX; i++) {
        if ((g_cpk_handle_mask & g_cpk_bit_tbl[i]) != 0) {
            cpk_mng_destroy(&g_cpk_handle_tbl[i]);
        }
    }
    g_cpk_handle_mask = 0;
    g_cpk_init_flag = (Uint32)-1;
}

/* 0x0606340C */
void cpk_mng_vbl_update(void)
{
    Uint32 i;
    CpkHn hn;
    CpkStatus *st;

    for (i = 0; i < CPK_HANDLE_MAX; i++) {
        hn = cpk_mng_handle_at((Sint32)i);
        if (hn != NULL) {
            st = &(*hn)->status;
            if (st->play_speed == 0) {
                st->vbl_cnt++;
            } else {
                st->vbl_frac += st->play_speed;
                while (st->vbl_frac > 1024) {
                    st->vbl_cnt++;
                    st->vbl_frac -= 1024;
                }
            }
        }
    }
}

/* 0x06063484 */
void cpk_mng_vbl_in(void)
{
    Uint32 imask;

    imask = cpk_get_imask();
    cpk_set_imask(15);
    if (g_cpk_init_flag == CPK_INIT_MAGIC) {
        g_cpk_vbl_cnt++;
        cpk_mng_vbl_update();
        cpk_read_frt();
        cpk_snd_vbl_stub();
    }
    cpk_set_imask(imask);
}

/* 0x060634FC */
CpkHn cpk_mng_create(CpkWork *buffer, Uint32 work_size, CpkPara *para)
{
    CpkStatus *st;
    CpkWork *work;
    Uint32 i;

    work = buffer;
    st = &work->status;
    if (g_cpk_init_flag != CPK_INIT_MAGIC) {
        CPK_ERR_SetCode(CPK_ERR_NO_INIT);
        return NULL;
    }
    for (i = 0; i < CPK_HANDLE_MAX; i++) {
        if (!(g_cpk_handle_mask & g_cpk_bit_tbl[i]))
            break;
    }
    if (i == CPK_HANDLE_MAX) {
        CPK_ERR_SetCode(CPK_ERR_OUT_OF_HANDLE);
        return NULL;
    }

    work->para = *para;
    work->hdr = (CpkHeader *)para->buf_addr;
    work->tag_work = CPK_TAG_WORK;
    st->tag_stat = CPK_TAG_STAT;
    st->tag_ring = CPK_TAG_RING;
    st->tag_audi = CPK_TAG_AUDI;
    st->tag_next = CPK_TAG_NEXT;
    st->tag_cppc = CPK_TAG_CPPC;
    st->tag_time = CPK_TAG_TIME;
    st->tag_err = CPK_TAG_ERR;

    st->play_status = CPK_STAT_PLAY_STOP;
    st->ring_write_total = 0;
    st->ring_read_total = 0;
    st->ring_write_ptr = para->buf_addr;
    st->ring_read_ptr = para->buf_addr;
    /* Reserve 22 sectors plus the partial sector for wrapping. */
    st->ring_spare_size = (para->buf_size & 0x7ff) + 0xb000;
    if ((Uint32)para->buf_size <= st->ring_spare_size + 2048U) {
        CPK_ERR_SetCode(CPK_ERR_TOO_SMALL_BUF);
        return NULL;
    }
    st->ring_buf_size = para->buf_size - st->ring_spare_size;
    st->ring_buf_start = para->buf_addr;
    st->ring_buf_end = st->ring_buf_start + st->ring_buf_size;

    st->disp_flag = 0;
    st->play_err = 0;
    st->cnt_frame = 0;
    st->err_cnt[0] = 0;
    st->err_cnt[1] = 0;
    st->err_cnt[2] = 0;
    st->err_cnt[3] = 0;
    st->err_cnt[4] = 0;
    st->max_delay = 0;
    st->max_delay_frame = 0;
    st->disp_frame_flag = 0;
    st->next_disp_flag = 0;
    st->dec_flag = 0;
    st->color_depth = 0;
    st->pause_req = 0;
    st->play_mode = 0;
    st->disp_time = 0;
    st->key_out_range = 1;
    st->dma_busy = 0;
    st->pcm_cmd_blk_no = 21;
    st->audio_end_idx = 0;
    st->pcm_stream_no = 8;
    st->pcm_write_ptr = para->pcm_addr;
    st->cnt_4ksample = 0;
    st->silence_written = 0;
    st->cnt_write_sample = 0;
    st->cnt_start_sample = 0;
    st->cnt_pause_sample = 0;
    st->audio_handed_off = 0;
    st->wait_change = 0;
    st->no_frame_skip = 0;
    st->next_hn = NULL;
    st->vbl_cnt = 0;
    st->vbl_frac = 0;
    st->play_speed = 0;
    st->play_speed_flag = 1;

    g_cpk_handle_mask |= g_cpk_bit_tbl[i];
    g_cpk_handle_tbl[i] = work;
    return &g_cpk_handle_tbl[i];
}

/* 0x06063768 */
void cpk_mng_destroy(CpkHn hn)
{
    Sint32 idx;

    idx = hn - g_cpk_handle_tbl;
    if (g_cpk_init_flag != CPK_INIT_MAGIC) {
        CPK_ERR_SetCode(CPK_ERR_NO_INIT);
        return;
    }
    if ((g_cpk_handle_mask & g_cpk_bit_tbl[idx]) == 0) {
        CPK_ERR_SetCode(CPK_ERR_INVALID_HN);
        return;
    }
    cpk_mng_stop(hn);
    g_cpk_handle_mask &= ~g_cpk_bit_tbl[idx];
    if (g_cpk_handle_mask == 0) {
        g_cpk_vbl_cnt = 0;
    }
}

/* 0x060637FC */
void cpk_mng_get_write_buf(CpkHn hn, Uint8 **buf, Sint32 *free_size, Sint32 *total_size)
{
    CpkStatus *st;
    Sint32 remain;

    st = &(*hn)->status;
    if (st->ring_write_ptr >= st->ring_buf_end && st->play_status > CPK_STAT_PLAY_HEADER) {
        st->ring_write_ptr -= st->ring_buf_size;
    }

    remain = st->ring_buf_size + st->ring_read_total - st->ring_write_total;
    *total_size = remain;
    if (remain <= 0) {
        *free_size = 0;
        *buf = NULL;
        return;
    }

    if (st->ring_write_ptr >= st->ring_read_ptr) {
        *free_size = st->ring_buf_end - st->ring_write_ptr;
    } else {
        *free_size = remain;
    }
    *buf = st->ring_write_ptr;
}

/* 0x06063874 */
void cpk_mng_notify_write(CpkHn hn, Sint32 write_size)
{
    CpkStatus *st;

    st = &(*hn)->status;
    st->ring_write_total += write_size;
    st->ring_write_ptr += write_size;
    if (st->ring_write_ptr >= st->ring_buf_end && st->play_status > CPK_STAT_PLAY_HEADER) {
        st->ring_write_ptr -= st->ring_buf_size;
    }
    if (g_cpk_dbg_sys.mode != 0) {
        cpk_debug_log_word(CPK_DBG_TAG_RWRI);
        cpk_debug_log_word((((Uint32)write_size >> 11) << 16) | ((Uint32)g_cpk_vbl_cnt & 0xFFFFUL));
        cpk_debug_log_word((Uint32)hn);
        cpk_debug_log_word((Uint32)(st->ring_write_total - st->ring_read_total));
    }
}

/* 0x06063910 */
void cpk_mng_wrap_copy(CpkHn hn, Uint8 *ptr, Sint32 size)
{
    CpkStatus *st;

    st = &(*hn)->status;
    if (ptr + size > st->ring_buf_end) {
        cpk_copy_ring_words(st->ring_buf_end, st->ring_buf_start,
                     (Sint32)((Uint32)((ptr + size) - st->ring_buf_end + 3) >> 2));
    }
}

/* 0x06063944 */
void cpk_mng_notify_read(CpkHn hn, Sint32 size)
{
    CpkStatus *st;

    st = &(*hn)->status;
    st->ring_read_total += size;
    st->ring_read_ptr += size;
    if (st->ring_read_ptr >= st->ring_buf_end) {
        st->ring_read_ptr -= st->ring_buf_size;
    }
    if (g_cpk_dbg_sys.mode != 0) {
        cpk_debug_log_word(CPK_DBG_TAG_RREA);
        cpk_debug_log_word(((Uint32)size << 16) | ((Uint32)g_cpk_vbl_cnt & 0xFFFFUL));
        cpk_debug_log_word((Uint32)hn);
        cpk_debug_log_word((Uint32)(st->ring_write_total - st->ring_read_total));
    }
}

/* 0x060639D4 */
void cpk_mng_consume_ring(CpkHn hn, Sint32 size)
{
    CpkStatus *st;

    st = &(*hn)->status;
    if (st->dma_busy == 0) {
        cpk_mng_notify_read(hn, size);
    } else {
        st->dma_pending_read += size;
    }
}

/* 0x06063A08 */
Sint32 cpk_mng_get_stock_size(CpkHn hn)
{
    CpkStatus *st;

    st = &(*hn)->status;
    return st->ring_write_total - st->ring_read_total;
}

/* 0x06063A20 */
Sint32 cpk_mng_get_stock_time(CpkHn hn)
{
    CpkStatus *st;
    Sint32 t;

    st = &(*hn)->status;
    t = cpk_bytes_to_time(hn, st->ring_write_total);
    return t - CPK_GetTime(hn);
}

/* 0x06063A58 */
CpkPara *cpk_mng_get_para(CpkHn hn)
{
    return &(*hn)->para;
}

/* 0x06063A64 */
CpkStatus *cpk_mng_get_status(CpkHn hn)
{
    return &(*hn)->status;
}

/* 0x06063A70 */
CpkHeader *cpk_mng_get_header(CpkHn hn)
{
    return (*hn)->hdr;
}

void cpk_mng_start_header(CpkHn hn)
{
    (*hn)->status.play_status = CPK_STAT_PLAY_HEADER;
}

/* Mirror the first sample at the channel boundary when DMA wraps. */
void cpk_mng_mirror_dma_sample(CpkStatus *st, CpkPara *para, CpkHeader *hdr)
{
    Uint8 *dst, *end;

    dst = st->dma_ent[st->dma_idx].dst;
    if (dst == para->pcm_addr || dst == st->pcm_buf_r_addr) {
        end = dst + st->pcm_buf_byte_size;
        if (hdr->audio_bits == 16)
            *(SaturnUint16Alias *)(end - 2) = *(SaturnUint16Alias *)dst;
        else
            end[-1] = *dst;
    }
}

/* 0x06063AE8 */
Sint32 cpk_mng_alloc_scu_dma(void)
{
    Sint32 busy;
    Sint32 ret;

    busy = g_cpk_scu_dma_busy;
    if (busy != 0) {
        ret = -1;
    } else {
        g_cpk_scu_dma_busy = 1;
        g_cpk_scu_dma_val = busy;
        g_cpk_scu_dma_alloc = 1;
        ret = 0;
    }
    return ret;
}

/* 0x06063B18 */
void cpk_mng_free_scu_dma(void)
{
    Sint32 alloc;

    alloc = g_cpk_scu_dma_alloc;
    if (alloc == 1) {
        g_cpk_scu_dma_alloc = 0;
        g_cpk_scu_dma_busy = 0;
    }
}

/* 0x06063B3C */
void cpk_mng_wait_dma(CpkHn hn)
{
    CpkStatus *st;

    st = &(*hn)->status;
    while (st->dma_busy != 0) {
        cpk_snd_dma_task(hn);
    }
}

/* 0x06063B80 */
void cpk_mng_stop(CpkHn hn)
{
    CpkStatus *st;

    st = &(*hn)->status;
    cpk_mng_wait_dma(hn);
    if (st->play_status == CPK_STAT_PLAY_TIME) {
        cpk_snd_stop(hn);
    }
    st->play_status = CPK_STAT_PLAY_END;
}

/* 0x06063BBC */
void cpk_mng_pause_on(CpkHn hn)
{
    CpkWork *work;
    CpkPara *para;
    CpkStatus *st;
    CpkHeader *hdr;
    Sint32 samples, remaining, size;

    work = *hn;
    para = &work->para;
    st = &work->status;
    hdr = work->hdr;
    cpk_mng_wait_dma(hn);
    st->vbl_pause = st->vbl_cnt;
    if (st->pcm_play_flag) {
        cpk_snd_stop(hn);
        st->cnt_pause_sample += cpk_elapsed_samples(hn);
        samples = st->cnt_write_sample - st->cnt_pause_sample;
        /* Back up by the buffered samples, wrapping within one channel. */
        remaining = st->pcm_write_ptr - (hdr->audio_bits == 8 ? samples : samples * 2) - para->pcm_addr;
        remaining += st->pcm_buf_byte_size * 256;
        remaining = (Uint32)remaining % (Uint32)st->pcm_buf_byte_size;
        size = st->ring_spare_size & ~3;
        if (hdr->audio_ch == CPK_AUDIO_CHANNEL_MONO) {
            cpk_snd_pause_stub(st->ring_buf_end, size, para->pcm_addr, st->pcm_buf_byte_size, remaining);
        } else {
            cpk_snd_pause_stub(st->ring_buf_end, size, para->pcm_addr, st->pcm_buf_byte_size, remaining);
            cpk_snd_pause_stub(st->ring_buf_end, size, st->pcm_buf_r_addr, st->pcm_buf_byte_size, remaining);
        }
        st->pcm_write_ptr -= (remaining >> 1) * 2;
        if (st->pcm_write_ptr < para->pcm_addr)
            st->pcm_write_ptr += ((Uint32)st->pcm_buf_byte_size >> 1) * 2;
    }
    st->play_status = CPK_STAT_PLAY_PAUSE;
}

/* 0x06063D00 */
void cpk_mng_pause_off(CpkHn hn)
{
    CpkStatus *st;
    Uint32 imask;

    st = &(*hn)->status;
    imask = cpk_get_imask();
    cpk_set_imask(15);

    st->frt_clk_scale = (VDP2_TVSTAT_REG & 1)
        ? ((SYS_GETSYSCK_VAL == 0) ? 814 : 868)
        : ((SYS_GETSYSCK_VAL == 0) ? 820 : 874);

    cpk_snd_start(hn);
    cpk_reset_timer(hn);
    st->play_status = CPK_STAT_PLAY_TIME;
    st->cnt_4ksample = 0;
    st->vbl_resume = st->vbl_cnt;
    st->vbl_start += st->vbl_resume - st->vbl_pause;

    cpk_set_imask(imask);
}

/* 0x06063DC4 */
Bool cpk_mng_pause(CpkHn hn, CpkPauseCmd cmd)
{
    CpkWork *work;
    CpkStatus *st;

    work = *hn;
    st = &work->status;

    if (st->audio_handed_off != 0) {
        return FALSE;
    }
    if (work->status.wait_change != 0) {
        return FALSE;
    }

    switch (st->play_status) {
    case CPK_STAT_PLAY_TIME:
        if (cmd == CPK_PAUSE_ON_AT_ONCE) {
            cpk_mng_pause_on(hn);
            return TRUE;
        }
        if (cmd == CPK_PAUSE_ON_KEYFRAME) {
            st->pause_req = 2;
            return TRUE;
        }
        break;
    case CPK_STAT_PLAY_PAUSE:
        if (cmd == CPK_PAUSE_OFF) {
            cpk_mng_pause_off(hn);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

/* 0x06063E30 */
Sint32 cpk_mng_prepare_playback(CpkHn hn)
{
    CpkWork *work;
    CpkPara *para;
    CpkStatus *st;
    CpkHeader *hdr;
    Uint32 i;
    Sint32 max_size, size, ring_overhead;

    work = *hn;
    para = &work->para;
    st = &work->status;
    hdr = work->hdr;
    if ((Uint32)st->ring_write_total < 8)
        return -1;
    if (*(SaturnUint32Alias *)para->buf_addr != CPK_TAG_FILM) {
        CPK_ERR_SetCode(CPK_ERR_NOT_FILM);
        return -1;
    }

    st->header_size = hdr->header_size;
    if (st->header_size > (Uint32)st->ring_buf_size) {
        CPK_ERR_SetCode(CPK_ERR_TOO_SMALL_RBUF);
        return -1;
    }
    if ((Uint32)st->ring_write_total < st->header_size)
        return -1;
    st->ring_hdr_aligned = (st->header_size + 0x7ff) & ~0x7ff;

    if (hdr->sample_rate == 0)
        st->pcm_play_flag = CPK_PCM_PLAY_DISABLED;
    else
        st->pcm_play_flag = para->pcm_enable;
    st->no_video = hdr->video_codec == 0;
    st->no_audio = st->pcm_play_flag == CPK_PCM_PLAY_DISABLED;
    st->audio_end_idx = 0;

    /* Raw video bypasses the wrap area; only audio needs to fit there. */
    if (hdr->video_codec == CPK_TAG_RAW) {
        max_size = 0;
        for (i = 1; i < hdr->sample_num; i++) {
            if (hdr->sample_info[i].time == -1) {
                st->audio_end_idx = i;
                size = hdr->sample_info[i].size;
                if (max_size < size)
                    max_size = size;
            }
        }
    } else {
        max_size = 0;
        for (i = 1; i < hdr->sample_num; i++) {
            if (hdr->sample_info[i].time == -1)
                st->audio_end_idx = i;
            size = hdr->sample_info[i].size;
            if (max_size < size)
                max_size = size;
        }
    }
    if (st->no_audio)
        st->audio_end_idx = 0x7fffffff;

    if ((Uint32)st->ring_spare_size < (Uint32)max_size) {
        CPK_ERR_SetCode(CPK_ERR_TOO_SMALL_FLBUF);
        return -1;
    }
    st->ring_spare_size -= (st->ring_spare_size - max_size) & ~0x7ff;
    ring_overhead = st->ring_hdr_aligned + st->ring_spare_size;
    size = hdr->sample_info[0].size;
    if (size < max_size)
        size = max_size;
    if ((Uint32)para->buf_size < (Uint32)(ring_overhead + size)) {
        CPK_ERR_SetCode(CPK_ERR_TOO_SMALL_RBUF);
        return -1;
    }
    st->ring_buf_size = para->buf_size - ring_overhead;
    st->ring_buf_start = para->buf_addr + st->ring_hdr_aligned;
    st->ring_buf_end = st->ring_buf_start + st->ring_buf_size;

    if (!st->color_depth)
        st->color_depth = hdr->color_depth;
    st->audio_freq = hdr->sample_rate >> 16;
    if (st->pcm_play_flag) {
        if ((Uint32)para->pcm_size < (Uint32)st->audio_freq * 750 / 1000) {
            CPK_ERR_SetCode(CPK_ERR_TOO_SMALL_PBUF);
            return -1;
        }
        if ((para->pcm_size & 0xfff) || ((Uint32)para->pcm_size >> 12) - 2 > 14) {
            CPK_ERR_SetCode(CPK_ERR_ILL_PBUF_SIZE);
            return -1;
        }
    }
    st->pcm_buf_byte_size = hdr->audio_bits == 8 ? para->pcm_size : para->pcm_size * 2;
    st->pcm_buf_r_addr = para->pcm_addr + (((Uint32)st->pcm_buf_byte_size >> 1) * 2);

    st->ring_read_total += st->header_size;
    st->ring_read_ptr += st->header_size;
    st->play_status = CPK_STAT_PLAY_START;
    return 0;
}

/* 0x0606407C */
void cpk_mng_start_play_time(CpkHn hn)
{
    CpkWork *work;
    Sint32 *written;
    CpkStatus *st;
    CpkHeader *hdr;
    Uint32 total_size, tr_size, imask;

    work = *hn;
    st = &work->status;
    hdr = work->hdr;

    /* A short movie can start as soon as its last sample is buffered. */
    written = &st->ring_write_total;
    total_size = hdr->header_size
               + hdr->sample_info[hdr->sample_num - 1].offset
               + hdr->sample_info[hdr->sample_num - 1].size;
    tr_size = (Uint32)work->para.start_tr_size;
    if ((Uint32)*written < (tr_size > total_size ? total_size : tr_size))
        return;

    imask = cpk_get_imask();
    cpk_set_imask(15);

    st->frt_clk_scale = (VDP2_TVSTAT_REG & 1)
        ? ((SYS_GETSYSCK_VAL == 0) ? 814 : 868)
        : ((SYS_GETSYSCK_VAL == 0) ? 820 : 874);

    cpk_snd_start(hn);
    cpk_reset_timer(hn);
    st->play_status = CPK_STAT_PLAY_TIME;
    st->cnt_4ksample = 0;
    st->vbl_start = st->vbl_resume = st->vbl_cnt;
    cpk_set_imask(imask);
}

/* 0x06064168 */
void cpk_mng_set_play_mode(CpkHn hn, Sint32 mode)
{
    CpkStatus *st;

    st = &(*hn)->status;
    if (mode == 1) {
        st->play_mode = 1;
    } else {
        st->play_mode = 0;
    }
}

/* 0x06064184 */
void cpk_mng_set_color_depth(CpkHn hn, Sint32 depth)
{
    CpkStatus *st;

    st = &(*hn)->status;
    st->color_depth = depth;
}

/* 0x06064194 */
void cpk_mng_set_pan(CpkHn hn, Sint32 pan)
{
    CpkWork *work;

    work = *hn;
    work->para.pcm_pan = pan;
    if (work->status.play_status == CPK_STAT_PLAY_TIME) {
        cpk_snd_param_stub(hn, -1, -1);
    }
}

/* 0x060641B8 */
void cpk_mng_set_volume(CpkHn hn, Sint32 vol)
{
    CpkWork *work;

    work = *hn;
    work->para.pcm_vol = vol;
    if (work->status.play_status == CPK_STAT_PLAY_TIME) {
        cpk_snd_param_stub(hn, -1, -1);
    }
}

/* 0x060641DC */
void cpk_mng_set_speed(CpkHn hn, Sint32 speed, Sint32 mode)
{
    CpkStatus *st;

    st = &(*hn)->status;
    st->play_speed = speed;
    st->play_speed_flag = mode;
    if (st->play_status == CPK_STAT_PLAY_TIME) {
        cpk_snd_param_stub(hn, -1, -1);
    }
}

/* 0x0606420C */
void cpk_mng_set_pcm_cmd_blk_no(CpkHn hn, Sint32 blk_no)
{
    (*hn)->status.pcm_cmd_blk_no = blk_no;
}

/* 0x0606421C */
void cpk_mng_set_pcm_stream_no(CpkHn hn, Sint32 stm_no)
{
    CpkStatus *st;

    st = &(*hn)->status;
    st->pcm_stream_no = stm_no;
}

/* 0x0606422C */
void cpk_mng_set_key_out_range(CpkHn hn, Sint32 range)
{
    (*hn)->status.no_frame_skip = range;
}

/* 0x0606423C */
void cpk_mng_set_start_tr_size(CpkHn hn, Sint32 size)
{
    (*hn)->para.start_tr_size = size;
}

/* 0x06064248 */
Bool cpk_mng_check_change_para(CpkHn hn1, CpkHn hn2)
{
    CpkWork *w1;
    CpkWork *w2;
    CpkPara *p1;
    CpkPara *p2;
    CpkStatus *current_status;
    CpkStatus *next_status;
    CpkHeader *h1;
    CpkHeader *h2;

    w1 = *hn1;
    p1 = &w1->para;
    current_status = &w1->status;
    h1 = w1->hdr;

    w2 = *hn2;
    p2 = &w2->para;
    next_status = &w2->status;
    h2 = w2->hdr;

    if (current_status->pcm_play_flag == CPK_PCM_PLAY_DISABLED ||
        next_status->pcm_play_flag == CPK_PCM_PLAY_DISABLED) {
        return FALSE;
    }

    if (p1->pcm_level != p2->pcm_level
        || p1->pcm_addr != p2->pcm_addr
        || p1->pcm_size != p2->pcm_size
        || (((*(SaturnUint32Alias *)&h1->color_depth) & 0x00FFFF00UL)
            != ((*(SaturnUint32Alias *)&h2->color_depth) & 0x00FFFF00UL))
        || current_status->audio_freq != next_status->audio_freq) {
        CPK_ERR_SetCode(CPK_ERR_CHANGE_PCM_PARA);
        return FALSE;
    }

    if (h1->time_scale != h2->time_scale) {
        CPK_ERR_SetCode(CPK_ERR_CHANGE_TIME_SC);
        return FALSE;
    }
    return TRUE;
}

/* 0x060642E4 */
Sint32 cpk_mng_change_movie(CpkHn hn1, CpkHn hn2)
{
    CpkPara *p1;
    CpkPara *p2;
    CpkStatus *current_status;
    CpkStatus *next_status;

    p1 = &(*hn1)->para;
    current_status = &(*hn1)->status;
    p2 = &(*hn2)->para;
    next_status = &(*hn2)->status;

    if (cpk_mng_prepare_playback(hn2) != 0) {
        return -1;
    }
    if (!cpk_mng_check_change_para(hn1, hn2)) {
        return -2;
    }

    p2->pcm_pan = p1->pcm_pan;
    p2->pcm_vol = p1->pcm_vol;
    next_status->pcm_write_ptr = current_status->pcm_write_ptr;
    next_status->cnt_write_sample = current_status->cnt_write_sample;
    next_status->cnt_pause_sample = current_status->cnt_pause_sample;
    next_status->cnt_start_sample = next_status->cnt_write_sample;

    next_status->vbl_cnt = current_status->vbl_cnt;
    next_status->vbl_frac = current_status->vbl_frac;
    next_status->vbl_start = current_status->vbl_cnt;
    next_status->vbl_resume = current_status->vbl_resume;

    next_status->cnt_4ksample = current_status->cnt_4ksample;
    next_status->frt_start = current_status->frt_start;
    next_status->frt_clk_scale = current_status->frt_clk_scale;
    next_status->play_speed = current_status->play_speed;
    next_status->play_speed_flag = current_status->play_speed_flag;
    next_status->play_status = CPK_STAT_PLAY_TIME;
    return 0;
}

/* 0x060643F0 */
void cpk_mng_entry_next(CpkHn hn)
{
    g_cpk_next_handle = hn;
}

/* 0x06064400 */
CpkHn cpk_mng_get_next(void)
{
    return g_cpk_next_handle;
}

/* 0x06064410 */
CpkChangeStatus cpk_mng_check_change(void)
{
    CpkHn hn;
    CpkWork *work;
    CpkPara *para;
    CpkStatus *st;
    CpkHeader *hdr;
    Uint32 hdr_size;
    Uint32 req_size;
    Uint32 total_size;
    Uint32 tr_size;

    hn = g_cpk_next_handle;
    if (hn == NULL) {
        return CPK_CHANGE_NO_ENTRY;
    }

    work = *hn;
    para = &work->para;
    st = &work->status;
    hdr = work->hdr;

    if ((Uint32)st->ring_write_total < 8) {
        return CPK_CHANGE_NO_DATA;
    }
    hdr_size = hdr->header_size;
    st->header_size = hdr_size;
    if (hdr_size > (Uint32)st->ring_buf_size) {
        return CPK_CHANGE_TOO_LARGE_HEADER;
    }
    if ((Uint32)st->ring_write_total < hdr_size) {
        return CPK_CHANGE_NO_DATA;
    }

    if (hdr->sample_num > 1
        && hdr->sample_info[0].time == -1
        && hdr->sample_info[1].time != -1) {
        req_size = hdr_size + hdr->sample_info[0].size + hdr->sample_info[1].size;
    } else {
        req_size = st->header_size + hdr->sample_info[0].size;
    }
    if ((Uint32)st->ring_write_total < req_size) {
        return CPK_CHANGE_NO_DATA;
    }

    total_size = hdr->header_size
               + hdr->sample_info[hdr->sample_num - 1].offset
               + hdr->sample_info[hdr->sample_num - 1].size;
    tr_size = (Uint32)para->start_tr_size;
    if (tr_size > total_size) {
        tr_size = total_size;
    }
    if ((Uint32)st->ring_write_total < tr_size) {
        return CPK_CHANGE_NO_DATA;
    }
    return CPK_CHANGE_OK;
}

/* 0x060644C4 */
void cpk_mng_change(CpkHn hn)
{
    if (hn != NULL) {
        cpk_mng_stop(hn);
    }
    cpk_mng_start_header(g_cpk_next_handle);
    g_cpk_next_handle = NULL;
}

CpkHn cpk_mng_handle_at(Sint32 idx)
{
    if (g_cpk_handle_mask & g_cpk_bit_tbl[idx]) {
        return &g_cpk_handle_tbl[idx];
    } else {
        return NULL;
    }
}

Bool cpk_mng_is_handle_active(CpkHn hn)
{
    Sint32 idx;

    idx = hn - g_cpk_handle_tbl;
    if ((g_cpk_handle_mask & g_cpk_bit_tbl[idx]) != 0)
        return TRUE;
    return FALSE;
}

/* 0x0606455C */
void cpk_mng_disp_on(CpkStatus *st, Sint32 now_time)
{
    if ((Uint32)st->max_delay < (Uint32)(now_time - st->frame_time)) {
        st->max_delay = now_time - st->frame_time;
        st->max_delay_frame = st->cnt_frame - 1;
    }

    st->disp_time = st->frame_time + st->frame_dur;
    st->disp_frame_flag = st->next_disp_flag;
    st->disp_flag = 1;
    st->dec_flag = 0;

    if (g_cpk_dbg_sys.mode != 0) {
        cpk_debug_log_word(CPK_DBG_TAG_DON);
        cpk_debug_log_word(((Uint32)(st->cnt_frame - 1) << 16) | ((Uint32)g_cpk_vbl_cnt & 0xFFFFUL));
        cpk_debug_log_word((Uint32)(now_time - st->frame_time));
        cpk_debug_log_word((Uint32)st->disp_time);
    }
}

/* 0x060645F4 */
void cpk_mng_complete_disp(CpkHn hn)
{
    CpkStatus *st;

    st = cpk_mng_get_status(hn);
    st->disp_flag = 0;
    if (g_cpk_dbg_sys.mode != 0) {
        cpk_debug_log_word(CPK_DBG_TAG_DOFF);
        cpk_debug_log_word(((Uint32)(st->cnt_frame - 1) << 16) | ((Uint32)g_cpk_vbl_cnt & 0xFFFFUL));
        cpk_debug_log_word((Uint32)hn);
        cpk_debug_log_word((Uint32)st->disp_time);
    }
}

/* 0x0606465C */
void cpk_mng_write_silence(CpkHn hn)
{
    Uint8 *buf_l;
    Uint8 *buf_r;
    Sint32 size_one;
    Sint32 size_total;
    CpkWork *work;
    CpkPara *para;
    CpkStatus *st;
    CpkHeader *hdr;
    Sint32 sil_size;
    Sint32 tail_size;

    work = *hn;
    para = &work->para;
    st = &work->status;
    hdr = work->hdr;

    if (st->pcm_play_flag == CPK_PCM_PLAY_DISABLED) {
        return;
    }
    if (st->silence_written != 0) {
        return;
    }

    if (hdr->audio_bits == 8) {
        sil_size = (Sint32)((Uint32)st->audio_freq / (Uint32)st->pcm_stream_no);
    } else {
        sil_size = (Sint32)(((Uint32)st->audio_freq / (Uint32)st->pcm_stream_no) * 2);
    }
    sil_size &= ~3;

    cpk_snd_get_write_buf(hn, &buf_l, &buf_r, &size_one, &size_total);
    if ((Uint32)size_total < (Uint32)sil_size) {
        return;
    }

    st->silence_written = 1;
    if ((Uint32)sil_size <= (Uint32)size_one) {
        if (hdr->audio_ch == CPK_AUDIO_CHANNEL_MONO) {
            cpk_fill_u16(buf_l, 0, sil_size >> 1);
        } else {
            cpk_fill_u16(buf_r, 0, sil_size >> 1);
            cpk_fill_u16(buf_l, 0, sil_size >> 1);
        }
    } else {
        if (hdr->audio_ch == CPK_AUDIO_CHANNEL_MONO) {
            cpk_fill_u16(buf_l, 0, (Sint32)((Uint32)size_one >> 1));
        } else {
            cpk_fill_u16(buf_r, 0, (Sint32)((Uint32)size_one >> 1));
            cpk_fill_u16(buf_l, 0, (Sint32)((Uint32)size_one >> 1));
        }
        tail_size = sil_size - size_one;
        buf_l = para->pcm_addr;
        buf_r = para->pcm_addr + (((Uint32)st->pcm_buf_byte_size >> 1) * 2);
        if (hdr->audio_ch == CPK_AUDIO_CHANNEL_MONO) {
            cpk_fill_u16(buf_l, 0, tail_size >> 1);
        } else {
            cpk_fill_u16(buf_r, 0, tail_size >> 1);
            cpk_fill_u16(buf_l, 0, tail_size >> 1);
        }
    }
}

/* 0x060647B0 */
Bool cpk_mng_can_skip_frame(CpkHn hn)
{
    CpkWork *work;
    CpkStatus *st;
    CpkHeader *hdr;
    Uint32 next_idx;
    Uint32 file_pos;
    Uint32 next_size;
    Sint32 next_time;
    Sint32 is_key;

    work = *hn;
    hdr = work->hdr;
    st = &work->status;

    if (work->status.no_frame_skip != 0) {
        return FALSE;
    }

    next_idx = (Uint32)(st->play_err + 1);
    if (next_idx >= hdr->sample_num) {
        return FALSE;
    }

    file_pos = st->header_size + hdr->sample_info[next_idx].offset;
    next_size = hdr->sample_info[next_idx].size;
    next_time = hdr->sample_info[next_idx].time;
    is_key = ((next_time & 0x80000000UL) == 0);
    if (next_time == -1) {
        return FALSE;
    }
    if (is_key == 0) {
        return FALSE;
    }
    if (file_pos + next_size > (Uint32)st->ring_write_total) {
        return FALSE;
    }
    return TRUE;
}

/* 0x0606481C */
Sint32 cpk_mng_decode_video(CpkHn hn)
{
    Sint32 video_time;
    Sint32 audio_time;
    CpkHn local_hn;
    CpkWork *work;
    CpkPara *para;
    CpkStatus *st;
    CpkHeader *hdr;
    Sint32 file_pos;
    Uint8 *src;
    Sint32 frame_dur;
    Sint32 sample_size;
    Sint32 frame_time;
    Sint32 is_key;
    Uint32 total_size;
    Uint32 tr_size;
    Sint32 err;

    local_hn = hn;
    work = *local_hn;
    para = &work->para;
    st = &work->status;
    hdr = work->hdr;

    if (work->status.wait_change != 0) {
        return -1;
    }
    if (st->disp_flag == 1) {
        st->err_cnt[3]++;
        return -1;
    }
    if (st->dec_flag != 0) {
        if (st->play_status == CPK_STAT_PLAY_TIME) {
            st->err_cnt[3]++;
        }
        return -1;
    }

    /* Resolve the current sample's ring address, handling wraparound. */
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
    frame_time = hdr->sample_info[st->play_err].time;
    frame_dur = hdr->sample_info[st->play_err].duration;
    is_key = ((frame_time & 0x80000000UL) == 0);
    frame_time &= 0x7FFFFFFF;

    if ((Uint32)(file_pos + sample_size) > (Uint32)st->ring_write_total) {
        if (st->play_status == CPK_STAT_PLAY_TIME) {
            st->err_cnt[4]++;
        }
        return -1;
    }

    /* Pace decoding against video time and skip late keyframes when allowed. */
    cpk_get_play_times(local_hn, &video_time, &audio_time);
    if (st->play_mode != 0) {
        if (frame_time > video_time) {
            st->err_cnt[3]++;
            return -1;
        }
        if (frame_time == 0) {
            total_size = hdr->header_size
                       + hdr->sample_info[hdr->sample_num - 1].offset
                       + hdr->sample_info[hdr->sample_num - 1].size;
            tr_size = (Uint32)para->start_tr_size;
            if (tr_size > total_size) {
                tr_size = total_size;
            }
            if ((Uint32)st->ring_write_total < tr_size) {
                return -1;
            }
        }
    }

    if (frame_time + frame_dur < video_time && cpk_mng_can_skip_frame(local_hn)) {
        cpk_mng_consume_ring(local_hn, sample_size);
        st->err_cnt[0]++;
        st->cnt_frame++;
        st->play_err++;

        /* Resolve the current sample's ring address, handling wraparound. */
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
        frame_time = hdr->sample_info[st->play_err].time;
        frame_dur = hdr->sample_info[st->play_err].duration;
        is_key = ((frame_time & 0x80000000UL) == 0);
        frame_time &= 0x7FFFFFFF;

        if (g_cpk_dbg_sys.mode != 0) {
            cpk_debug_log_word(CPK_DBG_TAG_LOSF);
            cpk_debug_log_word(((Uint32)(st->cnt_frame - 1) << 16) | ((Uint32)g_cpk_vbl_cnt & 0xFFFFUL));
            cpk_debug_log_word((Uint32)st->err_cnt[0]);
            cpk_debug_log_word((Uint32)(st->play_err - 1));
        }
    }

    /* Decode raw or Cinepak video into the output buffer and release the ring bytes. */
    if (hdr->video_codec == CPK_TAG_RAW) {
        err = cpk_copy_raw_frame(src, para->dec_addr, para->dec_line_size,
                           hdr->color_depth, st->color_depth,
                           hdr->height, hdr->width,
                           st->ring_buf_start, st->ring_buf_end);
    } else {
        cpk_mng_wrap_copy(local_hn, src, sample_size);
        err = cpk_decode_cinepak_frame(src, para->dec_addr, para->dec_line_size,
                           hdr->color_depth, st->color_depth,
                           (Uint8 *)work + 0x1CC, 0, hdr->color_key,
                           st->pcm_cmd_blk_no);
    }

    if (err != 0) {
        CPK_ERR_SetCode(err);
    }

    st->dec_flag = 1;
    st->next_disp_flag = is_key;
    st->frame_time = frame_time;
    st->frame_dur = frame_dur;
    cpk_snd_dma_task(local_hn);
    cpk_mng_consume_ring(local_hn, sample_size);
    st->cnt_frame++;
    return 0;
}

/* 0x06064B60 */
void cpk_mng_task(CpkHn hn)
{
    Sint32 video_time;
    Sint32 audio_time;
    CpkWork *work;
    CpkStatus *st;
    CpkHeader *hdr;
    Sint32 chg;
    CpkHn next_hn;
    Sint32 need_samples;

    work = *hn;
    st = &work->status;
    hdr = work->hdr;

    if (g_cpk_dbg_sys.mode != 0) {
        cpk_debug_log_word(CPK_DBG_TAG_TASK);
        cpk_debug_log_word(((Uint32)st->play_status << 16) | ((Uint32)g_cpk_vbl_cnt & 0xFFFFUL));
        cpk_debug_log_word((Uint32)hn);
        cpk_debug_log_word((Uint32)st->err_cnt[2]);
    }

    st->err_cnt[2]++;
    cpk_snd_dma_task(hn);

    if (st->play_status < CPK_STAT_PLAY_HEADER || st->play_status > CPK_STAT_PLAY_TIME) {
        return;
    }

    /* Complete header parsing and honor any deferred pause-on-keyframe request. */
    if (st->play_status == CPK_STAT_PLAY_HEADER) {
        if (cpk_mng_prepare_playback(hn) != 0) {
            return;
        }
    }

    if (st->pause_req != 0 && st->disp_frame_flag != 0 && st->disp_flag == 0) {
        if ((Uint32)st->pause_req > 1) {
            st->pause_req--;
            return;
        }
        cpk_mng_pause_on(hn);
        st->pause_req = 0;
        return;
    }

    /* After the last audio chunk, pad silence or hand off audio to a chained movie. */
    if ((Uint32)st->play_err > (Uint32)st->audio_end_idx) {
        cpk_mng_wait_dma(hn);
        if (g_cpk_next_handle == NULL) {
            cpk_mng_write_silence(hn);
        } else {
            chg = cpk_mng_change_movie(hn, g_cpk_next_handle);
            if (chg == -2 || chg == -1) {
                cpk_mng_write_silence(hn);
            }
            if (chg != -1) {
                CpkHn nh = g_cpk_next_handle;
                CpkStatus *next_st = &(*nh)->status;

                st->next_hn = nh;
                (*nh)->status.wait_change = 1;
                g_cpk_next_handle = NULL;
                next_st->pause_req = st->pause_req;
                st->pause_req = 0;
            }
            if (chg == 0) {
                st->audio_handed_off = 1;
                st->silence_written = 1;
            }
        }
    }

    /* Drain the final frame and queued audio before transitioning to PLAY_END. */
    if ((Uint32)st->play_err >= hdr->sample_num) {
        if (st->dec_flag != 0) {
            cpk_get_play_times(hn, &video_time, &audio_time);
            if ((Uint32)st->frame_time > (Uint32)video_time) {
                st->err_cnt[3]++;
                return;
            }
            cpk_mng_disp_on(st, video_time);
            return;
        }

        cpk_mng_wait_dma(hn);
        if (g_cpk_next_handle == NULL) {
            if (st->no_video != 0) {
                cpk_adjust_play_times(hn, &video_time, &audio_time);
                if (audio_time < st->cnt_write_sample) {
                    return;
                }
            } else {
                cpk_get_play_times(hn, &video_time, &audio_time);
                if (video_time < st->disp_time) {
                    return;
                }
            }
        }

        if (!CPK_IsPcmEnd(hn)) {
            return;
        }

        next_hn = g_cpk_next_handle;
        if (next_hn == NULL) {
            if (st->audio_handed_off == 0) {
                cpk_snd_stop(hn);
            }
            if (st->next_hn != NULL) {
                (*st->next_hn)->status.wait_change = 0;
            }
        } else {
            if (cpk_mng_change_movie(hn, next_hn) != 0) {
                cpk_snd_stop(hn);
            }
            g_cpk_next_handle = NULL;
        }
        st->play_status = CPK_STAT_PLAY_END;
        return;
    }

    /* Advance the next audio or video sample, then publish ready frames. */
    if (hdr->sample_info[st->play_err].time == -1) {
        if (cpk_snd_copy_pcm(hn) == 0) {
            st->play_err++;
        }
    }

    if ((Uint32)st->play_err < hdr->sample_num
        && hdr->sample_info[st->play_err].time != -1) {
        if (cpk_mng_decode_video(hn) == 0) {
            st->play_err++;
        }
    }

    if (st->dec_flag != 0) {
        cpk_get_play_times(hn, &video_time, &audio_time);
        if ((Uint32)st->frame_time > (Uint32)video_time) {
            if (st->play_status == CPK_STAT_PLAY_TIME) {
                st->err_cnt[3]++;
            }
        } else {
            if (st->play_status > CPK_STAT_PLAY_START) {
                cpk_mng_disp_on(st, video_time);
            }
        }
    }

    if (st->play_status == CPK_STAT_PLAY_START) {
        if (hdr->sample_num > 1
            && hdr->sample_info[0].time == -1
            && hdr->sample_info[1].time != -1) {
            need_samples = 2;
        } else {
            need_samples = 1;
        }
        if ((Uint32)st->play_err >= (Uint32)need_samples) {
            cpk_mng_wait_dma(hn);
            cpk_mng_start_play_time(hn);
        }
    }
}
