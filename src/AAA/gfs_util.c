/* Sega GFS handle byte-size and sector-count accessors. */

#include "saturn/types.h"
#include "baroque/sys.h"
#include "baroque/audio.h"

Sint16 g_aaa_gfs_busy __attribute__((section(".b0"))) = 0;

Sint32 GFS_GetFileSize(GfsHandle *hn)
{
    if (hn == NULL) {
        return 0;
    }
    return hn->file_size;
}

Sint32 GFS_GetFileSectors(GfsHandle *hn)
{
    if (hn == NULL) {
        return 0;
    }
    return hn->sector_count;
}
