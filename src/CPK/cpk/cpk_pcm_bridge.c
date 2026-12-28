/*
 * Sega Saturn Cinepak 1.20 — PCM Audio Bridge & Public Lifecycle Wrappers
 * Address range: 0x06065474 .. 0x060659CC (21 functions, 1,368 bytes)
 */

#include "saturn/types.h"
#include "saturn/cpk.h"

/* 0x06065474 */
void CPK_SetPcmWork(Uint8 *ring, Sint32 level, Sint32 nch, const Sint32 *ch_tbl,
                    Uint8 *work, Sint32 work_size)
{
    Sint32 i;

    g_cpk_pcm_ring_addr = ring;
    g_cpk_pcm_level = level;
    g_cpk_pcm_nch = nch;
    for (i = 0; i < nch; i++) {
        g_cpk_pcm_ch_tbl[i] = ch_tbl[i];
    }
    g_cpk_pcm_work_addr = work;
    g_cpk_pcm_work_size = work_size - g_cpk_pcm_hdr_size;
}

/* 0x060654D4 */
void CPK_SetPcmLoadParam(Sint32 load_num, Sint32 start_tr)
{
    g_cpk_pcm_load_num = load_num;
    if (start_tr > 0) {
        g_cpk_pcm_start_tr = start_tr;
    }
}

/* 0x060654F4 */
void CPK_SetPcmChannelPan(Sint32 pan_l, Sint32 pan_r)
{
    g_cpk_pcm_pan_tbl[0] = pan_l;
    g_cpk_pcm_pan_tbl[1] = pan_r;
}

/* 0x06065508 */
AdxStream *cpk_pcm_create_handle(void)
{
    union {
        CpkPcmOpenPara cpk;
        AdxPlayerParams adx;
    } para;
    AdxStream *pcm;

    para.cpk.mode = 0;
    para.cpk.work_addr = g_cpk_pcm_work_addr;
    para.cpk.work_size = g_cpk_pcm_work_size;
    para.cpk.header_size = g_cpk_pcm_hdr_size;
    para.cpk.tr_mode = 2;
    para.cpk.ring_addr = g_cpk_pcm_ring_addr;
    para.cpk.ring_size = g_cpk_pcm_ring_size;
    para.cpk.buf_size = g_cpk_pcm_buf_size;
    para.cpk.ch_no[0] = g_cpk_pcm_ch_tbl[0];
    para.cpk.ch_no[1] = g_cpk_pcm_ch_tbl[1];
    para.cpk.level = g_cpk_pcm_level;

    pcm = adxs_create(&para.adx);
    if (pcm == NULL) {
        return NULL;
    }
    adxs_set_pan(pcm, 0, g_cpk_pcm_pan_tbl[0]);
    adxs_set_pan(pcm, 1, g_cpk_pcm_pan_tbl[1]);
    return pcm;
}

/* 0x060655B4 */
Sint32 cpk_pcm_reg_handle(CpkHn hn, AdxStream *pcm)
{
    Sint32 cnt;

    cnt = g_cpk_pcm_entry_cnt;
    if (cnt >= 1) {
        return -1;
    }
    g_cpk_pcm_entries[cnt].hn = hn;
    g_cpk_pcm_entries[cnt].pcm = pcm;
    g_cpk_pcm_entry_cnt = cnt + 1;
    return cnt;
}

/* 0x060655EC */
Sint32 cpk_pcm_find_index(CpkHn hn)
{
    Sint32 i;

    for (i = 0; i < g_cpk_pcm_entry_cnt; i++) {
        if (g_cpk_pcm_entries[i].hn == hn) {
            return i;
        }
    }
    return -1;
}

/* 0x06065624 */
void cpk_pcm_unreg_handle(CpkHn hn)
{
    Sint32 idx;
    Sint32 i;

    idx = cpk_pcm_find_index(hn);
    if (idx == -1) {
        return;
    }
    for (i = idx; i < g_cpk_pcm_entry_cnt - 1; i++) {
        g_cpk_pcm_entries[i] = g_cpk_pcm_entries[i + 1];
    }
    g_cpk_pcm_entry_cnt--;
}

/* 0x06065680 */
AdxStream *cpk_pcm_get_handle(CpkHn hn)
{
    Sint32 idx;

    idx = cpk_pcm_find_index(hn);
    if (idx != -1) {
        return g_cpk_pcm_entries[idx].pcm;
    }
    return NULL;
}

