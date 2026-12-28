#if !defined(SATURN_GFS_H)
#define SATURN_GFS_H

#include "saturn/types.h"
#include "saturn/cdc.h"

/* The CD reader lends a source block and the transfer engine lends a
 * destination block. A block stays in use until its consumer releases it. */
struct GfsFile;

typedef struct GfsBlock {
    Uint8 *data;
    Sint32 step;
    Sint32 bytes;
    Sint32 sectors;
    Bool in_use;
} GfsBlock;

typedef Sint32 (*GfsTransferCallback)(struct GfsFile *, Sint32);

typedef struct GfsTransfer {
    Uint8 *buffer;
    Sint32 capacity;
    Uint32 offset;
    GfsBlock *source;
    GfsBlock *destination;
    Sint32 max_sectors;
    Sint32 requested;
    Sint32 completed;
    Sint32 source_offset;
    struct GfsFile *user_data;
    GfsTransferCallback callback;
    Sint32 unit_size;
    Bool enabled;
    Sint32 state;
    Sint32 mode;
} GfsTransfer;

#define GFS_TRANSFER_DONE 6
#define GFS_TRANSFER_USER 4

/* GFS reader, transfer, and CD-server state selectors. */
enum {
    GFS_SOURCE_DISC = 0,
    GFS_SOURCE_HOST = 1,
    GFS_TRANSFER_MODE_NONE = 0,
    GFS_TRANSFER_MODE_SCU = 1,
    GFS_TRANSFER_MODE_DMA0 = 2,
    GFS_TRANSFER_MODE_DMA1 = 3,
    GFS_TRANSFER_MODE_SOFTWARE = 3,
    GFS_TRANSFER_MODE_USER = 4,
    GFS_TRANSFER_STAGE_IDLE = 0,
    GFS_TRANSFER_STAGE_SOURCE = 1,
    GFS_TRANSFER_STAGE_DESTINATION = 2,
    GFS_TRANSFER_STAGE_COPY = 3,
    GFS_TRANSFER_STAGE_BUSY = 4,
    GFS_TRANSFER_STAGE_RELEASE = 5,
    GFS_TRANSFER_STAGE_DONE = 6,
    GFS_TRANSFER_STAGE_BLOCKED = 7,
    GFS_FILE_STATE_IDLE = 0,
    GFS_FILE_STATE_REQUESTED = 1,
    GFS_FILE_STATE_ACTIVE = 2,
    GFS_TRANSFER_STATE_IDLE = GFS_FILE_STATE_IDLE,
    GFS_TRANSFER_STATE_REQUESTED = GFS_FILE_STATE_REQUESTED,
    GFS_TRANSFER_STATE_ACTIVE = GFS_FILE_STATE_ACTIVE,
    GFS_READER_STATE_IDLE = 0,
    GFS_READER_STATE_ACTIVE = 1,
    GFS_READER_STATE_QUEUED = 2,
    GFS_READER_STATE_DONE = 4,
    GFS_READER_RESULT_READY = 1,
    GFS_READER_RESULT_QUEUED = 2,
    GFS_READER_RESULT_NO_SECTORS = 3,
    GFS_READER_RESULT_COMPLETE = 4,
    GFS_READER_RESULT_BUSY = 5,
    GFS_READER_RESULT_DRIVE = 6,
    GFS_READER_RESULT_ABORTED = 8,
    GFS_READER_RESULT_ERROR = 9,
    GFS_DRIVE_READY = 0,
    GFS_DRIVE_ACTIVE = 1,
    GFS_DRIVE_WAITING = 2,
    GFS_DRIVE_READ_ERROR = 3,
    GFS_DRIVE_SEEK_ERROR = 4,
    GFS_DRIVE_ERROR = 5,
    GFS_DRIVE_ABORTED = 6,
    GFS_READER_ERROR_FATAL = 9,
    GFS_READER_ERROR_ABORTED = 8,
    GFS_READER_ERROR_READ = 5,
    GFS_READER_ERROR_SEEK = 6,
    GFS_READER_ERROR_DRIVE = 7,
    GFS_READER_ERROR_MODE = 3,
    GFS_ERROR_NONE = 0,
    GFS_ERROR_ABORTED = -1,
    GFS_ERROR_SEEK = -2,
    GFS_ERROR_NO_MEMORY = -3,
    GFS_ERROR_DRIVE = -20,
    GFS_ERROR_READ = -23,
    GFS_ERROR_MODE = -24,
    GFS_ERROR_FATAL = -25,
    GFS_ERROR_CD_READ = -13,
    GFS_ERROR_CD_SEEK = -14,
    GFS_ERROR_CD_FATAL = -16,
    GFS_ERROR_CD_NOT_READY = -15,
    GFS_ERROR_LOCK = -9,
    GFS_FILE_INACTIVE = 0,
    GFS_FILE_ACTIVE = 1,
    GFS_FILE_SUSPENDED = -1,
    GFS_EXEC_IDLE = 0,
    GFS_EXEC_BUSY = 1,
    GFS_READ_MODE_DISC = 0,
    GFS_READ_MODE_STREAM = 1,
    GFS_CD_STATE_IDLE = 0,
    GFS_CD_STATE_STARTED = 1,
    GFS_CD_STATE_ACTIVE = 2,
    GFS_CD_STATE_COMPLETE = 3,
    GFS_CD_STATE_WAITING = 4,
    GFS_CD_STATE_RESTORING = 5,
    GFS_CD_CMD_FILTER = 0,
    GFS_CD_CMD_DEVICE = 1,
    GFS_CD_CMD_PARTITION = 2,
    GFS_CD_CMD_READ = 3,
    GFS_CD_CMD_DELETE = 4,
    GFS_CD_CMD_MOVE = 5,
    GFS_CD_CMD_CONNECTION = 6,
    GFS_CD_CMD_DIRECTORY = 7,
    GFS_FILTER_IDLE = 0,
    GFS_FILTER_MODE = 1,
    GFS_FILTER_SUBHEADER = 2,
    GFS_FILTER_RANGE = 3,
    GFS_DEVICE_IDLE = 0,
    GFS_DEVICE_REQUESTED = 1,
    GFS_DEVICE_CONNECTED = 2,
    GFS_PARTITION_IDLE = 0,
    GFS_PARTITION_COUNT = 1,
    GFS_PARTITION_SIZE = 2,
    GFS_PARTITION_COMPLETE = 3,
    GFS_READ_IDLE = 0,
    GFS_READ_REQUESTED = 1,
    GFS_READ_READY = 2,
    GFS_DELETE_IDLE = 0,
    GFS_DELETE_REQUESTED = 1,
    GFS_DELETE_COPYING = 2,
    GFS_DELETE_WAITING = 3,
    GFS_DELETE_RESET = 4,
    GFS_MOVE_IDLE = 0,
    GFS_MOVE_REQUESTED = 1,
    GFS_MOVE_COPYING = 2,
    GFS_MOVE_WAITING = 3,
    GFS_MOVE_RESTORE = 4,
    GFS_MOVE_COMPLETE = 5,
    GFS_DIRECTORY_IDLE = 0,
    GFS_DIRECTORY_SCOPE = 1,
    GFS_DIRECTORY_WAITING = 2,
    GFS_DIRECTORY_CHANGE = 3,
    GFS_DIRECTORY_READ = 4,
    GFS_CONNECTION_IDLE = 0,
    GFS_CONNECTION_REQUESTED = 1,
    GFS_CD_TIMEOUT_DEFAULT = 0x30000,
    GFS_SECTOR_SIZE_STANDARD = 2048,
    GFS_SERVER_IDLE = 0,
    GFS_SERVER_PENDING = 1
};

