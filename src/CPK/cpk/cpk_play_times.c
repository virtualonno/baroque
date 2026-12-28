#include "saturn/cpk.h"
#include "saturn/vdp2.h"
#include "cpk_clock.h"

/* The silent-movie clock uses VBlanks instead of PCM samples. TVSTAT bit 0
 * selects PAL or NTSC. The library tests bits 6-7 of the same word for
 * the alternate rate. Keep the tests together: Cygnus folds them into
 * one register read per division or remainder, not one per frame. */
#define TVSTAT (((Vdp2Regs *)VDP2_REG_BASE)->tvstat)
#define VBL_RATE_64 ((TVSTAT & 1) ? ((TVSTAT & 0xc0) ? 3200 : 3195) : \
                                    ((TVSTAT & 0xc0) ? 3836 : 3829))

/* Report elapsed time relative to the playback baselines. With no PCM,
 * audio_time holds the VBlank count; the two shifts supply the factor of
 * 64 used in the rate above. Paused playback uses the frozen counters. */
void cpk_get_play_times(CpkHn hn, Sint32 *video_time, Sint32 *audio_time)
{
    CpkHeader *hdr = (*hn)->hdr;
    CpkStatus *st = &(*hn)->status;

    switch ((*hn)->status.play_status) {
    case CPK_STAT_PLAY_ERR_STOP:
    case CPK_STAT_PLAY_STOP:
        *video_time = *audio_time = -1;
        return;
    case CPK_STAT_PLAY_HEADER:
    case CPK_STAT_PLAY_START:
        *video_time = *audio_time = 0;
        return;
    case CPK_STAT_PLAY_PAUSE:
        if (st->no_audio) {
            *audio_time = st->vbl_pause - st->vbl_start;
            *video_time = SCALE(*audio_time << 1, hdr->time_scale << 5, VBL_RATE_64);
            return;
        }
        *audio_time = st->cnt_pause_sample - st->cnt_start_sample;
        *video_time = SCALE(*audio_time, hdr->time_scale, (Uint32)st->audio_freq);
        return;
    case CPK_STAT_PLAY_TIME:
    case CPK_STAT_PLAY_END:
        if (st->no_audio) {
            *audio_time = st->vbl_cnt - st->vbl_start;
            *video_time = SCALE(*audio_time << 1, hdr->time_scale << 5, VBL_RATE_64);
            return;
        }
        *audio_time = cpk_elapsed_samples(hn) + st->cnt_pause_sample -
                      st->cnt_start_sample;
        *video_time = SCALE(*audio_time, hdr->time_scale, (Uint32)st->audio_freq);
        return;
    default:
        return;
    }
}

/* The adjustment path needs the absolute PCM position, including samples
 * played before a pause. There is no audio clock to adjust for silent clips. */
void cpk_adjust_play_times(CpkHn hn, Sint32 *video_time, Sint32 *audio_time)
{
    CpkHeader *hdr = (*hn)->hdr;
    CpkStatus *st = &(*hn)->status;

    switch ((*hn)->status.play_status) {
    case CPK_STAT_PLAY_ERR_STOP:
    case CPK_STAT_PLAY_STOP:
        *video_time = *audio_time = -1;
        return;
    case CPK_STAT_PLAY_PAUSE:
        if (st->no_audio) {
            *video_time = *audio_time = -1;
            return;
        }
        *audio_time = st->cnt_pause_sample;
        *video_time = SCALE(*audio_time, hdr->time_scale, (Uint32)st->audio_freq);
        return;
    case CPK_STAT_PLAY_HEADER:
    case CPK_STAT_PLAY_START:
    case CPK_STAT_PLAY_TIME:
    case CPK_STAT_PLAY_END:
        if (st->no_audio) {
            *video_time = *audio_time = -1;
            return;
        }
        *audio_time = cpk_elapsed_samples(hn) + st->cnt_pause_sample;
        *video_time = SCALE(*audio_time, hdr->time_scale, (Uint32)st->audio_freq);
        return;
    default:
        return;
    }
}
