#include "saturn/gfs_cd.h"

Sint32 g_gfs_drive_fad __attribute__((section(".xbss"))) = 0;
Sint32 g_gfs_drive_status __attribute__((section(".xbss"))) = 0;

Sint32 GFS_PhysicalOffset(const GfsReader *reader, Sint32 sector);
Sint32 GFS_DriveState(Uint32 *fad, Uint32 *report);
Sint32 GFS_SectorSize(Uint32 flags);
Bool GFS_CheckDrive(GfsReader *reader, Sint32 drive, Sint32 *state);
Bool GFS_PlanRead(GfsReader *reader, Sint32 *count, Sint32 *state);

Bool GFS_InitReaderSource(GfsReader *reader, GfsFileInfo *info, Sint32 id)
{
    GfsReader *r = reader;
    Sint32 size;

    if (!info) {
        reader->id = id;
        if (GFS_ReadFileInfo(id, &reader->info))
            return FALSE;
        size = reader->info.size;
    } else {
        size = info->size;
        if (info->flags & 0x80)
            size = (size + 2047) / 2048 * 2048;
        r->id = id;
        r->info.fad = info->fad;
        r->info.size = size;
        r->info.unit = info->unit;
        r->info.gap = info->gap;
        r->info.id = info->id;
        r->info.flags = info->flags;
    }
    /* The library still reads flags through info on the directory-less path
     * (reading byte 11 in the Saturn boot ROM when info is NULL). */
    r->sector_size = GFS_SectorSize(info->flags);
    r->sectors = (Uint32)(size + 2047) / 2048;
    if (!r->sector_size)
        r->sector_slack = 0;
    else
        r->sector_slack = (2048 - size % 2048) % 2048;
    if (!GFS_InitSource(reader))
        return FALSE;
    reader->mode = GFS_READ_MODE_DISC;
    reader->state = GFS_READER_STATE_IDLE;
    reader->requested = reader->queued = 0;
    reader->limit = 0x7FFFFFFF;
    return TRUE;
}

void GFS_RequestCd(GfsReader *reader, Sint32 sectors)
{
    Sint32 available;

    reader->requested = sectors;
    available = GFS_QueryCd(reader, 0x7FFFFFFF, NULL);
    if (available < 0) {
        available = 0;
    }
    if (available >= sectors) {
        reader->queued = sectors;
        reader->state = GFS_READER_STATE_DONE;
    } else {
        reader->queued = available;
    }
}

void GFS_ReaderInfo(GfsReader *reader, Sint32 *id, Sint32 *fad, Sint32 *size,
                    Sint32 *sectors, Sint32 *tail, Sint32 *file, Sint32 *flags)
{
    if (id) {
        *id = reader->id;
    }
    if (fad) {
        *fad = reader->info.fad;
    }
    if (file) {
        *file = reader->info.id;
    }
    if (size) {
        *size = reader->sector_size;
    }
    if (sectors) {
        *sectors = reader->sectors;
    }
    if (flags) {
        *flags = reader->info.flags;
    }
    if (tail) {
        if ((reader->info.flags & 0x18) == 0x18) {
            *tail = 0;
        } else {
            *tail = reader->sector_size - reader->sector_slack;
        }
    }
}

Sint32 GFS_RunReader(GfsReader *reader)
{
    GfsCdSource *source = &reader->source;
    CdcPlay play;
    Uint32 fad, report;
    Sint32 state, count, drive;

    drive = GFS_DriveState(&fad, &report);
    g_gfs_drive_status = drive;
    g_gfs_drive_fad = fad;
    if (!GFS_CheckDrive(reader, drive, &state)) {
        return state;
    }
    if (!GFS_IsSourceLocked(source)) {
        if (!GFS_PlanRead(reader, &count, &state)) {
            return state;
        }
        if (!GFS_LockSource(source)) {
            return 8;
        }
        if (!GFS_SetFilterChannel(source)) {
            return 8;
        }
        play.start.type = CDC_POSITION_FAD;
        play.start.address.fad = source->play_start;
        play.end.type = CDC_POSITION_FAD;
        play.end.address.fad = source->play_end - play.start.address.fad;
        play.mode = CDC_PLAY_MODE_CONTINUE;
        state = GFS_PlayCd(&play, source->channel);
        if (state) {
            return 8;
        }
        reader->queued += count;
        g_gfs_work->play_start = play.start.address.fad;
        g_gfs_work->play_end = source->play_end;
        return 1;
    }
    if ((Sint32)fad >= source->play_end && ((report & 4) || !drive)) {
        GFS_UnlockSource(source);
        if (reader->requested == reader->queued && g_gfs_work->play_end <= (Sint32)fad && drive != 2) {
            g_gfs_work->play_start = g_gfs_work->play_end;
            return 4;
        }
    }
    return 2;
}

