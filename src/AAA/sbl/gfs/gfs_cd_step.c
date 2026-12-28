#include "saturn/gfs_cd.h"

/* A busy CD block leaves the first unfinished filter at the head of
 * the queue. Its state records which part of the setting to retry. */
Sint32 GFS_ApplyFilters(Sint32 *commands)
{
    Sint32 i, j;

    for (i = 0; i < g_gfs_cd_work->filter_count; i++) {
        if (g_gfs_cd_work->filter_state == GFS_FILTER_MODE) {
            if (CDC_SetFilterMode(g_gfs_cd_work->settings[i].filter,
                                  g_gfs_cd_work->settings[i].mode)) {
                break;
            }
            GFS_UpdateDriveStatus();
            (*commands)++;
            g_gfs_cd_work->filter_state = GFS_FILTER_SUBHEADER;
        }
        if (g_gfs_cd_work->filter_state == GFS_FILTER_SUBHEADER) {
            if (CDC_SetFilterSubheader(g_gfs_cd_work->settings[i].filter,
                                       &g_gfs_cd_work->settings[i].key)) {
                break;
            }
            GFS_UpdateDriveStatus();
            (*commands)++;
            if (g_gfs_cd_work->settings[i].count) {
                g_gfs_cd_work->filter_state = GFS_FILTER_RANGE;
            } else {
                g_gfs_cd_work->filter_state = GFS_FILTER_MODE;
            }
        }
        if (g_gfs_cd_work->filter_state == GFS_FILTER_RANGE) {
            if (CDC_SetFilterRange(g_gfs_cd_work->settings[i].filter,
                                   g_gfs_cd_work->settings[i].first,
                                   g_gfs_cd_work->settings[i].count)) {
                break;
            }
            GFS_UpdateDriveStatus();
            (*commands)++;
            g_gfs_cd_work->filter_state = GFS_FILTER_MODE;
        }
    }
    if (i >= g_gfs_cd_work->filter_count) {
        g_gfs_cd_work->filter_count = GFS_ERROR_NONE;
    } else {
        for (j = 0; i < g_gfs_cd_work->filter_count; i++, j++) {
            g_gfs_cd_work->settings[j] = g_gfs_cd_work->settings[i];
        }
        g_gfs_cd_work->filter_count = j;
    }
    if (GFS_TestHirq(CDC_HIRQ_ESEL) && !g_gfs_cd_work->filter_count) {
        g_gfs_cd_work->filter_state = GFS_FILTER_IDLE;
    }
    return g_gfs_cd_work->filter_count;
}

Sint32 GFS_ApplyDevice(Sint32 *commands)
{
    Sint32 result;

    if (g_gfs_cd_work->device_state == GFS_DEVICE_REQUESTED) {
        result = CDC_SetDeviceConnection(g_gfs_cd_work->device_filter);
        (*commands)++;
        if (!result) {
            g_gfs_cd_work->device_state = GFS_DEVICE_CONNECTED;
        }
        GFS_UpdateDriveStatus();
    }
    if (g_gfs_cd_work->device_state == GFS_DEVICE_CONNECTED && GFS_TestHirq(CDC_HIRQ_ESEL)) {
        g_gfs_cd_work->device_state = GFS_DEVICE_IDLE;
    }
    return g_gfs_cd_work->device_state;
}

Sint32 GFS_CheckPartition(Sint32 *commands)
{
    Sint32 sectors, words, result;

    if (g_gfs_cd_work->size_state == GFS_PARTITION_COUNT) {
        CDC_GetSectorCount(g_gfs_cd_work->size_partition, &sectors);
        GFS_UpdateDriveStatus();
        (*commands)++;
        sectors -= g_gfs_cd_work->size_offset;
        sectors = sectors <= g_gfs_cd_work->size_limit ? sectors :
                  g_gfs_cd_work->size_limit;
        *g_gfs_cd_work->sectors = sectors;
        if (!g_gfs_cd_work->bytes) {
            g_gfs_cd_work->size_state = GFS_PARTITION_IDLE;
            return GFS_ERROR_NONE;
        }
        if (sectors <= 0) {
            g_gfs_cd_work->size_state = GFS_PARTITION_IDLE;
            *g_gfs_cd_work->bytes = GFS_ERROR_NONE;
            return 0;
        }
        g_gfs_cd_work->size_state = GFS_PARTITION_SIZE;
    }
    if (g_gfs_cd_work->size_state == GFS_PARTITION_SIZE) {
        if (g_gfs_cd_work->active_partition != -1) {
            return 2;
        }
        g_gfs_cd_work->active_partition = g_gfs_cd_work->size_partition;
        result = CDC_CalcActualSize(g_gfs_cd_work->size_partition,
                                    g_gfs_cd_work->size_offset,
                                    *g_gfs_cd_work->sectors);
        if (result) {
            return 2;
        }
        GFS_UpdateDriveStatus();
        (*commands)++;
        g_gfs_cd_work->size_state = GFS_PARTITION_COMPLETE;
    }
    if (g_gfs_cd_work->size_state == GFS_PARTITION_COMPLETE) {
        result = CDC_GetActualSize(&words);
        if (result) {
            return 1;
        }
        GFS_UpdateDriveStatus();
        (*commands)++;
        g_gfs_cd_work->size_state = GFS_PARTITION_IDLE;
        *g_gfs_cd_work->bytes = words * 2;
        g_gfs_cd_work->active_partition = -1;
        return 0;
    }
    return 1;
}

