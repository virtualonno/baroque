#include "saturn/gfs_cd.h"

Bool GFS_CdIdle(Sint32 command);
Sint32 GFS_StepCdCommand(Sint32 command, Sint32 *commands);

Sint32 GFS_RunCdServer(void)
{
    Sint32 commands = 0;
    Sint32 pending = 0;
    Sint32 i, result;

    if (g_gfs_cd_work->timeout && --g_gfs_cd_work->timeout <= 0) {
        GFS_ResetCdServer();
        return 3;
    }
    GFS_PollDrive(&g_gfs_cd_work->drive);
    if (g_gfs_cd_error) {
        return 2;
    }
    if (GFS_TestHirq(CDC_HIRQ_SCDQ) == TRUE) {
        CDC_ClearHirq(~CDC_HIRQ_SCDQ);
        if (g_gfs_cd_work->subcode) {
            g_gfs_cd_work->subcode(g_gfs_cd_work->user_data);
        }
    }
    for (i = 0; i < 8; i++) {
        if (!GFS_CdIdle(i)) {
            result = GFS_StepCdCommand(i, &commands);
            if (result < 0) {
                return result;
            }
            pending += result;
            if (commands > 30) {
                return 1;
            }
        }
    }
    return pending > 0;
}

Bool GFS_CdIdle(Sint32 command)
{
    Sint32 state = GFS_CD_STATE_IDLE;

    switch (command) {
    case GFS_CD_CMD_FILTER:
        state = g_gfs_cd_work->filter_state;
        break;
    case GFS_CD_CMD_DEVICE:
        state = g_gfs_cd_work->device_state;
        break;
    case GFS_CD_CMD_PARTITION:
        state = g_gfs_cd_work->size_state;
        break;
    case GFS_CD_CMD_READ:
        state = g_gfs_cd_work->read_state;
        break;
    case GFS_CD_CMD_DELETE:
        state = g_gfs_cd_work->delete_state;
        break;
    case GFS_CD_CMD_MOVE:
        state = g_gfs_cd_work->move_state;
        break;
    case GFS_CD_CMD_CONNECTION:
        state = g_gfs_cd_work->connection_state;
        break;
    case GFS_CD_CMD_DIRECTORY:
        state = g_gfs_cd_work->directory_state;
        break;
    }
    return state == GFS_CD_STATE_IDLE;
}

Sint32 GFS_StepCdCommand(Sint32 command, Sint32 *commands)
{
    switch (command) {
    case GFS_CD_CMD_FILTER:
        return GFS_ApplyFilters(commands);
    case GFS_CD_CMD_DEVICE:
        return GFS_ApplyDevice(commands);
    case GFS_CD_CMD_PARTITION:
        return GFS_CheckPartition(commands);
    case GFS_CD_CMD_READ:
        return GFS_StartRead(commands);
    case GFS_CD_CMD_DELETE:
        return GFS_ApplyDelete(commands);
    case GFS_CD_CMD_MOVE:
        return GFS_ApplyMove(commands);
    case GFS_CD_CMD_CONNECTION:
        return GFS_ApplyConnections(commands);
    case GFS_CD_CMD_DIRECTORY:
        return GFS_ApplyDirectory(commands);
    }
    return 0;
}

void GFS_SetCdTimeout(Uint32 timeout)
{
    g_gfs_cd_work->timeout = timeout;
}

Sint32 GFS_WaitCdCommand(void)
{
    Sint32 result;

    GFS_SetCdTimeout(0x30000);
    do {
        result = GFS_RunCdServer();
    } while (result == 1);
    GFS_SetCdTimeout(0);
    return result;
}
