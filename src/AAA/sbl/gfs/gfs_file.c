#include "saturn/gfs_cd.h"

void GFS_GetSectorSizes(GfsFile *file, Sint32 *size, Sint32 *sectors, Sint32 *tail);

GfsFile *GFS_OpenFile(Sint32 id)
{
    GfsDirectoryState *dir = &g_gfs_work->directory;
    GfsFileInfo *info;
    GfsFile *file;

    if (dir->table.entries && (id < 0 || id >= dir->count)) {
        GFS_SetError(-10);
        return NULL;
    }
    file = GFS_AllocHandle();
    if (!file) {
        GFS_SetError(-19);
        return NULL;
    }
    info = NULL;
    if (dir->table.entries) {
        if (!dir->table.named) {
            info = GFS_ShortEntry(id, dir->table.entries);
        } else {
            info = &GFS_NamedEntry(id, dir->table.entries)->info;
        }
    }
    file = GFS_InitFileReader(file, info, id);
    if (file) {
        if (GFS_SetError(0) < 0) {
            return NULL;
        }
    } else {
        GFS_SetError(-10);
    }
    return file;
}

void GFS_CloseFile(GfsFile *file)
{
    if (file) {
        GFS_StopFile(file, TRUE);
        GFS_ReleaseFile(file);
    }
    GFS_SetError(0);
}

Sint32 GFS_SeekFile(GfsFile *file, Sint32 offset, Sint32 origin)
{
    GfsReader *reader;
    GfsAccess *access;
    Sint32 sectors, position, result;

    if (!file) {
        return GFS_SetError(-11);
    }
    reader = &file->reader;
    access = &g_gfs_work->access[file->reader.source.kind];
    GFS_GetSectorSizes(file, NULL, &sectors, NULL);
    if (origin == 1) {
        offset += access->tell(reader);
    } else if (origin == 2) {
        offset += sectors;
    } else if (origin != 0) {
        return GFS_SetError(-13);
    }
    if (offset < 0 || offset > sectors) {
        return GFS_SetError(-12);
    }
    position = access->seek(reader, offset);
    result = GFS_SetError(0);
    if (result < 0) {
        return result;
    }
    return position;
}

Sint32 GFS_TellFile(GfsFile *file)
{
    GfsReader *reader;
    GfsAccess *access;
    Sint32 position, result;

    if (!file) {
        return GFS_SetError(-11);
    }
    reader = &file->reader;
    access = &g_gfs_work->access[file->reader.source.kind];
    position = access->tell(reader);
    result = GFS_SetError(0);
    if (result < 0) {
        return result;
    }
    return position;
}

Bool GFS_Eof(GfsFile *file)
{
    Sint32 position, sectors;

    if (!file) {
        return GFS_SetError(-11);
    }
    position = GFS_TellFile(file);
    GFS_GetSectorSizes(file, NULL, &sectors, NULL);
    GFS_SetError(0);
    return position >= sectors;
}

Sint32 GFS_ByteToSector(GfsFile *file, Uint32 bytes)
{
    Sint32 size, result;

    if (!file) {
        return GFS_SetError(-11);
    }
    GFS_GetSectorSizes(file, &size, NULL, NULL);
    if (!size) {
        return 0;
    }
    result = GFS_SetError(0);
    if (result < 0) {
        return result;
    }
    return (bytes + size - 1) / size;
}

void GFS_GetSectorSizes(GfsFile *file, Sint32 *size, Sint32 *sectors, Sint32 *tail)
{
    Sint32 flags;

    if (!file) {
        GFS_SetError(-11);
    } else {
        GFS_GetReaderInfo(&file->reader, NULL, NULL, size, sectors, tail, NULL, &flags);
        if (size && (flags & 0x18) == 0x18) {
            *size = 0;
        }
    }
    GFS_SetError(0);
}

void GFS_GetFileAttributes(GfsFile *file, Sint32 *id, Sint32 *number,
                           Sint32 *bytes, Sint32 *flags)
{
    Sint32 sectors, tail;

    if (!file) {
        GFS_SetError(-11);
    } else {
        GFS_GetReaderInfo(&file->reader, id, NULL, NULL, &sectors, &tail, number, flags);
        if (flags) {
            *flags &= ~6;
        }
        if (bytes) {
            *bytes = (sectors - 1) * 2048 + tail;
        }
    }
    GFS_SetError(0);
}

Sint32 GFS_Available(GfsFile *file)
{
    if (!file) {
        return GFS_SetError(-11);
    }
    return GFS_QueryAll(file);
}
