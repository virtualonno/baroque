#include "saturn/gfs.h"

Sint32 g_gfs_exec_busy __attribute__((section(".xbss"))) = 0;

Sint32 GFS_StartReadFile(GfsFile *file, Sint32 sectors, Uint8 *buffer, Sint32 capacity)
{
    GfsReader *reader;
    GfsTransfer *transfer;
    Sint32 count, flags;
    Bool started = FALSE;

    if (!file) {
        return GFS_SetError(-11);
    }
    reader = &file->reader;
    transfer = &file->transfer;
    count = reader->sectors - GFS_TellFile(file);
    if (count > sectors) {
        count = sectors;
    }
    if (count < 0) {
        return GFS_SetError(-17);
    }
    if (!file->state) {
        GFS_RequestRead(reader, count);
        started = TRUE;
    }
    file->state = GFS_TRANSFER_STATE_REQUESTED;
    GFS_GetFileAttributes(file, NULL, NULL, NULL, &flags);
    if (flags & 0x40) {
        GFS_RequestTransfer(transfer, 0);
        GFS_SetTransferBuffer(transfer, NULL, 0, 1);
    } else if (!transfer->state || transfer->state == GFS_TRANSFER_DONE) {
        GFS_RequestTransfer(transfer, count);
        GFS_SetTransferBuffer(transfer, buffer, capacity, 1);
        GFS_EnableTransfer(transfer);
        started = TRUE;
    }
    if (!started) {
        return GFS_SetError(-16);
    }
    GFS_QueueFile(file);
    file->active = GFS_FILE_ACTIVE;
    return GFS_SetError(0);
}

Sint32 GFS_StartPrefetch(GfsFile *file, Sint32 sectors)
{
    GfsReader *reader;
    Sint32 count;

    if (!file) {
        return GFS_SetError(-11);
    }
    reader = &file->reader;
    if (file->state) {
        return GFS_SetError(-16);
    }
    count = reader->sectors - GFS_TellFile(file);
    if (count > sectors) {
        count = sectors;
    }
    GFS_RequestRead(reader, count);
    file->state = GFS_TRANSFER_STATE_ACTIVE;
    file->active = GFS_FILE_ACTIVE;
    GFS_QueueFile(file);
    return GFS_SetError(0);
}

Bool GFS_IsComplete(GfsFile *file)
{
    if (!file) {
        GFS_SetError(-11);
        return TRUE;
    }
    if (GFS_SetError(0) < 0) {
        return TRUE;
    }
    return file->active == GFS_FILE_INACTIVE;
}

Sint32 GFS_StopRead(GfsFile *file)
{
    Sint32 position, result;
    Bool flush;

    if (!file) {
        return GFS_SetError(-11);
    }
    file->state = GFS_TRANSFER_STATE_IDLE;
    file->active = GFS_FILE_INACTIVE;
    GFS_UnqueueFile(file);
    if (!GFS_ReadMode(file)) {
        flush = FALSE;
    } else {
        flush = TRUE;
    }
    GFS_StopFile(file, flush);
    position = GFS_TellFile(file);
    result = GFS_SetError(0);
    if (result < 0) {
        return result;
    }
    return position;
}

void GFS_GetReadStatus(GfsFile *file, Sint32 *state, Sint32 *amount)
{
    GfsTransfer *transfer;
    Sint32 flags;

    if (!file) {
        GFS_SetError(-11);
    } else {
        transfer = &file->transfer;
        *state = file->state;
        GFS_GetFileAttributes(file, NULL, NULL, NULL, &flags);
        if (flags & 0x40) {
            *amount = 0;
        } else if (file->state == GFS_TRANSFER_STATE_ACTIVE) {
            *amount = GFS_QueryAll(file);
        } else {
            *amount = transfer->offset;
        }
    }
    GFS_SetError(0);
}

Sint32 GFS_ResumeFile(GfsFile *file)
{
    GfsReader *reader = &file->reader;

    if (file->reader.source.kind == GFS_SOURCE_DISC && GFS_ResumeCd(reader) == 2) {
        file->active = GFS_FILE_ACTIVE;
    }
    return file->active;
}

