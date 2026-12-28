#include "saturn/gfs_cd.h"
#include "saturn/gfs.h"

Sint32 GFS_FileFad(Sint32 id, Sint32 sector)
{
    GfsFileInfo info;
    Sint32 result = GFS_GetFileInfo(id, &info);

    if (result < 0) {
        return result;
    }
    if (!info.unit) {
        return info.fad + sector;
    } else {
        return info.fad + (sector / info.unit) * (info.unit + info.gap);
    }
}

void GFS_RequestRead(GfsReader *reader, Sint32 sectors)
{
    reader->state = GFS_READER_STATE_IDLE;
    if (reader->source.kind == GFS_SOURCE_DISC) {
        GFS_RequestCd(reader, sectors);
    } else {
        reader->requested = sectors;
        reader->queued = 0;
    }
}

void GFS_GetReaderInfo(GfsReader *reader, Sint32 *id, Sint32 *fad, Sint32 *size,
                       Sint32 *sectors, Sint32 *tail, Sint32 *file, Sint32 *flags)
{
    GFS_ReaderInfo(reader, id, fad, size, sectors, NULL, file, flags);
    if (tail) {
        *tail = reader->sector_size - reader->sector_slack;
    }
}

void GFS_ReleaseFile(GfsFile *file)
{
    GfsCdSource *source;

    if (file) {
        source = &file->reader.source;
        GFS_UnqueueFile(file);
        GFS_FreeHandle(file);
        GFS_FreeSource(source);
    }
}

Sint32 GFS_ReadMode(const GfsFile *file)
{
    return file->reader.mode;
}

Bool GFS_ReaderDone(GfsFile *file)
{
    Sint32 flags;

    GFS_GetFileAttributes(file, NULL, NULL, NULL, &flags);
    if (file->reader.state != GFS_READER_STATE_DONE) {
        return FALSE;
    }
    if (!GFS_QueryAll(file) || (flags & 0x40)) {
        return TRUE;
    }
    return FALSE;
}

Sint32 GFS_SetReaderError(GfsFile *file, Sint32 state)
{
    Sint32 error;

    switch (state) {
    case GFS_READER_ERROR_FATAL:
        error = GFS_ERROR_FATAL;
        file->active = error;
        return GFS_SetError(error);
    case GFS_READER_ERROR_ABORTED:
        error = GFS_ERROR_ABORTED;
        file->active = error;
        return GFS_SetError(error);
    case GFS_READER_ERROR_READ:
        error = GFS_ERROR_READ;
        file->active = error;
        return GFS_SetError(error);
    case GFS_READER_ERROR_SEEK:
        error = GFS_ERROR_SEEK;
        file->active = error;
        return GFS_SetError(error);
    case GFS_READER_ERROR_DRIVE:
        error = GFS_ERROR_DRIVE;
        file->active = error;
        return GFS_SetError(error);
    case GFS_READER_ERROR_MODE:
        if (GFS_ReadMode(file) != GFS_READ_MODE_STREAM) {
            return 0;
        }
        error = GFS_ERROR_MODE;
        file->active = error;
        return GFS_SetError(error);
    default:
        file->active = GFS_FILE_ACTIVE;
        break;
    }
    return 0;
}
