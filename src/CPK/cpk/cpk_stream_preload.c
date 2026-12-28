#include "saturn/cpk.h"
#include "saturn/gfs.h"

/* Preload up to size bytes of sector-aligned GFS data into the ring buffer. */
Sint32 cpk_gfs_preload(CpkHn hn, Sint32 size)
{
    Uint8 *buf;
    Sint32 free_size, total_size;
    Sint32 sct, ret;
    Sint32 *sectors;
    Sint32 field_idx;

    ret = 0;
    cpk_mng_get_write_buf(hn, &buf, &free_size, &total_size);
    if (free_size >= 2048) {
        if (size > free_size) {
            ret = free_size;
        } else {
            ret = size;
        }
        sct = ret / 2048;
        ret = sct * 2048;
        if (sct > 0) {
            ret = GFS_ReadFile((GfsFile *)(*hn)->stream_hn, sct, (Uint8 *)buf, sct * 2048);
            if (ret < 0) {
                CPK_ERR_SetCode(CPK_ERR_GFS);
                return ret;
            }
            cpk_mng_notify_write(hn, ret);
            field_idx = &(*hn)->preloaded_sectors - (Sint32 *)(*hn);
            sectors = (Sint32 *)(*hn);
            sectors += field_idx;
            *sectors += sct;
        }
    }
    return ret;
}
