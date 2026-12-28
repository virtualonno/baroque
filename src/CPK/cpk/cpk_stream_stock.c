#include "saturn/cpk.h"

#include "saturn/gfs.h"

void cpk_stream_set_tr_mode(CpkHn hn, Sint32 mode)
{
    Sint32 transfer;

    switch ((Uint32)mode) {
    case CPK_STREAM_MODE_CPU:
    default:
        transfer = 3;
        break;
    case CPK_STREAM_MODE_DMA:
        transfer = 2;
        break;
    case CPK_STREAM_MODE_SCU:
        transfer = 0;
        break;
    }
    (*hn)->gfs_transfer_mode = transfer;
    GFS_SetTransfer((*hn)->stream_hn, (*hn)->gfs_transfer_mode);
}

void cpk_stream_get_stock_size(CpkHn hn, Sint32 *size, Sint32 *total)
{
    Sint32 stock = cpk_mng_get_stock_size(hn);

    /* Stock covers the ring only; total also counts complete GFS sectors. */
    if (size != NULL) {
        *size = stock;
    }
    if (total != NULL) {
        Sint32 extra = GFS_Available((*hn)->stream_hn);
        *total = stock + extra * 2048;
    }
}

void cpk_stream_get_stock_time(CpkHn hn, Sint32 *time, Sint32 *total)
{
    CpkStatus *st = &(*hn)->status;
    Sint32 now = CPK_GetTime(hn);

    if (time != NULL) {
        *time = cpk_bytes_to_time(hn, st->ring_write_total) - now;
    }
    if (total != NULL) {
        Sint32 sectors = GFS_Available((*hn)->stream_hn);
        *total = cpk_bytes_to_time(hn, st->ring_write_total + sectors * 2048) - now;
    }
}
