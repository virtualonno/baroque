#include "saturn/cpk.h"

/* Called for PCM tracks only. FILM stores one or two channels, with
 * either one or two bytes per channel sample. */
Sint32 cpk_bytes_to_samples(CpkHn hn, Sint32 bytes)
{
    CpkHeader *hdr = (*hn)->hdr;
    Sint32 samples;

    switch (hdr->audio_ch) {
    case CPK_AUDIO_CHANNEL_MONO:
        samples = bytes;
        break;
    case CPK_AUDIO_CHANNEL_STEREO:
        samples = bytes >> 1;
        break;
    }
    return hdr->audio_bits == 8 ? samples : samples >> 1;
}

Sint32 cpk_bytes_to_time(CpkHn hn, Sint32 size)
{
    CpkWork *work = *hn;
    CpkHeader *hdr = work->hdr;
    CpkStatus *st = &work->status;
    Sint32 audio = 0, video = 0, samples;
    Uint32 i;

    switch (work->status.play_status) {
    case CPK_STAT_PLAY_ERR_STOP:
    case CPK_STAT_PLAY_STOP:
    case CPK_STAT_PLAY_HEADER:
        return 0;
    }
    /* The next sample offset marks the end of the current sample. */
    size -= st->header_size;
    for (i = 1; i < hdr->sample_num; i++) {
        if (size < hdr->sample_info[i].offset) {
            break;
        }
        if (hdr->sample_info[i - 1].time == -1) {
            audio += hdr->sample_info[i - 1].size;
        } else {
            video += hdr->sample_info[i - 1].duration;
        }
    }
    /* The header parser sets no_audio when PCM is disabled. A movie
     * with no video uses the audio clock alone. */
    if (st->pcm_play_flag) {
        samples = cpk_bytes_to_samples(hn, audio);
    }
    if (st->no_video) {
        return samples;
    }
    if (st->no_audio) {
        return video;
    }
    return samples < video ? samples : video;
}