typedef struct GfsFileInfo {
    Uint32 fad;
    Uint32 size;
    Uint8 unit;
    Uint8 gap;
    Uint8 id;
    Uint8 flags;
} GfsFileInfo;

typedef struct GfsNamedEntry {
    GfsFileInfo info;
    char name[12];
} GfsNamedEntry;

typedef struct GfsDirectory {
    Sint32 named;
    Sint32 capacity;
    void *entries;
} GfsDirectory;

typedef struct GfsDirectoryState {
    GfsDirectory table;
    Sint32 count;
} GfsDirectoryState;

typedef struct GfsCdSource {
    Sint32 kind;
    Sint32 partition;
    unsigned char pad_0x08[4];
    Sint32 filter;
    CdcFilter key;
    Sint32 filter_mode;
    Sint32 channel;
    Sint32 first_sector;
    Sint32 position;
    Sint32 play_start;
    Sint32 play_end;
} GfsCdSource;

typedef struct GfsReader {
    Sint32 id;
    GfsFileInfo info;
    Sint32 sector_size;
    Sint32 sectors;
    Sint32 sector_slack;
    GfsCdSource source;
    Sint32 mode;
    Sint32 state;
    Sint32 requested;
    Sint32 queued;
    Sint32 limit;
} GfsReader;

