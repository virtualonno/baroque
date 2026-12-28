#include "saturn/gfs_cd.h"

Sint32 GFS_StartDrive(Bool reserve)
{
    Sint32 result;

    g_gfs_work->flags &= ~1UL;
    result = GFS_InitCd((GfsCdWork *)g_gfs_work->cd_work, reserve);
    if (!result) {
        g_gfs_work->flags |= 1;
    }
    switch (result) {
    case GFS_ERROR_NONE: return GFS_ERROR_NONE;
    case GFS_ERROR_CD_READ: return GFS_ERROR_READ;
    case GFS_ERROR_CD_SEEK: return GFS_ERROR_SEEK;
    case GFS_ERROR_CD_NOT_READY: return GFS_ERROR_NO_MEMORY;
    case GFS_ERROR_CD_FATAL: return GFS_ERROR_FATAL;
    default: return -1;
    }
}
