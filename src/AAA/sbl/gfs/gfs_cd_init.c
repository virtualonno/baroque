#include "saturn/gfs_cd.h"

GfsCdWork *g_gfs_cd_work __attribute__((section(".xbss"))) = 0;

void GFS_ReserveLastSelector(Bool reserve)
{
    if (reserve) {
        g_gfs_cd_work->partition[CDC_SELECTORS - 1] = GFS_FILE_ACTIVE;
        g_gfs_cd_work->filter[CDC_SELECTORS - 1] = GFS_FILE_ACTIVE;
    } else {
        g_gfs_cd_work->partition[CDC_SELECTORS - 1] = GFS_FILE_INACTIVE;
        g_gfs_cd_work->filter[CDC_SELECTORS - 1] = GFS_FILE_INACTIVE;
    }
}

Sint32 GFS_InitCd(GfsCdWork *work, Bool reserve)
{
    CdcStatus status;
    Sint32 result;
    Uint32 session;
    Uint32 *toc;
    Sint32 retry;
    Sint32 state;
    Bool ready;

    g_gfs_cd_work = work;
    g_gfs_play_pending = FALSE;
    g_gfs_cd_error = GFS_ERROR_NONE;
    GFS_ResetCdServer();
    GFS_ReserveLastSelector(reserve);
    GFS_PollDrive(&status);
    if (g_gfs_cd_error) {
        return g_gfs_cd_error;
    }
    if ((status.status & 15) == CDC_STATUS_ERROR) {
        return -10;
    }
    CDC_AbortFile();
    result = CDC_Init(0, 0, 4, 15);
    if (result) {
        return -2;
    }
    retry = 0;
    for (;;) {
        result = CDC_SetSectorLength(0, -1);
        if (!result) {
            break;
        }
        if (result != -1) {
            return -2;
        }
        if (retry > GFS_CD_TIMEOUT_DEFAULT) {
            return -2;
        }
        retry++;
    }
    g_gfs_cd_work->timeout = GFS_CD_TIMEOUT_DEFAULT;
    while (!GFS_TestHirq(CDC_HIRQ_ESEL)) {
        if (!--g_gfs_cd_work->timeout) {
            return -2;
        }
    }
    g_gfs_cd_work->timeout = GFS_ERROR_NONE;
    CDC_ClearHirq(~0x18U);
    retry = 0;
    ready = FALSE;
    while (!ready) {
        if (GFS_TestHirq(CDC_HIRQ_SCDQ)) {
            retry++;
            CDC_ClearHirq(~CDC_HIRQ_SCDQ);
            if (retry > 600) {
                return -2;
            }
            GFS_PollDrive(&status);
            if (g_gfs_cd_error) {
                return g_gfs_cd_error;
            }
            state = status.status & 15;
            switch (state) {
            case CDC_STATUS_ERROR:
                return -10;
            case CDC_STATUS_READY:
            case CDC_STATUS_PLAYING:
                ready = TRUE;
                break;
            default:
                break;
            }
        }
    }
    CDC_EndTransfer(&result);
    toc = g_gfs_work->scratch.toc;
    result = CDC_GetToc(toc);
    if (result) {
        return -2;
    }
    CDC_GetSession(0, &session);
    CDC_GetSession(*(Uint8 *)&session, &session);
    if (!(toc[*(Uint8 *)&session - 1] & 0x40000000)) {
        return -15;
    }
    result = CDC_ResetSelector(0xFC, 0xFF);
    g_gfs_cd_work->timeout = GFS_CD_TIMEOUT_DEFAULT;
    while (!GFS_TestHirq(CDC_HIRQ_ESEL)) {
        if (!--g_gfs_cd_work->timeout) {
            return -2;
        }
    }
    g_gfs_cd_work->timeout = GFS_ERROR_NONE;
    GFS_PollDrive(&g_gfs_cd_work->drive);
    return g_gfs_cd_error;
}

Sint32 GFS_AllocFilter(Sint32 *filter)
{
    Sint32 i;

    for (i = 0; i < CDC_SELECTORS; i++) {
        if (!g_gfs_cd_work->filter[i]) {
            g_gfs_cd_work->filter[i] = GFS_FILE_ACTIVE;
            *filter = i;
            return 0;
        }
    }
    *filter = GFS_FILE_SUSPENDED;
    return -3;
}

Sint32 GFS_FreeFilter(Uint32 filter)
{
    if (filter >= CDC_SELECTORS) {
        return -6;
    }
    if (g_gfs_cd_work->filter[filter] != GFS_FILE_ACTIVE) {
        return -7;
    }
    g_gfs_cd_work->filter[filter] = GFS_FILE_INACTIVE;
    return 0;
}

Sint32 GFS_AllocPartition(Sint32 *partition)
{
    Sint32 i;

    for (i = 0; i < CDC_SELECTORS; i++) {
        if (!g_gfs_cd_work->partition[i]) {
            g_gfs_cd_work->partition[i] = GFS_FILE_ACTIVE;
            *partition = i;
            return 0;
        }
    }
    *partition = GFS_FILE_SUSPENDED;
    return -4;
}

Sint32 GFS_FreePartition(Uint32 partition)
{
    Sint32 result;

    if (g_gfs_cd_error == GFS_ERROR_CD_FATAL) {
        g_gfs_cd_error = GFS_ERROR_NONE;
    }
    if (partition >= CDC_SELECTORS) {
        return -6;
    }
    if (g_gfs_cd_work->partition[partition] != GFS_FILE_ACTIVE) {
        return -7;
    }
    GFS_QueueDelete(partition, 0, -1);
    GFS_SetCdTimeout(0x30000);
    do {
        result = GFS_RunCdServer();
        if (result == 3) {
            return -12;
        }
        if (result == 2) {
            return -16;
        }
    } while (GFS_CanDeletePartition(partition) != TRUE);
    GFS_SetCdTimeout(0);
    g_gfs_cd_work->partition[partition] = GFS_FILE_INACTIVE;
    return 0;
}

Uint32 GFS_GetSessionStart(void)
{
    Uint32 session;

    CDC_GetSession(0, &session);
    CDC_GetSession(*(Uint8 *)&session, &session);
    return session & CDC_VALUE_MASK;
}

Sint32 GFS_LockDrive(void)
{
    if (g_gfs_cd_work->locked == TRUE) {
        return -5;
    }
    g_gfs_cd_work->locked = TRUE;
    if (++g_gfs_cd_work->channel < 0) {
        g_gfs_cd_work->channel = 0;
    }
    return g_gfs_cd_work->channel;
}

Sint32 GFS_UnlockDrive(Sint32 channel)
{
    if (!g_gfs_cd_work->locked) {
        return -7;
    }
    if (g_gfs_cd_work->channel != channel) {
        return -9;
    }
    g_gfs_cd_work->locked = FALSE;
    return 0;
}

Bool GFS_OwnsDrive(Sint32 channel)
{
    if (!g_gfs_cd_work->locked) {
        return FALSE;
    }
    return g_gfs_cd_work->channel == channel;
}