typedef struct GfsFile {
    Bool in_use;
    Sint32 state;
    Sint32 active;
    GfsReader reader;
    GfsTransfer transfer;
} GfsFile;

typedef struct GfsError {
    void (*callback)(void *, Sint32);
    void *user_data;
    Sint32 code;
} GfsError;

typedef struct GfsQueue {
    GfsFile *file[24];
    Sint32 count;
} GfsQueue;

typedef Sint32 (*GfsAccessFn)(GfsReader *);

typedef struct GfsAccess {
    GfsAccessFn run;
    void (*stop)(GfsReader *, Bool);
    Sint32 (*seek)(GfsReader *, Sint32);
    Sint32 (*tell)(GfsReader *);
} GfsAccess;

typedef struct GfsWork {
    Sint32 capacity;
    GfsAccess access[3];
    GfsQueue queue;
    GfsDirectoryState directory;
    GfsFile *reading;
    Sint32 play_start;
    Sint32 play_end;
    GfsFile *copying;
    GfsError error;
    Uint32 flags;
    Sint32 transfer_timeout;
    Uint32 cd_work[0x36C / sizeof(Uint32)];
    GfsBlock source;
    GfsBlock destination;
    union {
        Uint32 toc[102];
        Uint8 sector[2048];
    } scratch;
    GfsFile files[8];  /* resident handle slots for the configured capacity */
} GfsWork;

extern GfsWork *g_gfs_work;

void GFS_SetErrorCallback(void (*callback)(void *, Sint32), void *user_data);
void GFS_GetError(GfsError *out);
void GFS_FreeHandle(GfsFile *file);
Sint32 GFS_FindQueued(GfsFile *file);
void GFS_QueueFile(GfsFile *file);
void GFS_UnqueueFile(GfsFile *file);
GfsBlock *GFS_GetDestination(GfsTransfer *transfer, Sint32 bytes);

void GFS_ReserveLastSelector(Bool reserve);
Sint32 GFS_AllocFilter(Sint32 *filter);
Sint32 GFS_FreeFilter(Uint32 filter);
Sint32 GFS_AllocPartition(Sint32 *partition);
void GFS_SetCdTimeout(Uint32 timeout);
Sint32 GFS_WaitCdCommand(void);
void GFS_UpdateDriveStatus(void);
void GFS_SetSubcodeCallback(void (*callback)(void *), void *data);
Bool GFS_CheckSubcode(void);
void GFS_ClearSubcode(void);
Sint32 GFS_WaitSubcode(void);
Sint32 GFS_GetFreeSectors(void);

