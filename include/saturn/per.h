#if !defined(SATURN_PER_H)
#define SATURN_PER_H

#include "saturn/smpc.h"

/* The resident INTBACK reader reserves a fixed 15 data bytes per device,
 * independent of the payload length indicated by its ID. */
typedef struct PerRecord {
    Uint8 id;
    Uint8 extended_id;
    Uint8 data[15];
} PerRecord;

typedef struct PerPortInfo {
    Uint8 status;
    Uint8 count;
} PerPortInfo;

typedef struct PerPort {
    Uint8 status;
    Uint8 count;
    PerRecord *devices;
} PerPort;

/* INTBACK request modes accepted by PER_Init. */
enum {
    PER_MODE_SYSTEM = 0,
    PER_MODE_DIGITAL = 1,
    PER_MODE_ANALOG = 2,
    PER_STATE_IDLE = 0,
    PER_STATE_DONE = 1,
    PER_STATE_MORE = 2,
    PER_STATE_ERROR = 3,
    PER_STATE_STOPPED = 4
};

/* SMPC system status block populated by INTBACK (memory bit 9 = mono sound). */
typedef struct PerSystemInfo {
    Uint8 cartridge;
    Uint8 region;
    Uint16 status;
    Uint32 memory;
    Uint8 reset;
} PerSystemInfo;

struct PadState;
PerRecord *PER_GetRawPad(void *work, Sint32 port);
PerRecord *PER_GetConnectedPad(const PerPort *work, Uint32 index);
void PER_DecodeDigital(const PerRecord *raw, struct PadState *out);
void PER_DecodeAnalog(const PerRecord *raw, struct PadState *out);
typedef void (*PerDecoder)(const PerRecord *, struct PadState *);
extern PerDecoder per_decoders[256];
extern volatile Uint16 g_per_frame_period;
extern volatile Uint16 g_per_frame_mode;
extern volatile Uint16 g_per_frame_auto;
extern volatile Uint16 g_per_frame_ticks;
extern volatile Uint16 g_per_frame_change;
extern volatile Uint16 g_per_frame_wait;
extern volatile Uint32 g_per_vblank_pending;
extern volatile Uint16 g_per_vblank_count;
extern volatile Uint16 g_per_vblank_last;
extern volatile Uint16 g_per_vblank_in_busy;
extern volatile Uint16 g_per_vblank_out_busy;
extern volatile Uint16 g_per_frame_delta;
extern Uint8 g_per_work_buffer[];
Sint32 PER_InitPads(void);
void PER_DecodePad(const PerRecord *raw, struct PadState *out);

Sint32 PER_Init(Uint8 mode, Uint16 capacity, Uint8 payload, Uint8 *work, Uint8 interval);
Sint32 PER_GetData(PerRecord **records, PerPortInfo **ports);
void PER_IntInit(Uint32 interval);
void PER_WaitVblank(void);
void PER_InitPeripherals(void);
void PER_WaitNextFrame(void);
void PER_VblankReady(void);
void PER_ApplyFrameChange(void);
void PER_VBlankIn(void);
void PER_VBlankOut(void);
void PER_PollCdVBlank(void);
void PER_VblankOutNop(void);
void PER_UpdatePorts(void);

#endif
