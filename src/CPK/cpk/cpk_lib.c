#include "saturn/cpk.h"

void CPK_VblIn(void)
{
    cpk_mng_vbl_in();
}

void CPK_Start(CpkHn hn)
{
    if (hn == NULL) {
        CPK_ERR_SetCode(CPK_ERR_HNDL_NULL);
        return;
    }
    (*hn)->fn_start(hn);
}

void cpk_stop_core(CpkHn hn)
{
    if (hn == NULL) {
        CPK_ERR_SetCode(CPK_ERR_HNDL_NULL);
        return;
    }
    cpk_mng_stop(hn);
}

Bool CPK_Pause(CpkHn hn, CpkPauseCmd cmd)
{
    if (hn == NULL) {
        CPK_ERR_SetCode(CPK_ERR_HNDL_NULL);
        return FALSE;
    }
    return cpk_mng_pause(hn, cmd);
}

Sint32 CPK_GetTime(CpkHn hn)
{
    Sint32 video, audio, time;
    CpkStatus *st;

    if (hn == NULL) {
        CPK_ERR_SetCode(CPK_ERR_HNDL_NULL);
        return 0;
    }
    cpk_get_play_times(hn, &video, &audio);
    if (cpk_mng_get_header(hn)->video_codec != 0) {
        st = cpk_mng_get_status(hn);
        if (video > st->disp_time) {
            video = st->disp_time;
        }
        time = video;
    } else {
        time = audio;
    }
    return time < 0 ? 0 : time;
}

void CPK_SetVolume(CpkHn hn, Sint32 vol)
{
    CpkPara *para;

    if (hn == NULL) {
        CPK_ERR_SetCode(CPK_ERR_HNDL_NULL);
        return;
    }
    if ((Uint32)vol > 7) {
        CPK_ERR_SetCode(CPK_ERR_ILL_PARA);
        return;
    }
    para = cpk_mng_get_para(hn);
    para->pcm_level = vol;
}

void CPK_SetPan(CpkHn hn, Sint32 pan)
{
    if (hn == NULL) {
        CPK_ERR_SetCode(CPK_ERR_HNDL_NULL);
        return;
    }
    cpk_mng_set_pan(hn, pan);
}

void CPK_SetPcmVolume(CpkHn hn, Sint32 vol)
{
    if (hn == NULL) {
        CPK_ERR_SetCode(CPK_ERR_HNDL_NULL);
        return;
    }
    cpk_mng_set_volume(hn, vol);
}

void CPK_SetSpeedMode(CpkHn hn, Sint32 speed, Sint32 mode)
{
    if (hn == NULL) {
        CPK_ERR_SetCode(CPK_ERR_HNDL_NULL);
        return;
    }
    cpk_mng_set_speed(hn, speed, mode);
}

void CPK_EntryNext(CpkHn hn)
{
    cpk_mng_entry_next(hn);
}

void CPK_Change(void)
{
    CpkHn cur = NULL;
    Sint32 i;

    cpk_mng_get_next();
    for (i = 0; i < CPK_HANDLE_MAX; i++) {
        cur = cpk_mng_handle_at(i);
        if (cur != NULL) {
            switch (cpk_get_play_status_core(cur)) {
            case CPK_STAT_PLAY_ERR_STOP:
            case CPK_STAT_PLAY_STOP:
            case CPK_STAT_PLAY_END:
                cur = NULL;
                break;
            case CPK_STAT_PLAY_PAUSE:
            case CPK_STAT_PLAY_HEADER:
            case CPK_STAT_PLAY_START:
            case CPK_STAT_PLAY_TIME:
                break;
            }
            if (cur != NULL) {
                break;
            }
        }
    }
    switch (cpk_mng_check_change()) {
    case CPK_CHANGE_OK:
    case CPK_CHANGE_NO_DATA:
        cpk_mng_change(cur);
        break;
    case CPK_CHANGE_NO_ENTRY:
        CPK_ERR_SetCode(CPK_ERR_CHANGE_NO_DATA);
        break;
    case CPK_CHANGE_TOO_LARGE_HEADER:
        CPK_ERR_SetCode(CPK_ERR_TOO_SMALL_RBUF);
        break;
    default:
        CPK_ERR_SetCode(CPK_ERR_CHANGE_NO_DATA);
        break;
    }
}