Bool GFS_ScuAvailable(void);
Bool GFS_ScuBusy(void);
Bool GFS_DmacAvailable(Uint32 ch);
Bool GFS_DmacBusy(Uint32 ch);
Bool GFS_Dma0Available(void);
void GFS_Dma0Copy(Uint32 *dst, Sint32 dst_step, const Uint32 *src, Sint32 src_step, Uint32 bytes);
Bool GFS_Dma0Busy(void);
Bool GFS_Dma1Available(void);
void GFS_Dma1Copy(Uint32 *dst, Sint32 dst_step, const Uint32 *src, Sint32 src_step, Uint32 bytes);
Bool GFS_Dma1Busy(void);
Bool GFS_SoftwareAvailable(void);
void GFS_SoftwareCopy(Uint32 *dst, Sint32 dst_step, const Uint32 *src, Sint32 src_step, Uint32 bytes);
Bool GFS_SoftwareBusy(void);
void GFS_CopyTail(Sint32 bytes, void *dest, const Uint32 *src);
void GFS_ScuCopy(Uint32 *dst, Sint32 dst_step, const Uint32 *src, Sint32 src_step, Uint32 bytes);
void GFS_DmacCopy(Uint32 ch, Uint32 *dst, Sint32 dst_step, const Uint32 *src,
                  Sint32 src_step, Uint32 bytes);

Sint32 GFS_QueryReader(GfsFile *file, Sint32 sectors, Sint32 *available);
Sint32 GFS_QueryAll(GfsFile *file);
GfsBlock *GFS_AcquireBlock(GfsFile *file, Sint32 sectors);
Bool GFS_BeginBlock(GfsBlock *block, GfsReader *reader);
void GFS_ReleaseBlock(GfsFile *file, GfsBlock *block, Sint32 sectors);
Sint32 GFS_CurrentSector(const GfsCdSource *source);
Bool GFS_BeginCdBlock(GfsBlock *block, GfsCdSource *source);
Bool GFS_SetFilterChannel(GfsCdSource *source);

Bool GFS_InitReader(GfsReader *reader, const GfsFileInfo *info, Sint32 id);
Bool GFS_InitSource(GfsReader *reader);
Sint32 GFS_SetSourceFilter(GfsCdSource *source, Sint32 mode, const CdcFilter *key);
Sint32 GFS_RunReader(GfsReader *reader);
Sint32 GFS_ServiceReader(GfsFile *file);
Sint32 GFS_ServiceTransfer(GfsFile *file);
Sint32 GFS_RunTransfer(GfsFile *file, Sint32 *copied);
Sint32 GFS_SkipBlock(GfsFile *file);
Sint32 GFS_StepTransfer(GfsFile *file, Sint32 *copied);
void GFS_StopTransfer(GfsFile *file, Sint32 sectors);

Sint32 GFS_SetTransferMode(GfsTransfer *transfer, Sint32 mode);
void GFS_SetTransferUnit(GfsTransfer *transfer, Sint32 bytes);
void GFS_RequestTransfer(GfsTransfer *transfer, Sint32 sectors);
Sint32 GFS_RequestedSectors(const GfsTransfer *transfer);
Sint32 GFS_CompletedSectors(const GfsTransfer *transfer);
void GFS_EnableTransfer(GfsTransfer *transfer);
void GFS_DisableTransfer(GfsTransfer *transfer);
Uint32 GFS_TransferOffset(const GfsTransfer *transfer);
void GFS_SetTransferBuffer(GfsTransfer *transfer, Uint8 *buffer, Sint32 capacity, Sint32 unit);
GfsTransfer *GFS_InitTransfer(GfsTransfer *transfer);
Sint32 GFS_RemainingBytes(const GfsTransfer *transfer);

Sint32 GFS_QueryCd(GfsReader *reader, Sint32 limit, Sint32 *bytes);
Sint32 GFS_PartitionSectors(GfsCdSource *source);
Sint32 GFS_PositionCd(GfsReader *reader, Sint32 position, Bool relative);
GfsBlock *GFS_AcquireCd(GfsReader *reader, Sint32 limit);
void GFS_ReleaseCd(GfsReader *reader, GfsBlock *block, Sint32 sectors);

