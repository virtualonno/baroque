#include "saturn/gfs_cd.h"
#include "saturn/gfs.h"
#include "saturn/hw.h"

#define BOOT_OVERRIDE  SATURN_BOOT_OVERRIDE_FLAG
#define BOOT_DIRECTORY SATURN_BOOT_DIRECTORY

Sint32 GFS_InitDirectory(const GfsDirectory *dir)
{
    GfsDirectoryState *current;
    Sint32 result;

    if (BOOT_OVERRIDE == 1) {
        if (dir) {
            GFS_ReserveLastSelector(TRUE);
        }
        result = GFS_MountRoot();
        if (result < 0) {
            return GFS_SetError(-7);
        }
        current = &g_gfs_work->directory;
        current->table.entries = NULL;
        current->count = 0;
        current->table.capacity = 0;
        GFS_SetDirectory(NULL);
        if (dir) {
            GFS_ReserveLastSelector(FALSE);
        }
        result = GFS_LoadDirectory(BOOT_DIRECTORY, dir);
    } else if (!dir) {
        result = GFS_MountRoot();
        if (result < 0) {
            return GFS_SetError(-7);
        }
    } else {
        result = GFS_ReadRoot(dir);
        if (result <= 0) {
            return GFS_SetError(result);
        }
    }
    GFS_SetDirectory(dir);
    GFS_SetError(0);
    return result;
}

Sint32 GFS_DiscardTransfer(GfsFile *file, Sint32 bytes)
{
    return 0;
}

void GFS_InitAccess(void)
{
    GfsAccess *access = g_gfs_work->access;

    access->run = GFS_RunReader;
    access->stop = GFS_StopCd;
    access->seek = GFS_SeekReader;
    access->tell = GFS_TellReader;
}

void GFS_InitWork(Sint32 capacity)
{
    GfsFile *file;
    GfsBlock *block;
    GfsQueue *queue;
    Sint32 i;

    g_gfs_work->capacity = capacity;
    GFS_InitAccess();
    queue = &g_gfs_work->queue;
    queue->count = 0;
    g_gfs_work->copying = NULL;
    g_gfs_work->reading = NULL;
    g_gfs_work->play_start = g_gfs_work->play_end = 0;
    g_gfs_work->error.callback = NULL;
    g_gfs_work->flags = 0;
    file = g_gfs_work->files;
    for (i = 0; i < capacity; i++, file++) {
        file->in_use = FALSE;
    }
    block = &g_gfs_work->source;
    block->data = NULL;
    block->step = block->bytes = block->sectors = 0;
    block->in_use = FALSE;
    block = &g_gfs_work->destination;
    block->data = NULL;
    block->step = block->bytes = block->sectors = 0;
    block->in_use = FALSE;
}

Sint32 GFS_CountEntries(const GfsDirectory *dir)
{
    Sint32 i, flags;

    for (i = 0; i < dir->capacity; i++) {
        if (!dir->named) {
            flags = GFS_EntryFlags(i, dir->entries);
        } else {
            flags = GFS_NamedEntryFlags(i, dir->entries);
        }
        if (flags & 1) {
            break;
        }
    }
    if (i > dir->capacity) {
        return 0;
    }
    return i + 1;
}
