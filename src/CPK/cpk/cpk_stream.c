#include "saturn/types.h"
#include "saturn/cpk.h"
#include "saturn/gfs.h"

/* 0x06068ADC */
void cpk_stm_set_load_num(CpkHn hn, Sint32 load_sct)
{
    CpkWork *work;

    (*hn)->load_sct = load_sct;
    work = *hn;
    GFS_SetTransferLimit(work->stream_hn, work->load_sct);
}

void cpk_release_stream_sectors(CpkHn hn)
{
    volatile CpkWork *work = *hn;
    Sint32 sectors = work->file_sectors - work->preloaded_sectors;

    if (sectors > 0) {
        if (GFS_StartPrefetch(work->stream_hn, sectors) < 0) {
            CPK_ERR_SetCode(CPK_ERR_GFS);
        }
    }
}

void cpk_stream_start(CpkHn hn)
{
    cpk_mng_start_header(hn);
}