void GFS_InitAccess(void);
void GFS_RequestRead(GfsReader *reader, Sint32 sectors);
void GFS_GetReaderInfo(GfsReader *reader, Sint32 *id, Sint32 *fad, Sint32 *size,
                       Sint32 *sectors, Sint32 *tail, Sint32 *file, Sint32 *flags);
void GFS_ReleaseFile(GfsFile *file);
Sint32 GFS_ReadMode(const GfsFile *file);
void GFS_RequestCd(GfsReader *reader, Sint32 sectors);
void GFS_ReaderInfo(GfsReader *reader, Sint32 *id, Sint32 *fad, Sint32 *size,
                    Sint32 *sectors, Sint32 *tail, Sint32 *file, Sint32 *flags);
void GFS_StopCd(GfsReader *reader, Bool flush);
Sint32 GFS_ResumeCd(GfsReader *reader);
Sint32 GFS_TellReader(GfsReader *reader);
Sint32 GFS_SeekReader(GfsReader *reader, Sint32 position);
Sint32 GFS_SectorSize(Uint32 flags);

GfsFile *GFS_OpenFile(Sint32 id);
void GFS_CloseFile(GfsFile *file);
Sint32 GFS_SeekFile(GfsFile *file, Sint32 offset, Sint32 origin);
Sint32 GFS_TellFile(GfsFile *file);
Bool GFS_Eof(GfsFile *file);
Sint32 GFS_ByteToSector(GfsFile *file, Uint32 bytes);
void GFS_GetSectorSizes(GfsFile *file, Sint32 *size, Sint32 *sectors, Sint32 *tail);
void GFS_GetFileAttributes(GfsFile *file, Sint32 *id, Sint32 *number,
                           Sint32 *bytes, Sint32 *flags);
Sint32 GFS_Available(GfsFile *file);
GfsFile *GFS_AllocHandle(void);
void GFS_StopFile(GfsFile *file, Bool flush);
Sint32 GFS_SetError(Sint32 code);

Sint32 GFS_SetDirectory(const GfsDirectory *dir);
Sint32 GFS_NameToId(const char *name);
char *GFS_IdToName(Sint32 id);
Sint32 GFS_CountEntries(const GfsDirectory *dir);
GfsFileInfo *GFS_ShortEntry(Sint32 id, GfsFileInfo *entries);
GfsNamedEntry *GFS_NamedEntry(Sint32 id, GfsNamedEntry *entries);
Sint32 GFS_FindName(GfsNamedEntry *entries, const char *name, Sint32 capacity);

Sint32 GFS_StartReadFile(GfsFile *file, Sint32 sectors, Uint8 *buffer, Sint32 capacity);
Sint32 GFS_StartPrefetch(GfsFile *file, Sint32 sectors);
Bool GFS_IsComplete(GfsFile *file);
Sint32 GFS_StopRead(GfsFile *file);
void GFS_GetReadStatus(GfsFile *file, Sint32 *state, Sint32 *amount);
Sint32 GFS_ResumeFile(GfsFile *file);
Sint32 GFS_ExecOne(GfsFile *file);
Sint32 GFS_ExecServer(GfsFile **first);
Sint32 GFS_SetReadMode(GfsFile *file, Sint32 value);
Sint32 GFS_SetTransfer(GfsFile *file, Sint32 value);
Sint32 GFS_SetReadLimit(GfsFile *file, Sint32 value);
Sint32 GFS_SetTransferLimit(GfsFile *file, Sint32 value);
void GFS_SetTransferCallback(GfsFile *file, GfsTransferCallback callback);
Uint8 *GFS_GetSourceData(GfsFile *file, Sint32 *step);
Sint32 GFS_SeekDrive(GfsFile *file);
Bool GFS_ReaderDone(GfsFile *file);
Sint32 GFS_SetMaxSectors(GfsTransfer *transfer, Sint32 sectors);