Sint32 GFS_StartRead(Sint32 *commands)
{
    Sint32 result;

    if (g_gfs_cd_work->read_state == GFS_READ_REQUESTED) {
        result = CDC_GetSectorData(g_gfs_cd_work->read_partition,
                                   g_gfs_cd_work->read_offset,
                                   g_gfs_cd_work->read_count);
        if (result) {
            return 1;
        }
        GFS_UpdateDriveStatus();
        (*commands)++;
        g_gfs_cd_work->read_state = GFS_READ_READY;
    }
    if (g_gfs_cd_work->read_state == GFS_READ_READY) {
        result = CDC_WaitDataReady(FALSE);
        if (result) {
            return 1;
        }
        g_gfs_cd_work->read_state = GFS_READ_IDLE;
        return GFS_ERROR_NONE;
    }
    return 1;
}

Sint32 GFS_ApplyDelete(Sint32 *commands)
{
    Sint32 result, pending = 1;

    if (g_gfs_cd_work->delete_state == GFS_DELETE_REQUESTED) {
        if (g_gfs_cd_work->delete_offset == 0 && g_gfs_cd_work->delete_count == -1) {
            result = CDC_ResetSelector(0, g_gfs_cd_work->delete_partition);
            if (result) {
                return pending;
            }
            GFS_UpdateDriveStatus();
            (*commands)++;
            g_gfs_cd_work->delete_state = GFS_DELETE_RESET;
        } else if (g_gfs_cd_work->delete_count == 0) {
            pending = 0;
        } else {
            g_gfs_cd_work->delete_state = GFS_DELETE_COPYING;
        }
    }
    if (g_gfs_cd_work->delete_state == GFS_DELETE_COPYING) {
        result = CDC_DeleteSectorData(g_gfs_cd_work->delete_partition,
                                      g_gfs_cd_work->delete_offset,
                                      g_gfs_cd_work->delete_count);
        (*commands)++;
        if (!result) {
            g_gfs_cd_work->delete_state = GFS_DELETE_WAITING;
            GFS_UpdateDriveStatus();
        }
    }
    if (g_gfs_cd_work->delete_state == GFS_DELETE_WAITING && GFS_TestHirq(CDC_HIRQ_EHST)) {
        pending = 0;
    }
    if (g_gfs_cd_work->delete_state == GFS_DELETE_RESET && GFS_TestHirq(CDC_HIRQ_ESEL)) {
        pending = 0;
    }
    if (pending == 1) {
        return pending;
    }
    CDC_ClearHirq(~8U);
    g_gfs_cd_work->delete_state = GFS_DELETE_IDLE;
    return GFS_ERROR_NONE;
}

/* Move through an unfiltered selector, then restore its original mode. */
Sint32 GFS_ApplyMove(Sint32 *commands)
{
    Sint32 result;

    if (g_gfs_cd_work->move_state == GFS_MOVE_REQUESTED) {
        CDC_GetFilterMode(g_gfs_cd_work->move_filter, &g_gfs_cd_work->saved_mode);
        (*commands)++;
        GFS_UpdateDriveStatus();
        result = CDC_SetFilterMode(g_gfs_cd_work->move_filter, 0);
        if (result) {
            return 1;
        }
        GFS_UpdateDriveStatus();
        (*commands)++;
        g_gfs_cd_work->move_state = GFS_MOVE_COPYING;
    }
    if (g_gfs_cd_work->move_state == GFS_MOVE_COPYING) {
        result = CDC_MoveSectorData(g_gfs_cd_work->move_partition, g_gfs_cd_work->move_offset,
                               g_gfs_cd_work->move_count, g_gfs_cd_work->move_filter);
        if (result) {
            return 1;
        }
        GFS_UpdateDriveStatus();
        (*commands)++;
        g_gfs_cd_work->move_state = GFS_MOVE_WAITING;
    }
    if (g_gfs_cd_work->move_state == GFS_MOVE_WAITING && GFS_TestHirq(CDC_HIRQ_ECPY)) {
        g_gfs_cd_work->move_state = GFS_MOVE_RESTORE;
    }
    if (g_gfs_cd_work->move_state == GFS_MOVE_RESTORE) {
        result = CDC_SetFilterMode(g_gfs_cd_work->move_filter, g_gfs_cd_work->saved_mode);
        if (result) {
            return 1;
        }
        (*commands)++;
        g_gfs_cd_work->move_state = GFS_MOVE_COMPLETE;
    }
    if (g_gfs_cd_work->move_state == GFS_MOVE_COMPLETE && GFS_TestHirq(CDC_HIRQ_ESEL) == TRUE) {
        g_gfs_cd_work->move_state = GFS_MOVE_IDLE;
    }
    return g_gfs_cd_work->move_state;
}

