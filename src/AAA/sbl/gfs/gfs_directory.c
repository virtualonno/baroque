#include "saturn/gfs_cd.h"
#include "saturn/gfs.h"

Sint32 GFS_SetDirectory(const GfsDirectory *dir)
{
    GfsDirectoryState *current = &g_gfs_work->directory;

    if (!dir) {
        if (current->table.entries) {
            return GFS_SetError(-7);
        }
        current->table.entries = NULL;
        current->count = 0;
        current->table.capacity = 0;
    } else {
        current->table = *dir;
        current->count = GFS_CountEntries(dir);
    }
    return GFS_SetError(0);
}

Sint32 GFS_NameToId(const char *name)
{
    GfsDirectoryState *dir = &g_gfs_work->directory;
    Sint32 id, result;

    if (!dir->table.entries || dir->table.named != 1) {
        return GFS_SetError(-8);
    }
    id = GFS_FindName(dir->table.entries, name, dir->table.capacity);
    if (id < 0) {
        return GFS_SetError(-9);
    }
    result = GFS_SetError(0);
    if (result < 0) {
        return result;
    }
    return id;
}

char *GFS_IdToName(Sint32 id)
{
    GfsDirectoryState *dir = &g_gfs_work->directory;
    GfsNamedEntry *entry;

    if (!dir->table.entries || dir->table.named != 1) {
        GFS_SetError(-8);
        return NULL;
    }
    if (id < 0 || dir->count <= id) {
        GFS_SetError(-9);
        return NULL;
    }
    entry = GFS_NamedEntry(id, dir->table.entries);
    if (GFS_SetError(0) < 0) {
        return NULL;
    }
    return entry->name;
}

Sint32 GFS_GetFileInfo(Sint32 id, GfsFileInfo *info)
{
    GfsDirectoryState *dir = &g_gfs_work->directory;

    if (!dir->table.entries || id < 0 || id >= dir->count) {
        return GFS_SetError(-10);
    }
    if (dir->table.named == 1) {
        *info = GFS_NamedEntry(id, dir->table.entries)->info;
    } else {
        *info = *GFS_ShortEntry(id, dir->table.entries);
    }
    return GFS_SetError(0);
}

void GFS_CloseAll(void)
{
    GfsFile *file = g_gfs_work->files;
    Sint32 i;

    for (i = 0; i < g_gfs_work->capacity; i++, file++) {
        if (file->in_use == TRUE) {
            GfsTransfer *transfer = &file->transfer;

            if (transfer->mode == GFS_TRANSFER_USER) {
                GFS_SetCopyCallback(file, GFS_DiscardTransfer, file);
            }
            GFS_CloseFile(file);
        }
    }
}
