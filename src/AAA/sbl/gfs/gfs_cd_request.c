#include "saturn/gfs_cd.h"

Bool g_gfs_play_pending __attribute__((section(".xbss"))) = 0;

Uint32 GFS_PollDrive(CdcStatus *status);

Sint32 GFS_QueueFilter(Sint32 filter, Sint32 mode, const CdcFilter *key,
                       Sint32 first, Sint32 count)
{
    Sint32 index = g_gfs_cd_work->filter_count;
    Sint32 commands;

    if (g_gfs_cd_work->filter[filter] != GFS_FILE_ACTIVE) {
        return -7;
    }
    if (index >= CDC_SELECTORS) {
        return -8;
    }
    if (g_gfs_cd_work->filter_state == GFS_FILTER_IDLE) {
        g_gfs_cd_work->filter_state = GFS_FILTER_MODE;
    }
    g_gfs_cd_work->settings[index].filter = filter;
    g_gfs_cd_work->settings[index].mode = mode;
    g_gfs_cd_work->settings[index].key = *key;
    g_gfs_cd_work->settings[index].first = first;
    g_gfs_cd_work->settings[index].count = count;
    g_gfs_cd_work->filter_count++;
    GFS_ApplyFilters(&commands);
    return 0;
}

Sint32 GFS_ReadFilter(Sint32 filter, Sint32 *mode, CdcFilter *key)
{
    if (CDC_GetFilterMode(filter, mode)) {
        return -10;
    }
    if (CDC_GetFilterSubheader(filter, key)) {
        return -10;
    }
    GFS_UpdateDriveStatus();
    return 0;
}

Sint32 GFS_ConnectDevice(Sint32 filter, Sint32 channel)
{
    Sint32 commands;

    if (filter != 0xFF && g_gfs_cd_work->filter[filter] != GFS_FILE_ACTIVE) {
        return -7;
    }
    if (g_gfs_cd_work->channel != channel) {
        return -9;
    }
    g_gfs_cd_work->device_state = GFS_DEVICE_REQUESTED;
    g_gfs_cd_work->device_filter = filter;
    GFS_ApplyDevice(&commands);
    return 0;
}

Sint32 GFS_PlayCd(const CdcPlay *play, Sint32 channel)
{
    CdcStatus status;

    if (g_gfs_cd_work->channel != channel) {
        return -9;
    }
    GFS_PollDrive(&status);
    if (g_gfs_cd_error) {
        return g_gfs_cd_error;
    }
    CDC_ClearHirq(~0x14U);
    CDC_Play(play);
    g_gfs_play_pending = TRUE;
    return 0;
}

Sint32 GFS_QueryPartition(Sint32 partition, Sint32 offset, Sint32 limit,
                          Sint32 *sectors, Sint32 *bytes)
{
    Sint32 commands;

    if (g_gfs_cd_work->size_state) {
        return -1;
    }
    g_gfs_cd_work->size_state = GFS_PARTITION_COUNT;
    g_gfs_cd_work->size_partition = partition;
    g_gfs_cd_work->size_offset = offset;
    g_gfs_cd_work->size_limit = limit;
    g_gfs_cd_work->size_progress = 0;
    g_gfs_cd_work->sectors = sectors;
    g_gfs_cd_work->bytes = bytes;
    GFS_CheckPartition(&commands);
    return 0;
}

Sint32 GFS_ReadSectors(Sint32 partition, Sint32 offset, Sint32 count)
{
    Sint32 commands;

    if (g_gfs_cd_work->read_state) {
        return -1;
    }
    if (g_gfs_cd_work->active_partition != -1) {
        return -5;
    }
    g_gfs_cd_work->active_partition = partition;
    g_gfs_cd_work->read_state = GFS_READ_REQUESTED;
    g_gfs_cd_work->read_partition = partition;
    g_gfs_cd_work->read_offset = offset;
    g_gfs_cd_work->read_count = count;
    GFS_StartRead(&commands);
    return 0;
}

Sint32 GFS_EndRead(Sint32 *words)
{
    Sint32 result;

    if (g_gfs_cd_work->active_partition == -1) {
        return -7;
    }
    result = CDC_EndTransfer(words);
    g_gfs_cd_work->active_partition = -1;
    if (result) {
        return -10;
    }
    GFS_UpdateDriveStatus();
    return 0;
}

Sint32 GFS_QueueDelete(Sint32 partition, Sint32 offset, Sint32 count)
{
    Sint32 commands;

    if (g_gfs_cd_work->delete_state)
        return -1;
    if (g_gfs_cd_work->active_partition == partition)
        return -5;
    g_gfs_cd_work->delete_state = GFS_DELETE_REQUESTED;
    g_gfs_cd_work->delete_partition = partition;
    g_gfs_cd_work->delete_offset = offset;
    g_gfs_cd_work->delete_count = count;
    GFS_ApplyDelete(&commands);
    return 0;
}

Bool GFS_CanDeletePartition(Sint32 partition)
{
    if (g_gfs_cd_work->delete_state && g_gfs_cd_work->delete_partition == partition)
        return FALSE;
    return TRUE;
}