Sint32 GFS_ExecOne(GfsFile *file)
{
    Sint32 result, status;

    if (!file) {
        return GFS_SetError(-11);
    }
    if (file->active) {
        if (g_gfs_exec_busy == GFS_EXEC_BUSY) {
            GFS_PollRequestedCopy(file, &status);
            if (g_gfs_exec_busy == GFS_EXEC_BUSY) {
                return file->active;
            }
        }
        if (file->active == GFS_FILE_SUSPENDED) {
            return GFS_ResumeFile(file);
        }
        result = GFS_PollReader(file);
        if (result < 0) {
            return result;
        }
        if (file->reader.state && GFS_PollCopy(file) == GFS_TRANSFER_DONE) {
            result = GFS_PollReader(file);
            if (result < 0) {
                return result;
            }
            if (GFS_ReaderDone(file)) {
                file->state = GFS_TRANSFER_STATE_IDLE;
                file->active = GFS_FILE_INACTIVE;
                GFS_UnqueueFile(file);
            }
        }
    }
    result = GFS_SetError(0);
    if (result < 0) {
        return result;
    }
    return file->active;
}

Sint32 GFS_ExecServer(GfsFile **first)
{
    GfsQueue *queue = &g_gfs_work->queue;
    Sint32 i, result = 0;

    if (!queue->count) {
        *first = NULL;
        return 0;
    }
    for (i = 0; i < queue->count; i++) {
        result = GFS_ExecOne(queue->file[i]);
        if (result < 0) {
            break;
        }
        if (!result) {
            i--;
        }
    }
    *first = queue->file[0];
    if (result == -20 && i > 0) {
        return 1;
    }
    return result;
}

Sint32 GFS_SetReadMode(GfsFile *file, Sint32 value)
{
    Sint32 flags, previous, result;

    if (!file) {
        return GFS_SetError(-11);
    }
    GFS_GetFileAttributes(file, NULL, NULL, NULL, &flags);
    if (flags & 0x40) {
        return -17;
    }
    previous = file->reader.mode;
    file->reader.mode = value;
    result = GFS_SetError(0);
    if (result < 0) {
        return result;
    }
    return previous;
}

Sint32 GFS_SetTransfer(GfsFile *file, Sint32 value)
{
    Sint32 flags, previous, result;

    if (!file) {
        return GFS_SetError(-11);
    }
    GFS_GetFileAttributes(file, NULL, NULL, NULL, &flags);
    if (flags & 0x40) {
        return -17;
    }
    previous = GFS_SetTransferMode(&file->transfer, value);
    result = GFS_SetError(0);
    if (result < 0) {
        return result;
    }
    return previous;
}

Sint32 GFS_SetReadLimit(GfsFile *file, Sint32 value)
{
    Sint32 flags, previous, result;

    if (!file) {
        return GFS_SetError(-11);
    }
    GFS_GetFileAttributes(file, NULL, NULL, NULL, &flags);
    if (flags & 0x40) {
        return -17;
    }
    previous = file->reader.limit;
    file->reader.limit = value;
    result = GFS_SetError(0);
    if (result < 0) {
        return result;
    }
    return previous;
}

Sint32 GFS_SetTransferLimit(GfsFile *file, Sint32 value)
{
    Sint32 flags, previous, result;

    if (!file) {
        return GFS_SetError(-11);
    }
    GFS_GetFileAttributes(file, NULL, NULL, NULL, &flags);
    if (flags & 0x40) {
        return -17;
    }
    previous = GFS_SetMaxSectors(&file->transfer, value);
    result = GFS_SetError(0);
    if (result < 0) {
        return result;
    }
    return previous;
}

void GFS_SetTransferCallback(GfsFile *file, GfsTransferCallback callback)
{
    if (!file) {
        GFS_SetError(-11);
        return;
    }
    GFS_SetTransferBuffer(&file->transfer, NULL, 0xFFFFF, 2048);
    GFS_SetTransferMode(&file->transfer, GFS_TRANSFER_USER);
    GFS_SetCopyCallback(file, callback, file);
}

Uint8 *GFS_GetSourceData(GfsFile *file, Sint32 *step)
{
    GfsTransfer *transfer;
    GfsCdSource *source;
    GfsBlock *block;

    if (!file) {
        GFS_SetError(-11);
        return NULL;
    }
    transfer = &file->transfer;
    block = transfer->source;
    source = &file->reader.source;
    if (!file->reader.source.kind) {
        GFS_BeginCdBlock(block, source);
    }
    *step = block->step;
    return block->data;
}

Sint32 GFS_SeekDrive(GfsFile *file)
{
    GfsReader *reader;
    Sint32 result;

    if (!file) {
        return GFS_SetError(-11);
    }
    reader = &file->reader;
    if (!file->reader.source.kind) {
        result = GFS_SeekReaderDrive(reader, GFS_TellFile(file));
        if (result) {
            return GFS_SetError(result);
        }
        g_gfs_work->reading = file;
    }
    return GFS_SetError(0);
}
