#include "saturn/gfs.h"

Sint32 GFS_PollReader(GfsFile *file)
{
    GfsReader *reader = &file->reader;
    Sint32 state;
    GfsAccessFn run;
    GfsAccess *access;

    if (reader->state == GFS_READER_STATE_DONE) {
        return GFS_READER_STATE_DONE;
    }
    if (g_gfs_work->reading && g_gfs_work->reading != file) {
        return 7;
    }
    access = &g_gfs_work->access[reader->source.kind];
    run = access->run;
    state = run(reader);
    if (state == GFS_READER_STATE_ACTIVE) {
        g_gfs_work->reading = file;
    } else if (state == GFS_READER_STATE_DONE && g_gfs_work->reading == file) {
        g_gfs_work->reading = NULL;
        g_gfs_work->play_start = g_gfs_work->play_end = 0;
    }
    reader->state = state;
    return GFS_SetReaderError(file, state);
}

Sint32 GFS_PollCopy(GfsFile *file)
{
    Sint32 flags, copied, result;

    if (g_gfs_work->copying != file && g_gfs_work->copying != NULL) {
        return 1;
    }
    GFS_GetFileAttributes(file, NULL, NULL, NULL, &flags);
    if (flags & 0x40) {
        return GFS_TRANSFER_DONE;
    }
    if (!GFS_RemainingBytes(&file->transfer)) {
        result = GFS_CheckTransferRequest(file);
    } else {
        result = GFS_PollTransferMode(file, &copied);
    }
    if (result == GFS_TRANSFER_DONE) {
        if (g_gfs_work->copying == file) {
            g_gfs_work->copying = NULL;
        }
    } else if (!g_gfs_work->copying) {
        g_gfs_work->copying = file;
    }
    return result;
}