/* 0x060656B0 */
Bool CPK_InitWithPcm(void)
{
    if (!cpk_init_core()) {
        return FALSE;
    }
    adxs_init();
    g_cpk_pcm_entry_cnt = 0;
    return TRUE;
}

/* 0x060656E4 */
void CPK_Finish(void)
{
    cpk_finish_core();
}

/* 0x060656FC */
Bool cpk_open_pcm(CpkHn hn)
{
    CpkWork *work;
    CpkPara *para;
    CpkStatus *st;
    AdxStream *pcm;

    work = *hn;
    st = &work->status;
    para = &work->para;

    st->pcm_play_flag = CPK_PCM_PLAY_DISABLED;
    para->pcm_enable = CPK_PCM_PLAY_DISABLED;
    if (g_cpk_pcm_ring_addr == NULL) {
        g_cpk_pcm_ring_addr = para->pcm_addr;
    }
    pcm = cpk_pcm_create_handle();
    if (pcm == NULL) {
        return FALSE;
    }
    adxs_set_decoder_mode(pcm, g_cpk_pcm_load_num);
    adxs_set_vsync_hz(pcm, g_cpk_pcm_start_tr);
    if (cpk_pcm_reg_handle(hn, pcm) == -1) {
        adxs_destroy(pcm);
        return FALSE;
    }
    adxs_toggle_pause(pcm);
    adxs_start(pcm);
    return TRUE;
}

/* 0x060657A0 */
void cpk_close_pcm(CpkHn hn)
{
    AdxStream *pcm;

    pcm = cpk_pcm_get_handle(hn);
    if (pcm != NULL) {
        adxs_destroy(pcm);
    }
    cpk_pcm_unreg_handle(hn);
}

/* 0x060657D4 */
CpkHn CPK_CreateMemMovie(CpkCreatePara *para)
{
    CpkHn hn;

    hn = cpk_create_mem_core(para);
    if (hn == NULL) {
        return NULL;
    }
    if (!cpk_open_pcm(hn)) {
        cpk_destroy_mem_core(hn);
        hn = NULL;
    }
    return hn;
}

/* 0x06065814 */
void CPK_DestroyMemMovie(CpkHn hn)
{
    cpk_close_pcm(hn);
    cpk_destroy_mem_core(hn);
}

/* 0x0606583C */
CpkHn CPK_CreateStmMovie(CpkCreatePara *para, GfsFile *stm)
{
    CpkHn hn;

    hn = cpk_create_stream_core(para, stm);
    if (hn == NULL) {
        return NULL;
    }
    if (!cpk_open_pcm(hn)) {
        cpk_destroy_stream_core(hn);
        hn = NULL;
    }
    return hn;
}

/* 0x0606587C */
void CPK_DestroyStmMovie(CpkHn hn)
{
    cpk_close_pcm(hn);
    cpk_destroy_stream_core(hn);
}

/* 0x060658A4 */
CpkPlayStatus CPK_GetPlayStatus(CpkHn hn)
{
    AdxStream *pcm;
    CpkPlayStatus stat;

    pcm = cpk_pcm_get_handle(hn);
    if (pcm == NULL) {
        return cpk_get_play_status_core(hn);
    }
    stat = cpk_get_play_status_core(hn);
    if (stat == CPK_STAT_PLAY_END) {
        if (adxs_status(pcm) != 5 && adxs_status(pcm) != 0) {
            stat = CPK_STAT_PLAY_TIME;
        }
    }
    return stat;
}

/* 0x06065904 */
Bool CPK_IsPcmEnd(CpkHn hn)
{
    AdxStream *pcm;

    pcm = cpk_pcm_get_handle(hn);
    if (pcm == NULL) {
        return FALSE;
    }
    if (adxs_status(pcm) == 5 || adxs_status(pcm) == 0) {
        return TRUE;
    }
    return FALSE;
}

/* 0x06065948 */
void CPK_Stop(CpkHn hn)
{
    AdxStream *pcm;

    pcm = cpk_pcm_get_handle(hn);
    if (pcm != NULL) {
        adxs_stop(pcm);
    }
    cpk_stop_core(hn);
}

/* 0x0606597C */
void CPK_SetPcmPan(CpkHn hn, Sint32 pan)
{
    AdxStream *pcm;

    pcm = cpk_pcm_get_handle(hn);
    if (pcm != NULL) {
        adxs_set_level(pcm, pan);
    }
}

Bool cpk_init_core(void)
{
    g_cpk_lib_flag = 0;
    cpk_mng_init();
    return TRUE;
}

#include "pcm_data.inc"