void GFS_StopCd(GfsReader *reader, Bool flush)
{
    GfsCdSource *source = &reader->source;
    CdcPosition pos;
    Sint32 fad;

    g_gfs_work->play_start = g_gfs_work->play_end = 0;
    pos.type = CDC_POSITION_END;
    GFS_SeekSource(source, &pos);
    if (flush) {
        GFS_WaitDriveReady();
    }
    GFS_ClearSource(source);
    if (GFS_IsSourceLocked(source)) {
        GFS_UnlockSource(source);
        GFS_DriveState((SaturnUint32Alias *)&fad, NULL);
        if (g_gfs_work->play_end <= fad) {
            g_gfs_work->play_start = g_gfs_work->play_end;
        }
    }
}

Sint32 GFS_ResumeCd(GfsReader *reader)
{
    GfsCdSource *source = &reader->source;
    CdcPlay play;

    if (!GFS_IsSourceLocked(source)) {
        return 8;
    }
    play.start.type = CDC_POSITION_END;
    play.end.type = CDC_POSITION_END;
    play.mode = CDC_PLAY_MODE_REPEAT;
    if (GFS_PlayCd(&play, source->channel)) {
        return 8;
    }
    return 2;
}

Sint32 GFS_TellReader(GfsReader *reader)
{
    return GFS_CurrentSector(&reader->source);
}

Sint32 GFS_SeekReader(GfsReader *reader, Sint32 position)
{
    return GFS_PositionCd(reader, position, FALSE);
}

Sint32 GFS_SeekReaderDrive(GfsReader *reader, Sint32 position)
{
    CdcPosition pos;
    GfsCdSource *source;
    Sint32 result;

    if (GFS_DriveState(NULL, NULL) != GFS_DRIVE_READY || !GFS_LockSource(&reader->source)) {
        return -20;
    }
    source = &reader->source;
    pos.type = CDC_POSITION_FAD;
    pos.address.fad = GFS_PhysicalOffset(reader, position) + reader->info.fad;
    switch (GFS_SeekSource(source, &pos)) {
    case GFS_ERROR_NONE:
        result = GFS_ERROR_NONE;
        break;
    case GFS_ERROR_LOCK:
        result = GFS_ERROR_DRIVE;
        break;
    case GFS_ERROR_CD_READ:
        result = GFS_ERROR_READ;
        break;
    default:
        result = GFS_ERROR_ABORTED;
        break;
    }
    GFS_UnlockSource(&reader->source);
    return result;
}

/* Interleaved files leave a gap between successive file units. */
Sint32 GFS_PhysicalOffset(const GfsReader *reader, Sint32 sector)
{
    Sint32 unit = reader->info.unit;
    Sint32 index;

    if (!unit) {
        return sector;
    } else {
        index = sector / unit;
        return index * (unit + reader->info.gap) + (sector - index * unit);
    }
}

