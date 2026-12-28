#include "saturn/gfs.h"
#include "saturn/gfs_cd.h"
#include "saturn/hw.h"

void GFS_SetErrorCallback(void (*callback)(void *, Sint32), void *user_data)
{
    GfsError *error = &g_gfs_work->error;

    error->callback = callback;
    error->user_data = user_data;
    GFS_SetError(0);
}

void GFS_GetError(GfsError *out)
{
    *out = g_gfs_work->error;
}

/* The BIOS reserves additional selectors when the boot disc is shared. */
Sint32 GFS_SelectorCount(Sint32 count)
{
    if (SATURN_BOOT_OVERRIDE_FLAG == 1) {
        count += SATURN_BOOT_SELECTOR_EXTRA;
    }
    return count;
}
