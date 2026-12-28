#include "saturn/cpk.h"
#include "saturn/gfs.h"

void cpk_stream_read(CpkHn hn)
{
    Uint8 *buf;
    Sint32 free_size, total, state, amount;
    Sint32 limit, bytes, size, sectors, result, delta;

    if ((*hn)->preloaded_sectors >= (*hn)->file_sectors) {
        return;
    }
    if ((*hn)->read_pending == FALSE) {
        cpk_mng_get_write_buf(hn, &buf, &free_size, &total);
        if (free_size >= 2048) {
            /* Bound this request by both the load setting and the
             * contiguous space, then round down to whole CD sectors. */
            limit = (*hn)->load_sct * 2048;
            bytes = free_size;
            if (free_size >= limit) {
                size = limit;
            } else {
                size = bytes;
            }
            bytes = size;
            sectors = bytes / 2048;
            size = sectors * 2048;
            result = GFS_StartReadFile((*hn)->stream_hn, sectors, buf, size);
            if (result < 0) {
                CPK_ERR_SetCode(CPK_ERR_GFS);
                return;
            }
            (*hn)->read_size = size;
            (*hn)->read_pending = TRUE;
            (*hn)->read_reported = 0;
        }
    }

    /* A new read can already have made progress. Only publish the
     * increase since the last poll to the ring-buffer manager. */
    if ((*hn)->read_pending == TRUE) {
        result = GFS_ExecOne((*hn)->stream_hn);
        if (result < 0) {
            CPK_ERR_SetCode(CPK_ERR_GFS);
            return;
        }
        GFS_GetReadStatus((*hn)->stream_hn, &state, &amount);
        if (amount > 0) {
            delta = amount - (*hn)->read_reported;
            (*hn)->read_reported = amount;
            if (delta > 0) {
                cpk_mng_notify_write(hn, delta);
            }
        }
        if (amount >= (*hn)->read_size || result == 0) {
            (*hn)->read_pending = FALSE;
        }
    }
}
