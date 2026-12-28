#include "saturn/cpk.h"

void cpk_stream_task(CpkHn hn)
{
    if (!(*hn)->prefetch_started) {
        cpk_release_stream_sectors(hn);
        (*hn)->prefetch_started = TRUE;
    }
    cpk_stream_read(hn);
    cpk_mng_task(hn);
}