/* A play command invalidates the first periodic report. */
Uint32 GFS_PollDrive(CdcStatus *status)
{
    Sint32 result;
    Uint32 flags;
    CdcPosition pos;

    if (g_gfs_play_pending == TRUE) {
        result = -8;
        g_gfs_play_pending = FALSE;
    } else {
        result = CDC_GetPeriodicStatus(status);
    }
    if (result) {
        CDC_GetStatus(status);
    }
    flags = CDC_GetHirq();
    if (flags & 0x20) {
        g_gfs_cd_error = GFS_ERROR_CD_READ;
    } else {
        switch (status->status & 15) {
        case CDC_STATUS_READ_ERROR:
            g_gfs_cd_error = GFS_ERROR_CD_READ;
            break;
        case CDC_STATUS_SEEK_ERROR:
            g_gfs_cd_error = GFS_ERROR_CD_SEEK;
            break;
        case CDC_STATUS_FATAL:
            g_gfs_cd_error = GFS_ERROR_CD_FATAL;
            pos.type = CDC_POSITION_NONE;
            CDC_Seek(&pos);
            GFS_WaitSubcode();
            GFS_WaitSubcode();
            break;
        }
    }
    return flags;
}

Sint32 GFS_SeekCd(const CdcPosition *pos, Sint32 channel)
{
    CdcStatus status;

    if (g_gfs_cd_work->channel != channel) {
        return -9;
    }
    GFS_PollDrive(&status);
    if (g_gfs_cd_error) {
        return g_gfs_cd_error;
    }
    CDC_Seek(pos);
    return 0;
}

Sint32 GFS_QueuePartitionCopy(Sint32 filter, Sint32 partition, Sint32 offset, Sint32 count)
{
    Sint32 commands;

    if (!g_gfs_cd_work->filter[filter] || !g_gfs_cd_work->filter[partition])
        return -7;
    if (g_gfs_cd_work->move_state)
        return -1;
    g_gfs_cd_work->move_state = GFS_MOVE_REQUESTED;
    g_gfs_cd_work->move_filter = filter;
    g_gfs_cd_work->move_partition = partition;
    g_gfs_cd_work->move_offset = offset;
    g_gfs_cd_work->move_count = count;
    GFS_ApplyMove(&commands);
    return 0;
}

Bool GFS_EndMove(void)
{
    if (g_gfs_cd_work->move_state)
        return FALSE;
    return TRUE;
}

Sint32 GFS_GetSectorInfo(Uint32 partition, Sint32 offset, CdcSectorInfo *info)
{
    if (partition >= CDC_SELECTORS) {
        return -6;
    }
    if (!g_gfs_cd_work->partition[partition]) {
        return -7;
    }
    if (CDC_GetSectorInfo(partition, offset, info)) {
        return -10;
    }
    GFS_UpdateDriveStatus();
    return 0;
}

Sint32 GFS_RequestDirectory(Sint32 id, Sint32 filter, Sint32 *count)
{
    Sint32 commands;

    if (g_gfs_cd_work->filter[filter] != 1 || g_gfs_cd_work->partition[filter] != 1) {
        return -5;
    }
    if (g_gfs_cd_work->directory_state) {
        return -1;
    }
    if (id == -1) {
        g_gfs_cd_work->directory_state = GFS_DIRECTORY_CHANGE;
    } else {
        g_gfs_cd_work->directory_state = GFS_DIRECTORY_SCOPE;
    }
    g_gfs_cd_work->directory_id = id;
    g_gfs_cd_work->directory_filter = filter;
    g_gfs_cd_work->file_count = count;
    GFS_ApplyDirectory(&commands);
    return 0;
}

Sint32 GFS_QueueConnection(Sint32 filter, Sint32 match, Sint32 miss)
{
    Sint32 index = g_gfs_cd_work->connection_count;
    Sint32 commands;

    if (filter != 0xFF && filter != -2 && (Uint32)filter >= CDC_SELECTORS) {
        return -6;
    }
    if ((Uint32)match >= CDC_SELECTORS) {
        return -6;
    }
    if (miss != 0xFF && miss != -2 && (Uint32)miss >= CDC_SELECTORS) {
        return -6;
    }
    if (filter != 0xFF && filter != -2 && g_gfs_cd_work->filter[filter] != 1) {
        return -7;
    }
    if (miss != 0xFF && miss != -2 && g_gfs_cd_work->filter[miss] != 1) {
        return -7;
    }
    if (g_gfs_cd_work->partition[match] != 1) {
        return -7;
    }
    if (index >= CDC_SELECTORS) {
        return -8;
    }
    if (!g_gfs_cd_work->connection_state) {
        g_gfs_cd_work->connection_state = GFS_CONNECTION_REQUESTED;
    }
    g_gfs_cd_work->connections[index].filter = filter;
    g_gfs_cd_work->connections[index].match = match;
    g_gfs_cd_work->connections[index].miss = miss;
    g_gfs_cd_work->connection_count++;
    GFS_ApplyConnections(&commands);
    return 0;
}

Sint32 GFS_ReadFileInfo(Sint32 id, GfsFileInfo *info)
{
    Sint32 first, count, last;

    if (CDC_GetFileScope(&first, &count, &last)) {
        return -11;
    }
    if (id < first || first + count <= id) {
        if (CDC_ReadDirectory(CDC_SELECTORS - 1, id)) {
            return -11;
        }
        while (!GFS_TestHirq(CDC_HIRQ_EFLS)) {
        }
        if (CDC_GetFileScope(&first, &count, &last)) {
            return -11;
        }
        if (id < first && first + count <= id) {
            return -11;
        }
    }
    if (CDC_GetFileInfo(id, info)) {
        return -11;
    }
    if (info->flags & 2) {
        info->flags |= 0x80;
    }
    if (last && first + count - 1 == id) {
        info->flags |= 1;
    }
    GFS_UpdateDriveStatus();
    return 0;
}

Sint32 GFS_GetFreeSectors(void)
{
    Sint32 capacity, partitions, free_sectors;

    if (CDC_GetBufferSize(&capacity, &partitions, &free_sectors)) {
        return -10;
    }
    GFS_UpdateDriveStatus();
    return free_sectors;
}
