#include "saturn/gfs.h"

Sint32 GFS_ReadFile(GfsFile *file, Sint32 sectors, Uint8 *buffer, Sint32 capacity);
Sint32 GFS_WaitRead(GfsFile *file);

Sint32 GFS_LoadFile(Sint32 id, Sint32 offset, Uint8 *buffer, Sint32 capacity)
{
    GfsFile *file = GFS_OpenFile(id);
    GfsReader *reader;
    Sint32 size, sectors, limit, result, unit;

    if (!file) {
        GfsError *error = &g_gfs_work->error;

        return error->code;
    }
    if (GFS_SeekFile(file, offset, 0) < 0) {
        return GFS_SetError(-15);
    }
    reader = &file->reader;
    size = reader->sector_size;
    unit = size;
    if (!size) {
        unit = 2324;
        size = 2048;
    }
    sectors = reader->sectors - offset;
    if (capacity == -1) {
        capacity = sectors * unit;
    }
    limit = (unit + capacity - 1) / size;
    if (sectors > limit) {
        sectors = limit;
    }
    result = GFS_ReadFile(file, sectors, buffer, capacity);
    GFS_CloseFile(file);
    if (result >= 0) {
        GFS_SetError(0);
    }
    return result;
}

Sint32 GFS_ReadFile(GfsFile *file, Sint32 sectors, Uint8 *buffer, Sint32 capacity)
{
    Sint32 result, previous, state, amount;

    if (!file) {
        return GFS_SetError(-11);
    }
    result = GFS_StartReadFile(file, sectors, buffer, capacity);
    if (result) {
        return result;
    }
    previous = GFS_SetReadLimit(file, 0x7FFFFFFF);
    result = GFS_WaitRead(file);
    if (result >= 0) {
        GFS_GetReadStatus(file, &state, &amount);
        result = GFS_SetError(0);
        if (result < 0) {
            return result;
        }
    } else {
        amount = GFS_SetError(result);
    }
    if (previous >= 0) {
        GFS_SetReadLimit(file, previous);
    }
    return amount;
}

Sint32 GFS_WaitRead(GfsFile *file)
{
    GfsCdSource *source = &file->reader.source;
    GfsTransfer *transfer = &file->transfer;
    Sint32 flags, result, retries;

    GFS_GetFileAttributes(file, NULL, NULL, NULL, &flags);
    if (flags & 0x40) {
        retries = -1;
    } else {
        retries = 0;
    }
    for (;;) {
        result = GFS_ExecOne(file);
        if (!result || result < 0) {
            break;
        }
        if (transfer->state == GFS_TRANSFER_DONE) {
            if (source->kind || g_gfs_drive_fad < source->play_end || g_gfs_drive_status != 2) {
                break;
            }
        }
        if (!transfer->offset && retries >= 0 && ++retries > 300000) {
            return -22;
        }
    }
    return result;
}