Sint32 GFS_GetFileInfo(Sint32 id, GfsFileInfo *info);
Sint32 GFS_DiscardTransfer(struct GfsFile *file, Sint32 bytes);
void GFS_CloseAll(void);
Sint32 GFS_WaitRead(GfsFile *file);
Sint32 GFS_ReadFile(GfsFile *file, Sint32 sectors, Uint8 *buffer, Sint32 capacity);
Sint32 GFS_LoadFile(Sint32 id, Sint32 offset, Uint8 *buffer, Sint32 capacity);

Sint32 GFS_DriveState(Uint32 *fad, Uint32 *report);
Sint32 GFS_PhysicalOffset(const GfsReader *reader, Sint32 sector);
Sint32 GFS_FileFad(Sint32 id, Sint32 sector);
Sint32 GFS_SeekReaderDrive(GfsReader *reader, Sint32 position);
Sint32 GFS_SetReaderError(GfsFile *file, Sint32 state);
Sint32 GFS_MountDirectory(Sint32 id);
Sint32 GFS_MountRoot(void);
Sint32 GFS_ReadDirectory(GfsFile *file, const GfsDirectory *dir, Sint32 sectors);
Sint32 GFS_SelectorCount(Sint32 count);

Sint32 GFS_ReadVolume(Uint8 *buffer);
Sint32 GFS_GetRootInfo(GfsFileInfo *info);
Sint32 GFS_ReadRoot(const GfsDirectory *dir);
Sint32 GFS_LoadDirectory(Sint32 id, const GfsDirectory *dir);
Sint32 GFS_InitDirectory(const GfsDirectory *dir);
void GFS_InitWork(Sint32 capacity);
Sint32 GFS_StartDrive(Bool reserve);
Sint32 GFS_Init(Sint32 capacity, GfsWork *work, const GfsDirectory *dir);

typedef struct GfsDmaTail {
    Sint32 bytes;
    const Uint32 *src;
    Uint32 *dst;
} GfsDmaTail;

extern Sint32 g_gfs_exec_busy;
extern Sint32 g_gfs_drive_fad;
extern Sint32 g_gfs_drive_status;
extern GfsDmaTail g_gfs_dma_tail;

Sint32 GFS_PollReader(GfsFile *file);
Sint32 GFS_PollCopy(GfsFile *file);
Sint32 GFS_PollRequestedCopy(GfsFile *file, Sint32 *status);
void GFS_SetCopyCallback(GfsFile *file, GfsTransferCallback callback, GfsFile *data);
Sint32 GFS_QueueDelete(Sint32 partition, Sint32 offset, Sint32 count);
Bool GFS_CanDeletePartition(Sint32 partition);
GfsFile *GFS_InitFileReader(GfsFile *file, GfsFileInfo *info, Sint32 id);
void GFS_PrepareNextBlock(GfsFile *file);
Bool GFS_CopyAvailable(GfsTransfer *transfer);
Bool GFS_CopyBlock(GfsFile *file);
Bool GFS_CopyBusy(GfsTransfer *transfer);
void GFS_ComputeTransferBytes(GfsTransfer *transfer);
void GFS_WaitTransferIdle(GfsFile *file, Sint32 sectors);
Sint32 GFS_PollTransferMode(GfsFile *file, Sint32 *status);
Sint32 GFS_CheckTransferRequest(GfsFile *file);
Bool GFS_InitReaderSource(GfsReader *reader, GfsFileInfo *info, Sint32 id);
void GFS_ReleaseTransferBlock(GfsTransfer *transfer, GfsBlock *block);
Sint32 GFS_RunReader(GfsReader *reader);
Sint32 GFS_EntryFlags(Sint32 id, GfsFileInfo *entries);
Sint32 GFS_NamedEntryFlags(Sint32 id, GfsNamedEntry *entries);

#endif
