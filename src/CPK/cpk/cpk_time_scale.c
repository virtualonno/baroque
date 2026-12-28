#include "saturn/cpk.h"

Sint32 CPK_GetTimeScale(CpkHn hn)
{
    const volatile CpkStatus *st;
    CpkHeader *hdr;
    Sint32 scale;

    if (hn == NULL) {
        CPK_ERR_SetCode(CPK_ERR_HNDL_NULL);
        return 0;
    }
    st = cpk_mng_get_status(hn);
    if (st->play_status <= CPK_STAT_PLAY_HEADER) {
        return 0;
    }
    hdr = cpk_mng_get_header(hn);
    if (hdr->video_codec != 0) {
        scale = hdr->time_scale;
    } else {
        scale = st->audio_freq;
    }
    return scale;
}
