#include "saturn/cpk.h"

/* The FRT latches the low byte when the high byte is read. Track wraps
 * with the full counter, but report time in units of 256 counter ticks. */
Uint32 cpk_read_frt(void)
{
    Uint32 mask, ticks;
    Uint16 counter;

    mask = cpk_get_imask();
    cpk_set_imask(15);
    counter = (SH2_FRT_FRC_H << 8) |
              SH2_FRT_FRC_L;
    if (counter < g_cpk_frt_prev) {
        g_cpk_frt_upper += 256;
    }
    g_cpk_frt_prev = counter;
    ticks = g_cpk_frt_upper + (counter >> 8);
    cpk_set_imask(mask);
    return ticks;
}

void cpk_reset_timer(CpkHn hn)
{
    CpkStatus *st = &(*hn)->status;
    Uint32 mask = cpk_get_imask();

    cpk_set_imask(15);
    st->frt_start = cpk_read_frt();
    cpk_set_imask(mask);
}

/* Unsigned subtraction also handles wraparound of the extended clock. */
Uint32 cpk_elapsed_ticks(CpkHn hn)
{
    CpkStatus *st = &(*hn)->status;
    Uint32 mask = cpk_get_imask();
    Uint32 elapsed;

    cpk_set_imask(15);
    elapsed = cpk_read_frt() - st->frt_start;
    cpk_set_imask(mask);
    return elapsed;
}