Sint32 GFS_DriveState(Uint32 *fad, Uint32 *report)
{
    CdcStatus drive;
    Uint32 result;

    result = GFS_PollDrive(&drive);
    if (report) {
        *report = result;
    }
    if (fad) {
        *fad = drive.fad;
    }
    if (g_gfs_cd_error == GFS_ERROR_NONE) {
        switch (drive.status & 15) {
        case CDC_STATUS_READY:
        case CDC_STATUS_PLAYING:
            return GFS_DRIVE_READY;
        case CDC_STATUS_NO_DISC:
        case CDC_STATUS_SEEKING:
            return GFS_DRIVE_WAITING;
        case CDC_STATUS_PAUSED:
        case CDC_STATUS_SCAN:
        case CDC_STATUS_STANDBY:
            return GFS_DRIVE_ACTIVE;
        case CDC_STATUS_READ_ERROR:
        case CDC_STATUS_SEEK_ERROR:
        case CDC_STATUS_ERROR:
        default:
            return GFS_DRIVE_ERROR;
        }
    }
    if (g_gfs_cd_error == GFS_ERROR_CD_READ) {
        return GFS_DRIVE_READ_ERROR;
    }
    if (g_gfs_cd_error == GFS_ERROR_CD_SEEK) {
        return GFS_DRIVE_SEEK_ERROR;
    }
    if (g_gfs_cd_error == GFS_ERROR_CD_FATAL) {
        return GFS_DRIVE_ABORTED;
    }
    return GFS_DRIVE_ERROR;
}

Sint32 GFS_SectorSize(Uint32 flags)
{
    Sint32 size;

    if (flags & 0x40) {
        size = 2352;
    } else if (flags & 0x10) {
        if (flags & 8) {
            size = 0;
        } else {
            size = 2324;
        }
    } else {
        size = 2048;
    }
    return size;
}

Bool GFS_CheckDrive(GfsReader *reader, Sint32 drive, Sint32 *state)
{
    GfsCdSource *source = &reader->source;

    switch (drive) {
    case GFS_DRIVE_WAITING:
        *state = reader->state;
        return FALSE;
    case GFS_DRIVE_READY:
        if (!GFS_GetFreeSectors()) {
            *state = GFS_READER_RESULT_NO_SECTORS;
            return FALSE;
        }
        break;
    case GFS_DRIVE_ACTIVE:
        break;
    case GFS_DRIVE_READ_ERROR:
        *state = GFS_READER_RESULT_BUSY;
        return FALSE;
    case GFS_DRIVE_SEEK_ERROR:
        *state = GFS_READER_RESULT_DRIVE;
        return FALSE;
    case GFS_DRIVE_ABORTED:
        *state = GFS_READER_RESULT_ERROR;
        return FALSE;
    case GFS_DRIVE_ERROR:
    default:
        *state = GFS_READER_RESULT_ABORTED;
        return FALSE;
    }
    if (reader->mode != GFS_READ_MODE_STREAM && reader->state == GFS_READER_STATE_IDLE) {
        GFS_ClearSource(source);
        reader->queued = 0;
        g_gfs_work->play_start = g_gfs_work->play_end = 0;
    }
    *state = GFS_READER_RESULT_READY;
    return TRUE;
}

Bool GFS_PlanRead(GfsReader *reader, Sint32 *count, Sint32 *state)
{
    GfsReader *current = reader;
    GfsCdSource *source = &current->source;
    Sint32 first, available;

    *count = current->requested - current->queued;
    *count = *count < current->limit ? *count : current->limit;
    first = current->info.fad + GFS_PhysicalOffset(current, GFS_CurrentSector(source));
    if (current->mode == GFS_READ_MODE_STREAM) {
        available = GFS_QueryCd(current, 0x7FFFFFFF, NULL);
        if (available < 0) {
            available = 0;
        }
        if (available > 0 && first < g_gfs_work->play_start) {
            available -= g_gfs_work->play_start - first;
        }
    } else {
        available = 0;
    }
    if (available >= *count) {
        reader->queued += *count;
        if (reader->requested == reader->queued) {
            *state = GFS_READER_RESULT_COMPLETE;
            g_gfs_work->play_start = g_gfs_work->play_end;
        } else {
            *state = GFS_READER_RESULT_QUEUED;
            g_gfs_work->play_start = first;
        }
        return FALSE;
    }
    *count -= available;
    source->play_start = first;
    source->play_end = current->info.fad +
        GFS_PhysicalOffset(current, *count + GFS_CurrentSector(source) - 1) + 1;
    if (g_gfs_work->play_start <= source->play_start &&
        source->play_start < g_gfs_work->play_end &&
        g_gfs_work->play_start < source->play_end &&
        source->play_end <= g_gfs_work->play_end) {
        g_gfs_work->play_start = source->play_start;
        *state = GFS_READER_RESULT_READY;
        return FALSE;
    }
    return TRUE;
}
