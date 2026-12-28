#if !defined(SATURN_CDC_H)
#define SATURN_CDC_H

#include "saturn/types.h"

/* CD block host interface. Each 16-bit register is four bytes apart. */
#define CDC_HIRQ       (*(volatile Uint16 *)0x25890008UL)
#define CDC_HIRQMASK   (*(volatile Uint16 *)0x2589000CUL)
#define CDC_CR1        (*(volatile Uint16 *)0x25890018UL)
#define CDC_CR2        (*(volatile Uint16 *)0x2589001CUL)
#define CDC_CR3        (*(volatile Uint16 *)0x25890020UL)
#define CDC_CR4        (*(volatile Uint16 *)0x25890024UL)
#define CDC_DATA       (*(volatile Uint16 *)0x25898000UL)
#define CDC_DATA_PORT    ((CdcDataPort *)0x25818000UL)
#define CDC_SUBCODE_PORT ((volatile Uint16 *)0x25810028UL)
#define CDC_HIRQ_CMOK  0x0001U
#define CDC_HIRQ_DRDY  0x0002U
#define CDC_HIRQ_ESEL  0x0040U
#define CDC_HIRQ_EHST  0x0080U
#define CDC_HIRQ_ECPY  0x0100U
#define CDC_HIRQ_EFLS  0x0200U
#define CDC_HIRQ_SCDQ  0x0400U
#define CDC_SELECTORS  24

typedef struct CdcStatus {
    Uint8 status;
    Uint8 reserved[3];
    Uint8 repeat;
    Uint8 control_address;
    Uint8 track;
    Uint8 index;
    Uint32 fad;
} CdcStatus;

/* The CR packet has byte, word and packed 24-bit fields, big endian. */
typedef union CdcPacket {
    Uint8 byte[8];
    Uint16 word[4];
    Uint32 data[2];
} CdcPacket;

#define CDC_CLEAR_PACKET(p) ((p)->data[0] = 0, (p)->data[1] = 0)
#define CDC_VALUE_MASK 0x00FFFFFFUL
#define CDC_TIMEOUT    (-3)

/* CD-block periodic status values used by the GFS drive state machine. */
enum {
    CDC_STATUS_NO_DISC = 0,
    CDC_STATUS_READY = 1,
    CDC_STATUS_PLAYING = 2,
    CDC_STATUS_PAUSED = 3,
    CDC_STATUS_SEEKING = 4,
    CDC_STATUS_SCAN = 5,
    CDC_STATUS_READ_ERROR = 6,
    CDC_STATUS_SEEK_ERROR = 7,
    CDC_STATUS_STANDBY = 8,
    CDC_STATUS_FATAL = 10,
    CDC_STATUS_ERROR = 9,
    CDC_PLAY_MODE_CONTINUE = 0,
    CDC_PLAY_MODE_REPEAT = 0xFFU
};

/* CdcPosition encoding used by CDC_Play and CDC_Seek. */
enum {
    CDC_POSITION_NONE = 0,
    CDC_POSITION_FAD = 1,
    CDC_POSITION_TRACK_INDEX = 2,
    CDC_POSITION_END = 3
};

typedef struct CdcHardware {
    Uint8 hardware;
    Uint8 revision;
    Uint8 mpeg;
    Uint8 mpeg_version;
    Uint8 reserved;
} CdcHardware;

Sint32 CDC_WaitDataReady(Bool check_end);
Sint32 CDC_EndTransfer(Sint32 *words);

typedef volatile Uint32 CdcDataPort;

CdcDataPort *CDC_GetDataPort(void);
volatile Uint16 *CDC_GetSubcodePort(void);
Uint32 CDC_GetHirq(void);
void CDC_ClearHirq(Uint32 keep);
void CDC_WriteHirq(Uint32 flags);
void CDC_ResetHirq(void);
void CDC_LatchHirq(Uint32 flags);
Uint32 CDC_GetHirqMask(void);
void CDC_SetHirqMask(Uint32 mask);
Sint32 CDC_ReadWords(Sint32 count, void *buffer);
Sint32 CDC_ExecCommand(Uint32 required, CdcPacket *command, CdcPacket *response);
Sint32 CDC_ExecHost(Uint32 required, CdcPacket *command, CdcPacket *response);
Sint32 CDC_WaitHirq(Uint32 mask, Uint32 *pending);
void CDC_WriteCommand(CdcPacket *command);
void CDC_ReadResponse(CdcPacket *response);
Sint32 CDC_GetHostMask(void);
void CDC_SetHostMask(Sint32 level);

Sint32 CDC_Request(Uint32 required, CdcPacket *command, CdcPacket *response);
Sint32 CDC_Control(Uint32 required, CdcPacket *command);
Sint32 CDC_Dispatch(Uint32 required, CdcPacket *command, CdcPacket *response,
                    Bool full_status);
Sint32 CDC_CopyStatus(CdcStatus *status);
void CDC_DecodeStatus(CdcPacket *response, CdcStatus *status);
void CDC_Delay(Sint32 count);
Sint32 CDC_GetStatusMask(void);
void CDC_SetStatusMask(Sint32 level);

