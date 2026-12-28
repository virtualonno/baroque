#include "saturn/cpk.h"
#include "cpk_clock.h"

Sint32 cpk_elapsed_samples(CpkHn hn)
{
    CpkStatus *st = &(*hn)->status;
    Sint32 elapsed, freq, ch, samples;

    switch ((*hn)->status.play_status) {
    case CPK_STAT_PLAY_ERR_STOP:
    case CPK_STAT_PLAY_STOP:
        return -1;
    case CPK_STAT_PLAY_PAUSE:
        elapsed = 0;
        break;
    case CPK_STAT_PLAY_HEADER:
    case CPK_STAT_PLAY_START:
    case CPK_STAT_PLAY_TIME:
    case CPK_STAT_PLAY_END:
        elapsed = cpk_elapsed_ticks(hn);
        break;
    default:
        elapsed = 0;
        break;
    }

    cpk_snd_freq_stub(hn, &freq, &ch);
    samples = st->cnt_4ksample * 4096 + SCALE(elapsed, freq, st->frt_clk_scale);
    samples &= ~3;
    return samples;
}
