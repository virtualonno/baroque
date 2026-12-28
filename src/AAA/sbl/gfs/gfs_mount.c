#include "saturn/gfs_iso.h"
#include "saturn/gfs_cd.h"
#include "cygnus/reent.h"

Sint32 GFS_MountDirectory(Sint32 id);

Sint32 GFS_ReadDirectory(GfsFile *file, const GfsDirectory *dir, Sint32 sectors)
{
    Sint32 flags, result;

    if (file) {
        GFS_GetFileAttributes(file, NULL, NULL, NULL, &flags);
        if (!(flags & 0x80)) {
            return -6;
        }
        result = GFS_StartPrefetch(file, sectors);
        if (result) {
            return result;
        }
    }
    if (!dir->named) {
        result = GFS_ReadShortEntries(file, dir->entries, dir->capacity);
    } else {
        result = GFS_ReadNamedEntries(file, dir->entries, dir->capacity);
    }
    return result;
}

Sint32 GFS_FindName(GfsNamedEntry *entries, const char *name, Sint32 capacity)
{
    Sint32 i;

    for (i = 0; i < capacity; i++, entries++) {
        if (!strncmp(name, entries->name, 12)) {
            return i;
        }
        if (entries->info.flags & 1) {
            break;
        }
    }
    return -1;
}

GfsFileInfo *GFS_ShortEntry(Sint32 id, GfsFileInfo *entries)
{
    return &entries[id];
}

GfsNamedEntry *GFS_NamedEntry(Sint32 id, GfsNamedEntry *entries)
{
    return &entries[id];
}

Sint32 GFS_EntryFlags(Sint32 id, GfsFileInfo *entries)
{
    return entries[id].flags;
}

Sint32 GFS_NamedEntryFlags(Sint32 id, GfsNamedEntry *entries)
{
    return entries[id].info.flags;
}

Sint32 GFS_MountRoot(void)
{
    return GFS_MountDirectory(-1);
}

Sint32 GFS_MountDirectory(Sint32 id)
{
    Sint32 result, count;

    GFS_SetCdTimeout(0x30000);
    do {
        result = GFS_RequestDirectory(id, 23, &count);
        if (result == -5) {
            return -7;
        }
    } while (result);
    result = GFS_WaitCdCommand();
    if (result == 3) {
        return -22;
    }
    if (result == 2) {
        switch (g_gfs_cd_error) {
        case GFS_ERROR_CD_READ:
            return GFS_ERROR_READ;
        case GFS_ERROR_CD_SEEK:
            return GFS_ERROR_SEEK;
        case GFS_ERROR_CD_FATAL:
        default:
            return GFS_ERROR_FATAL;
        }
    }
    if (result) {
        return -1;
    }
    return count;
}
