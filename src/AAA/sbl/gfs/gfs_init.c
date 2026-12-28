#include "saturn/gfs_cd.h"
#include "saturn/int.h"
#include "saturn/scu.h"

GfsWork *g_gfs_work __attribute__((section(".xbss"))) = 0;

const char gfs_version[] = "GFS_SBL Version 2.14 1997-04-11";

Sint32 GFS_Init(Sint32 capacity, GfsWork *work, const GfsDirectory *dir)
{
    Sint32 result, count;

    g_gfs_exec_busy = GFS_EXEC_IDLE;
    if (capacity < 1 || capacity > 24) {
        return -5;
    }
    if ((Uint32)work & 3) {
        return -21;
    }
    if (dir && ((Uint32)dir->named > 1 || dir->capacity < 2 || !dir->entries)) {
        return -4;
    }
    INT_CHANGE_SCU_MASK(~SCU_INT_DMA0_END, 0);
    g_gfs_work = work;
    GFS_InitWork(capacity);
    result = GFS_StartDrive(!dir);
    if (result) {
        return GFS_SetError(result);
    }
    if (!(g_gfs_work->flags & 1)) {
        return GFS_SetError(-2);
    }
    count = GFS_InitDirectory(dir);
    if (count < 0) {
        return GFS_SetError(count);
    }
    result = GFS_SetError(0);
    if (result < 0) {
        return result;
    }
    return count;
}

Sint32 GFS_LoadDirectory(Sint32 id, const GfsDirectory *dir)
{
    GfsFile *file;
    GfsDirectoryState *current;
    GfsError *error;
    Sint32 result, sectors;

    if (!dir) {
        current = &g_gfs_work->directory;
        if (current->table.entries) {
            return GFS_SetError(-7);
        }
        result = GFS_MountDirectory(id);
        if (result < 0) {
            return GFS_SetError(result);
        }
        return result;
    }
    file = GFS_OpenFile(id);
    if (!file) {
        error = &g_gfs_work->error;
        return error->code;
    }
    GFS_GetSectorSizes(file, NULL, &sectors, NULL);
    result = GFS_ReadDirectory(file, dir, sectors);
    GFS_CloseFile(file);
    return result;
}