Sint32 CDC_GetStatus(CdcStatus *status);
extern CdcStatus g_aaa_vblank_cd_status;
Sint32 CDC_GetLastStatus(CdcStatus *status);
Sint32 CDC_GetPeriodicStatus(CdcStatus *status);
Sint32 CDC_ReadPeriodic(CdcPacket *response);
Sint32 CDC_GetHardwareInfo(CdcHardware *info);
Sint32 CDC_GetToc(Uint32 *toc);
Sint32 CDC_GetSession(Sint32 session, Uint32 *info);
Sint32 CDC_Init(Sint32 mode, Sint32 standby, Sint32 ecc, Sint32 retry);
Sint32 CDC_OpenTray(void);
Sint32 CDC_GetDriveMask(void);
void CDC_SetDriveMask(Sint32 level);

typedef struct CdcFilter {
    Uint8 file;
    Uint8 channel;
    Uint8 submode_mask;
    Uint8 submode;
    Uint8 coding_mask;
    Uint8 coding;
} CdcFilter;

typedef struct CdcSectorInfo {
    Uint32 fad;
    Uint8 file;
    Uint8 channel;
    Uint8 submode;
    Uint8 coding;
} CdcSectorInfo;

typedef struct CdcPosition {
    Sint32 type;
    union {
        struct {
            Uint8 track;
            Uint8 index;
        } track_index;
        Uint32 fad;
    } address;
} CdcPosition;

typedef struct CdcPlay {
    CdcPosition start;
    CdcPosition end;
    Uint8 mode;
} CdcPlay;

Sint32 CDC_SetFilterRange(Sint32 filter, Sint32 first, Sint32 count);
Sint32 CDC_GetFilterRange(Sint32 filter, Sint32 *first, Sint32 *count);
Sint32 CDC_SetFilterSubheader(Sint32 filter, const CdcFilter *key);
Sint32 CDC_GetFilterSubheader(Sint32 filter, CdcFilter *key);
Sint32 CDC_SetFilterMode(Sint32 filter, Sint32 mode);
Sint32 CDC_GetFilterMode(Sint32 filter, Sint32 *mode);
Sint32 CDC_SetFilterConnection(Sint32 filter, Sint32 flags, Sint32 match,
                               Sint32 miss);
Sint32 CDC_GetFilterConnection(Sint32 filter, Sint32 *match, Sint32 *miss);
Sint32 CDC_ResetSelector(Sint32 flags, Sint32 selector);
Sint32 CDC_SetDeviceConnection(Sint32 filter);
Sint32 CDC_GetDeviceConnection(Sint32 *filter);
Sint32 CDC_GetLastDestination(Sint32 *partition);

Sint32 CDC_Play(const CdcPlay *play);
void CDC_EncodePosition(const CdcPosition *pos, Uint8 *dest);
Sint32 CDC_Seek(const CdcPosition *pos);
Sint32 CDC_Scan(Sint32 direction);

Sint32 CDC_GetBufferSize(Sint32 *capacity, Sint32 *partitions,
                         Sint32 *free_sectors);
Sint32 CDC_GetSectorCount(Sint32 partition, Sint32 *count);
Sint32 CDC_CalcActualSize(Sint32 partition, Sint32 offset, Sint32 count);
Sint32 CDC_GetActualSize(Sint32 *words);
Sint32 CDC_SelectorResult(CdcPacket *command, CdcPacket *response);
Sint32 CDC_GetSectorInfo(Sint32 partition, Sint32 offset, CdcSectorInfo *info);
Sint32 CDC_SearchFad(Sint32 partition, Sint32 offset, Sint32 fad);
Sint32 CDC_GetSearchResult(Sint32 *partition, Sint32 *offset, Sint32 *fad);
Sint32 CDC_SetSectorLength(Sint32 read_mode, Sint32 write_mode);
Sint32 CDC_GetSectorData(Sint32 partition, Sint32 offset, Sint32 count);
Sint32 CDC_DeleteSectorData(Sint32 partition, Sint32 offset, Sint32 count);
Sint32 CDC_GetDeleteSectorData(Sint32 partition, Sint32 offset, Sint32 count);
Sint32 CDC_PutSectorData(Sint32 filter, Sint32 count);
Sint32 CDC_CopySectorData(Sint32 partition, Sint32 offset, Sint32 count,
                          Sint32 filter);
Sint32 CDC_MoveSectorData(Sint32 partition, Sint32 offset, Sint32 count,
                          Sint32 filter);
Sint32 CDC_GetCopyError(Sint32 *error);

Sint32 CDC_ChangeDirectory(Sint32 filter, Sint32 id);
Sint32 CDC_ReadDirectory(Sint32 filter, Sint32 id);
Sint32 CDC_GetFileScope(Sint32 *first, Sint32 *count, Sint32 *attributes);
Sint32 CDC_GetFileInfo(Sint32 id, void *buffer);
Sint32 CDC_ReadFile(Sint32 filter, Sint32 id, Sint32 offset);
Sint32 CDC_AbortFile(void);

#endif