Sint32 GFS_ApplyDirectory(Sint32 *commands)
{
    CdcStatus status;
    Sint32 first, count, last, result;

    if (g_gfs_cd_work->directory_state == GFS_DIRECTORY_SCOPE) {
        result = CDC_GetFileScope(&first, &count, &last);
        if (result) {
            g_gfs_cd_work->directory_state = GFS_DIRECTORY_IDLE;
            *g_gfs_cd_work->file_count = -1;
            return -11;
        }
        (*commands)++;
        if ((Uint16)g_gfs_cd_work->directory_id <= 1 ||
            (first <= g_gfs_cd_work->directory_id && g_gfs_cd_work->directory_id < first + count)) {
            g_gfs_cd_work->directory_state = GFS_DIRECTORY_CHANGE;
        } else {
            result = CDC_ReadDirectory(CDC_SELECTORS - 1, g_gfs_cd_work->directory_id);
            if (result) {
                g_gfs_cd_work->directory_state = GFS_DIRECTORY_IDLE;
                *g_gfs_cd_work->file_count = -1;
                return -11;
            }
            (*commands)++;
            g_gfs_cd_work->directory_state = GFS_DIRECTORY_WAITING;
        }
    }
    if (g_gfs_cd_work->directory_state == GFS_DIRECTORY_WAITING && GFS_TestHirq(CDC_HIRQ_EFLS)) {
        result = CDC_GetFileScope(&first, &count, &last);
        if (result ||
            (g_gfs_cd_work->directory_id < first && first + count <= g_gfs_cd_work->directory_id)) {
            g_gfs_cd_work->directory_state = GFS_DIRECTORY_IDLE;
            *g_gfs_cd_work->file_count = -1;
            return -11;
        }
        g_gfs_cd_work->directory_state = GFS_DIRECTORY_CHANGE;
    }
    if (g_gfs_cd_work->directory_state == GFS_DIRECTORY_CHANGE) {
        GFS_PollDrive(&status);
        if (g_gfs_cd_error) {
            return g_gfs_cd_error;
        }
        result = CDC_ChangeDirectory(g_gfs_cd_work->directory_filter, g_gfs_cd_work->directory_id);
        if (result) {
            return 1;
        }
        GFS_UpdateDriveStatus();
        (*commands)++;
        g_gfs_cd_work->directory_state = GFS_DIRECTORY_READ;
    }
    if (g_gfs_cd_work->directory_state == GFS_DIRECTORY_READ && GFS_TestHirq(CDC_HIRQ_EFLS)) {
        g_gfs_cd_work->directory_state = GFS_DIRECTORY_IDLE;
        result = CDC_GetFileScope(&first, &count, &last);
        if (result) {
            g_gfs_cd_work->directory_state = GFS_DIRECTORY_IDLE;
            *g_gfs_cd_work->file_count = -1;
            return -11;
        }
        *g_gfs_cd_work->file_count = count;
    }
    return g_gfs_cd_work->directory_state;
}

Sint32 GFS_ApplyConnections(Sint32 *commands)
{
    Sint32 i, j, match, miss, flags, result;

    for (i = 0; i < g_gfs_cd_work->connection_count; i++) {
        if (g_gfs_cd_work->connections[i].match == -2) {
            flags = 0;
            match = 0xFF;
        } else {
            flags = 1;
            match = g_gfs_cd_work->connections[i].match;
        }
        if (g_gfs_cd_work->connections[i].miss == -2) {
            miss = 0xFF;
        } else {
            flags |= 2;
            miss = g_gfs_cd_work->connections[i].miss;
        }
        result = CDC_SetFilterConnection(g_gfs_cd_work->connections[i].filter, flags, match, miss);
        if (result) {
            break;
        }
        GFS_UpdateDriveStatus();
        (*commands)++;
    }
    if (i >= g_gfs_cd_work->connection_count) {
        g_gfs_cd_work->connection_count = GFS_ERROR_NONE;
    } else {
        for (j = 0; i < g_gfs_cd_work->connection_count; i++, j++) {
            g_gfs_cd_work->connections[j].filter = g_gfs_cd_work->connections[i].filter;
            g_gfs_cd_work->connections[j].match = g_gfs_cd_work->connections[i].match;
            g_gfs_cd_work->connections[j].miss = g_gfs_cd_work->connections[i].miss;
        }
        g_gfs_cd_work->connection_count = j;
    }
    if (GFS_TestHirq(CDC_HIRQ_ESEL) && !g_gfs_cd_work->connection_count) {
        g_gfs_cd_work->connection_state = GFS_CONNECTION_IDLE;
    }
    return g_gfs_cd_work->connection_count;
}
