#if !defined(SATURN_GFS_CD_H)
#define SATURN_GFS_CD_H

#include "saturn/cdc.h"
#include "saturn/gfs.h"

typedef struct GfsFilterRequest {
    Uint8 filter;
    Uint8 mode;
    CdcFilter key;
    Sint32 first;
    Sint32 count;
} GfsFilterRequest;

typedef struct GfsConnection {
    Sint32 filter;
    Sint32 match;
    Sint32 miss;
} GfsConnection;

/* The CD server advances eight independent command classes. Filter
 * settings and connections can queue one entry per selector. */
typedef struct GfsCdWork {
    Sint8 partition[CDC_SELECTORS];
    Sint8 filter[CDC_SELECTORS];
    Bool locked;
    Sint32 active_partition;
    Sint32 channel;
    Sint32 timeout;
    CdcStatus drive;
    void (*subcode)(void *);
    void *user_data;
    Sint32 filter_count;
    Sint32 filter_state;
    GfsFilterRequest settings[CDC_SELECTORS];
    Sint32 connection_count;
    Sint32 connection_state;
    GfsConnection connections[CDC_SELECTORS];
    Sint32 device_state;
    Sint32 device_filter;
    Sint32 size_state;
    Sint32 size_partition;
    Sint32 size_offset;
    Sint32 size_limit;
    Sint32 size_progress;
    Sint32 *sectors;
    Sint32 *bytes;
    Sint32 read_state;
    Sint32 read_partition;
    Sint32 read_offset;
    Sint32 read_count;
    Sint32 delete_state;
    Sint32 delete_partition;
    Sint32 delete_offset;
    Sint32 delete_count;
    Sint32 move_state;
    Sint32 move_filter;
    Sint32 move_partition;
    Sint32 move_offset;
    Sint32 move_count;
    Sint32 saved_mode;
    Sint32 directory_state;
    Sint16 directory_id;
    Sint16 directory_filter;
    Sint32 *file_count;
} GfsCdWork;

extern Sint32 g_gfs_cd_error;
extern GfsCdWork *g_gfs_cd_work;
extern Bool g_gfs_play_pending;

Sint32 GFS_InitCd(GfsCdWork *work, Bool reserve);
Sint32 GFS_FreePartition(Uint32 partition);
Uint32 GFS_GetSessionStart(void);
Sint32 GFS_LockDrive(void);
Sint32 GFS_UnlockDrive(Sint32 channel);
Bool GFS_OwnsDrive(Sint32 channel);
Bool GFS_TestHirq(Uint32 mask);

Sint32 GFS_QueueFilter(Sint32 filter, Sint32 mode, const CdcFilter *key,
                       Sint32 first, Sint32 count);
Sint32 GFS_ReadFilter(Sint32 filter, Sint32 *mode, CdcFilter *key);
Sint32 GFS_ConnectDevice(Sint32 filter, Sint32 channel);
Sint32 GFS_PlayCd(const CdcPlay *play, Sint32 channel);
Sint32 GFS_QueryPartition(Sint32 partition, Sint32 offset, Sint32 limit,
                          Sint32 *sectors, Sint32 *bytes);
Sint32 GFS_ReadSectors(Sint32 partition, Sint32 offset, Sint32 count);
Sint32 GFS_EndRead(Sint32 *words);
Sint32 GFS_SeekCd(const CdcPosition *pos, Sint32 channel);
Sint32 GFS_GetSectorInfo(Uint32 partition, Sint32 offset, CdcSectorInfo *info);
Sint32 GFS_RequestDirectory(Sint32 id, Sint32 filter, Sint32 *count);
Sint32 GFS_QueueConnection(Sint32 filter, Sint32 match, Sint32 miss);
Sint32 GFS_ReadFileInfo(Sint32 id, GfsFileInfo *info);

Uint32 GFS_PollDrive(CdcStatus *status);
Sint32 GFS_RunCdServer(void);
Bool GFS_CdIdle(Sint32 command);
Sint32 GFS_StepCdCommand(Sint32 command, Sint32 *commands);
void GFS_ResetCdServer(void);
void GFS_WaitDriveReady(void);

Sint32 GFS_ApplyFilters(Sint32 *commands);
Sint32 GFS_ApplyDevice(Sint32 *commands);
Sint32 GFS_CheckPartition(Sint32 *commands);
Sint32 GFS_StartRead(Sint32 *commands);
Sint32 GFS_ApplyDelete(Sint32 *commands);
Sint32 GFS_ApplyMove(Sint32 *commands);
Sint32 GFS_ApplyDirectory(Sint32 *commands);
Sint32 GFS_ApplyConnections(Sint32 *commands);

void GFS_FreeSource(GfsCdSource *source);
Sint32 GFS_ClearSource(GfsCdSource *source);
Sint32 GFS_SeekSource(GfsCdSource *source, const CdcPosition *pos);
Bool GFS_LockSource(GfsCdSource *source);
Bool GFS_IsSourceLocked(const GfsCdSource *source);
void GFS_UnlockSource(GfsCdSource *source);

#endif
