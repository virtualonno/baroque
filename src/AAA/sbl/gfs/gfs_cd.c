#include "saturn/gfs_cd.h"

Bool GFS_TestHirq(Uint32 mask)
{
    return (mask & CDC_GetHirq()) != 0;
}

void GFS_ResetCdServer(void)
{
    Sint32 i;

    for (i = 0; i < CDC_SELECTORS - 1; i++) {
        g_gfs_cd_work->partition[i] = GFS_FILE_INACTIVE;
        g_gfs_cd_work->filter[i] = GFS_FILE_INACTIVE;
    }
    g_gfs_cd_work->locked = FALSE;
    g_gfs_cd_work->active_partition = -1;
    g_gfs_cd_work->channel = -1;
    g_gfs_cd_work->timeout = GFS_ERROR_NONE;
    g_gfs_cd_work->subcode = NULL;
    g_gfs_cd_work->user_data = NULL;
    g_gfs_cd_work->filter_count = GFS_ERROR_NONE;
    g_gfs_cd_work->filter_state = GFS_FILTER_IDLE;
    g_gfs_cd_work->device_state = GFS_DEVICE_IDLE;
    g_gfs_cd_work->size_state = GFS_PARTITION_IDLE;
    g_gfs_cd_work->read_state = GFS_READ_IDLE;
    g_gfs_cd_work->delete_state = GFS_DELETE_IDLE;
    g_gfs_cd_work->move_state = GFS_MOVE_IDLE;
    g_gfs_cd_work->directory_state = GFS_DIRECTORY_IDLE;
    g_gfs_cd_work->connection_count = GFS_ERROR_NONE;
    g_gfs_cd_work->connection_state = GFS_CONNECTION_IDLE;
}

void GFS_UpdateDriveStatus(void)
{
    CdcStatus status;

    CDC_GetLastStatus(&status);
    g_gfs_cd_work->drive.status = status.status;
}

void GFS_SetSubcodeCallback(void (*callback)(void *), void *data)
{
    g_gfs_cd_work->subcode = callback;
    g_gfs_cd_work->user_data = data;
}

Bool GFS_CheckSubcode(void)
{
    if (CDC_GetHirq() & CDC_HIRQ_SCDQ) {
        return TRUE;
    }
    return FALSE;
}

void GFS_ClearSubcode(void)
{
    CDC_ClearHirq(~CDC_HIRQ_SCDQ);
}

Sint32 GFS_WaitSubcode(void)
{
    Sint32 retry;

    for (retry = 0; retry < 0x5F34; retry++) {
        if (GFS_CheckSubcode() == TRUE) {
            GFS_ClearSubcode();
            return 0;
        }
    }
    return 1;
}

void GFS_WaitDriveReady(void)
{
    CdcStatus status;
    Sint32 retry = 0;

    do {
        GFS_PollDrive(&status);
        if ((status.status & 15) == CDC_STATUS_READY ||
            (status.status & 15) == CDC_STATUS_PLAYING) {
            break;
        }
        if (g_gfs_cd_error) {
            break;
        }
    } while (++retry <= 0x69CB4);
}
