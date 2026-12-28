#include "saturn/gfs_cd.h"
#include "saturn/gfs.h"

Sint32 g_gfs_cd_error __attribute__((section(".xbss"))) = 0;

GfsFile *GFS_AllocHandle(void)
{
    GfsFile *file = g_gfs_work->files;
    Sint32 i;

    for (i = 0; i < g_gfs_work->capacity; i++, file++) {
        if (!file->in_use) {
            break;
        }
    }
    if (i != g_gfs_work->capacity) {
        file->in_use = TRUE;
        return file;
    }
    return NULL;
}

void GFS_FreeHandle(GfsFile *file)
{
    file->in_use = FALSE;
}

void GFS_StopFile(GfsFile *file, Bool flush)
{
    GfsReader *reader = &file->reader;
    GfsAccess *access;
    Sint32 kind;

    if (g_gfs_work->copying == file) {
        g_gfs_work->copying = NULL;
        GFS_WaitTransferIdle(file, -1);
    }
    kind = file->reader.source.kind;
    if (g_gfs_work->reading == file ||
        (kind && !g_gfs_work->reading)) {
        g_gfs_work->reading = NULL;
        access = &g_gfs_work->access[kind];
        access->stop(reader, flush);
        reader->state = GFS_READER_STATE_IDLE;
        reader->queued = 0;
    }
}

Sint32 GFS_SetError(Sint32 code)
{
    GfsError *error;

    switch (g_gfs_cd_error) {
    case GFS_ERROR_NONE:
        break;
    case GFS_ERROR_CD_READ:
        code = GFS_ERROR_READ;
        break;
    case GFS_ERROR_CD_SEEK:
        code = GFS_ERROR_SEEK;
        break;
    case GFS_ERROR_CD_FATAL:
        code = GFS_ERROR_FATAL;
        break;
    }
    error = &g_gfs_work->error;
    error->code = code;
    if (code && error->callback) {
        error->callback(error->user_data, code);
    }
    return code;
}

Sint32 GFS_FindQueued(GfsFile *file)
{
    GfsQueue *queue = &g_gfs_work->queue;
    Sint32 i;

    for (i = 0; i < queue->count; i++) {
        if (file == queue->file[i]) {
            break;
        }
    }
    if (i == queue->count) {
        i = -1;
    }
    return i;
}

void GFS_QueueFile(GfsFile *file)
{
    GfsQueue *queue;

    if (GFS_FindQueued(file) == -1) {
        queue = &g_gfs_work->queue;
        queue->file[queue->count] = file;
        queue->count++;
    }
}

void GFS_UnqueueFile(GfsFile *file)
{
    GfsQueue *queue;
    Sint32 i;
    Sint32 remaining;

    if (file != NULL) {
        i = GFS_FindQueued(file);
        if (i != -1) {
            queue = &g_gfs_work->queue;
            remaining = --queue->count;
            for (; i < remaining; i++) {
                queue->file[i] = queue->file[i + 1];
            }
            queue->file[i] = NULL;
        }
    }
}

GfsFile *GFS_InitFileReader(GfsFile *file, GfsFileInfo *info, Sint32 id)
{
    if (!file)
        return NULL;
    GFS_InitTransfer(&file->transfer);
    if (!GFS_InitReaderSource(&file->reader, info, id))
        return NULL;
    file->state = GFS_FILE_STATE_IDLE;
    file->active = FALSE;
    return file;
}
