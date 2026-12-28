#include "saturn/per_work.h"
#include "saturn/sh2.h"
#include "saturn/int.h"
#include "saturn/scu.h"

Uint8 g_per_command[3] __attribute__((section(".cbss"))) = { 0 };
Uint8 g_per_toggle __attribute__((section(".cbss"))) = 0;
Uint8 g_per_mode __attribute__((section(".cbss"))) = 0;
Uint8 g_per_interval __attribute__((section(".cbss"))) = 0;
Uint16 g_per_capacity __attribute__((section(".cbss"))) = 0;
Uint8 g_per_payload __attribute__((section(".cbss"))) = 0;
Uint8 *g_per_work __attribute__((section(".cbss"))) = 0;
Sint32 g_per_count __attribute__((section(".cbss"))) = 0;
Sint32 g_per_frame __attribute__((section(".cbss"))) = 0;
Uint8 *g_per_previous __attribute__((section(".cbss"))) = 0;
Uint8 *g_per_current __attribute__((section(".cbss"))) = 0;
Uint8 *g_per_swap __attribute__((section(".cbss"))) = 0;
Uint8 *g_per_buffer __attribute__((section(".cbss"))) = 0;
Uint8 g_per_stride __attribute__((section(".cbss"))) = 0;
volatile Uint8 *g_per_source __attribute__((section(".cbss"))) = 0;
Uint8 *g_per_tail __attribute__((section(".cbss"))) = 0;
Uint8 g_per_clock_read __attribute__((section(".cbss"))) = 0;
Uint8 g_per_clock_a[7] __attribute__((section(".cbss"))) = { 0 };
Uint8 g_per_clock_b __attribute__((section(".cbss"))) = 0;
Uint8 *g_per_clock __attribute__((section(".b0"))) = 0;
PerPortInfo g_per_port_a[2] __attribute__((section(".b2"))) = { 0 };
PerPortInfo g_per_port_b[2] __attribute__((section(".b2"))) = { 0 };
PerPortInfo *g_per_old_ports __attribute__((section(".b2"))) = 0;
PerPortInfo *g_per_ports __attribute__((section(".b2"))) = 0;
PerPortInfo *g_per_swap_ports __attribute__((section(".b2"))) = 0;
Sint32 g_per_reset_count __attribute__((section(".b2"))) = 0;
volatile Uint8 *g_per_cursor __attribute__((section(".b2"))) = 0;
Sint32 g_per_port __attribute__((section(".b2"))) = 0;
Sint32 g_per_port_count __attribute__((section(".b2"))) = 0;
Uint8 g_per_state __attribute__((section(".b2"))) = 0;
Sint32 g_per_remain __attribute__((section(".b2"))) = 0;
Sint32 g_per_last_remain __attribute__((section(".b2"))) = 0;
Uint8 g_per_copy_size __attribute__((section(".b2"))) = 0;
Uint8 g_per_data_size __attribute__((section(".b2"))) = 0;
Uint8 g_per_copy_left __attribute__((section(".b2"))) = 0;
Uint8 g_per_skip_left __attribute__((section(".b2"))) = 0;
Uint8 g_per_read_id __attribute__((section(".b2"))) = 0;
Uint8 g_per_read_length __attribute__((section(".b2"))) = 0;
Uint8 g_per_read_data __attribute__((section(".b2"))) = 0;
Uint8 g_per_continue_data __attribute__((section(".b2"))) = 0;
Uint8 g_per_store_data __attribute__((section(".b2"))) = 0;
Uint8 g_per_skip_data __attribute__((section(".b2"))) = 0;

Uint8 g_per_clock_valid __attribute__((section(".xbss"))) = 0;
Uint8 g_per_reset __attribute__((section(".xbss"))) = 0;
volatile Uint8 g_per_system_valid __attribute__((section(".xbss"))) = 0;
Uint8 *g_per_old_clock __attribute__((section(".xbss"))) = 0;
PerSystemInfo g_per_system __attribute__((section(".b1"))) = { 0 };
Uint8 g_per_timeout __attribute__((section(".b1"))) = 0;

#define PER_CLEAR_PORT(p) do { \
    (p).status = 0xF0;         \
    (p).count = 0;             \
} while (0)

#define SET_PORT_INFO(p, value) do { \
    (p)->status = (value) & 0xF0;    \
    (p)->count = (value) & 0x0F;     \
} while (0)

/* Resume an incomplete INTBACK from the previous sample. Each port has
 * its own device count, so the two record cursors advance independently. */
typedef struct PerRecovery {
    Uint8 *dst;
    const Uint8 *src;
    PerPortInfo *port;
    const PerPortInfo *previous;
    Sint32 complete;
    Sint32 headers;
} PerRecovery;

Uint8 PER_RestorePort(PerRecovery *work);

extern Uint32 PER_ReadSR(void);
extern void PER_WriteSR(Uint32 sr);
void PER_IntBack(void);
void PER_CheckCapacity(void);
void PER_CheckPage(void);
void PER_BufferData(volatile Uint8 *end);
void PER_CopyData(void);
void PER_ResetReader(void);
Sint32 PER_RequestData(void);
void PER_FillMissing(void);
void PER_SetId(Uint8 id);
void PER_SetLength(Uint8 length);
void PER_RestoreData(void);
Uint8 PER_RestorePort(PerRecovery *work);
Uint32 PER_GetMask(void);
void PER_SetMask(register Uint32 mask);

Sint32 PER_Init(Uint8 mode, Uint16 capacity, Uint8 payload, Uint8 *work, Uint8 interval)
{
    Uint32 mask;

    PER_TIMEOUT = 0;
    PER_RESET = 0;
    PER_RESET_COUNT = 0;
    PER_COMMAND[0] = 0;
    PER_COMMAND[1] = 0;
    PER_COMMAND[2] = 0xF0;
    SMPC_DDR1 = 0;
    SMPC_DDR2 = 0;
    SMPC_EXLE = 0;
    SMPC_IOSEL = 0;
    PER_MODE = mode;
    switch (PER_MODE) {
    case PER_MODE_SYSTEM:
        PER_COMMAND[0] = 1;
        PER_COMMAND[1] = 0;
        PER_SYSTEM_VALID = 0;
        mask = PER_GetMask();
        PER_SetMask(15);
        INT_SetScuVector(0x47, PER_IntBack);
        INT_CHANGE_SCU_MASK(~SCU_INT_SMPC, 0);
        PER_STATE = 0;
        PER_SetMask(mask);
        return PER_RequestData();
    case PER_MODE_DIGITAL:
        PER_COMMAND[0] = 0;
        PER_COMMAND[1] = 8;
        break;
    case PER_MODE_ANALOG:
        PER_COMMAND[0] = 1;
        PER_COMMAND[1] = 8;
        PER_CLOCK_READ = 0;
        break;
    }
    PER_PAYLOAD = payload;
    PER_CAPACITY = capacity;
    PER_INTERVAL = interval;
    PER_WORK = work;
    PER_FRAME = 0;
    if (PER_PAYLOAD <= 15) {
        PER_COMMAND[1] |= 0;
    } else {
        PER_COMMAND[1] |= 0x50;
    }
    PER_CLOCK = PER_CLOCK_A;
    PER_OLD_CLOCK = PER_CLOCK_B;
    PER_PORTS = PER_PORT_A;
    PER_OLD_PORTS = PER_PORT_B;
    PER_CLEAR_PORTS(PER_OLD_PORTS);
    PER_PREVIOUS = PER_WORK;
    PER_CURRENT = PER_WORK + PER_CAPACITY * PER_RECORD_SIZE;
    PER_BUFFER = PER_WORK + PER_CAPACITY * PER_RECORD_SIZE * 2;
    PER_CLOCK_VALID = 0;
    PER_ResetReader();
    mask = PER_GetMask();
    PER_SetMask(15);
    INT_SetScuVector(0x47, PER_IntBack);
    INT_CHANGE_SCU_MASK(~SCU_INT_SMPC, 0);
    PER_STATE = 0;
    PER_SetMask(mask);
    return PER_RequestData();
}

Sint32 PER_GetData(PerRecord **records, PerPortInfo **ports)
{
    if (PER_MODE != 1 && PER_MODE != 2) {
        *records = NULL;
        return 1;
    }
    if (SMPC_SR & 0x10) {
        PER_RESET_COUNT++;
        if (PER_RESET_COUNT > 2) {
            PER_RESET = 1;
            PER_RESET_COUNT--;
        }
    } else {
        PER_RESET = 0;
        PER_RESET_COUNT = 0;
    }
    if (PER_FRAME < PER_INTERVAL) {
        PER_FRAME++;
        return 0;
    }
    PER_FRAME = 0;
    if (PER_COUNT == 0 || PER_STATE == PER_MORE || PER_STATE == PER_ERROR) {
        if (PER_STATE != PER_STOPPED) {
            PER_STATE = PER_STOPPED;
        } else {
            PER_STATE = 0;
        }
        if (PER_STATE == 0) {
            PER_TIMEOUT++;
        }
        if (PER_TIMEOUT > 2) {
            if (PER_READ_LENGTH == 1) {
                PER_SetLength(0x0F);
            }
            if (PER_REMAIN > 0) {
                PER_PORT++;
            }
            PER_FillMissing();
            while (PER_PORT < 2) {
                PER_CLEAR_PORT(PER_PORTS[PER_PORT]);
                PER_PORT++;
            }
            PER_TIMEOUT--;
        } else {
            PER_RestoreData();
        }
    } else {
        if (PER_STATE != PER_STOPPED) {
            PER_TIMEOUT = 0;
        }
        PER_STATE = 0;
    }
    if (PER_CLOCK_READ == 1) {
        PER_CLOCK_VALID = 1;
        PER_SWAP = PER_CLOCK;
        PER_CLOCK = PER_OLD_CLOCK;
        PER_OLD_CLOCK = PER_SWAP;
    } else {
        PER_CLOCK_VALID = 0;
    }
    PER_SWAP_PORTS = PER_PORTS;
    PER_PORTS = PER_OLD_PORTS;
    PER_OLD_PORTS = PER_SWAP_PORTS;
    PER_SWAP = PER_CURRENT;
    PER_CURRENT = PER_PREVIOUS;
    PER_PREVIOUS = PER_SWAP;
    *records = (PerRecord *)PER_PREVIOUS;
    *ports = PER_OLD_PORTS;
    PER_ResetReader();
    return PER_RequestData();
}

/* The SMPC delivers at most 32 bytes per interrupt, on odd addresses.
 * A page can end in the middle of an ID, an extended length, the part of
 * the payload we keep, or the excess bytes we have to skip. */
void PER_IntBack(void)
{
    SmpcReg *end;
    Uint32 i;
    Uint8 status;

    if (PER_STATE == PER_STOPPED) {
        /* Acknowledge only. */
    } else if (PER_STATE == PER_DONE || PER_STATE == PER_STATE_IDLE || PER_STATE == PER_ERROR) {
        PER_STATE = PER_ERROR;
    } else {
        switch (PER_MODE) {
        case PER_MODE_SYSTEM:
            PER_SYSTEM.cartridge = SMPC_OREG(8);
            PER_SYSTEM.region = SMPC_OREG(9);
            PER_SYSTEM.status = (SMPC_OREG(10) << 8) | SMPC_OREG(11);
            PER_SYSTEM.memory = ((Uint32)SMPC_OREG(12) << 24) | (SMPC_OREG(13) << 16) |
                                (SMPC_OREG(14) << 8) | SMPC_OREG(15);
            PER_SYSTEM.reset = SMPC_OREG(0);
            PER_SYSTEM_VALID = 1;
            return;
        case PER_MODE_ANALOG:
            if (!PER_CLOCK_READ) {
                if (!(SMPC_SR & 0x80)) {
                    for (i = 0; i < 7; i++) {
                        PER_CLOCK[i] = SMPC_OREG(7 - i);
                    }
                    PER_CLOCK_READ = 1;
                    PER_STATE = PER_MORE;
                    break;
                } else {
                    PER_STATE = PER_ERROR;
                    break;
                }
            }
            /* fall through */
        case PER_MODE_DIGITAL:
            if (((SMPC_SR & 0xC0) == 0xC0 && PER_PORT_COUNT == 0) ||
                ((SMPC_SR & 0xC0) == 0x80 && PER_PORT_COUNT != 0)) {
                PER_STATE = 0;
                PER_CURSOR = PER_OREG_START;
                while (PER_PORT < 2) {
                    if (PER_REMAIN <= 0) {
                        PER_REMAIN = *PER_CURSOR & 0x0F;
                        SET_PORT_INFO(&PER_PORTS[PER_PORT], *PER_CURSOR);
                        PER_PORT_COUNT++;
                        if (PER_REMAIN != 0) {
                            PER_READ_ID = 1;
                        } else {
                            status = *PER_CURSOR;
                            if (status != 0xFF) {
                                PER_COUNT++;
                            }
                        }
                        PER_CURSOR += 2;
                        PER_CheckPage();
                        if (PER_STATE == PER_MORE) {
                            break;
                        }
                    }
                    PER_LAST_REMAIN = 0;
                    while (PER_REMAIN > 0) {
                        if (PER_REMAIN == PER_LAST_REMAIN) {
                            PER_STATE = PER_ERROR;
                            break;
                        }
                        PER_LAST_REMAIN = PER_REMAIN;
                        if (PER_READ_ID == 1) {
                            PER_READ_ID = 0;
                            if ((*PER_CURSOR & 0xF0) == 0xF0) {
                                PER_SetId(*PER_CURSOR & 0xF0);
                                PER_SetLength(*PER_CURSOR & 0x0F);
                                PER_COUNT++;
                                PER_CheckCapacity();
                                if (PER_STATE == PER_DONE) {
                                    break;
                                }
                                PER_READ_ID = 1;
                                PER_REMAIN--;
                            } else {
                                if ((*PER_CURSOR & 0xF0) == 0xE0 && *PER_CURSOR == 0xE3) {
                                    PER_SetId(0x20);
                                } else {
                                    PER_SetId(*PER_CURSOR & 0xF0);
                                }
                                if ((*PER_CURSOR & 0x0F) == 0) {
                                    PER_READ_LENGTH = 1;
                                } else {
                                    PER_DATA_SIZE = *PER_CURSOR & 0x0F;
                                }
                                PER_READ_DATA = 1;
                            }
                            PER_CURSOR += 2;
                            PER_CheckPage();
                            if (PER_STATE == PER_MORE) {
                                break;
                            }
                        }
                        if (PER_READ_LENGTH == 1) {
                            PER_READ_LENGTH = 0;
                            PER_DATA_SIZE = *PER_CURSOR;
                            PER_CURSOR += 2;
                            PER_CheckPage();
                            if (PER_STATE == PER_MORE) {
                                break;
                            }
                        }
                        if (PER_READ_DATA == 1) {
                            PER_READ_DATA = 0;
                            PER_SetLength(PER_DATA_SIZE);
                            if (PER_DATA_SIZE < PER_PAYLOAD) {
                                PER_COPY_SIZE = PER_DATA_SIZE;
                            } else {
                                PER_COPY_SIZE = PER_PAYLOAD;
                            }
                            if (PER_DATA_SIZE >= PER_COPY_SIZE) {
                                if (PER_CURSOR + PER_DATA_SIZE * 2 > PER_OREG_END) {
                                    PER_SKIP_DATA = 1;
                                    if (PER_CURSOR + PER_COPY_SIZE * 2 > PER_OREG_END) {
                                        PER_CONTINUE_DATA = 1;
                                        PER_SKIP_LEFT = PER_DATA_SIZE - PER_COPY_SIZE;
                                        PER_COPY_LEFT = PER_COPY_SIZE - (PER_OREG_END - PER_CURSOR) / 2;
                                        end = PER_OREG_END;
                                        PER_BufferData(end);
                                        PER_STATE = PER_MORE;
                                        break;
                                    } else {
                                        PER_STORE_DATA = 1;
                                        PER_SKIP_LEFT = PER_DATA_SIZE - (PER_OREG_END - PER_CURSOR) / 2;
                                        PER_STRIDE = 2;
                                        PER_SOURCE = PER_CURSOR;
                                        PER_CURSOR = PER_OREG_END;
                                    }
                                } else {
                                    PER_STRIDE = 2;
                                    PER_SOURCE = PER_CURSOR;
                                    PER_CURSOR += PER_DATA_SIZE * 2;
                                    PER_STORE_DATA = 1;
                                }
                            }
                        }
                        if (PER_CONTINUE_DATA == 1) {
                            PER_CONTINUE_DATA = 0;
                            if (PER_COPY_LEFT > 32) {
                                PER_CONTINUE_DATA = 1;
                                end = PER_OREG_END;
                                PER_COPY_LEFT -= 32;
                            } else {
                                PER_STORE_DATA = 1;
                                end = PER_OREG_START + PER_COPY_LEFT * 2;
                                PER_COPY_LEFT = 0;
                            }
                            while (PER_CURSOR < end) {
                                *PER_TAIL = *PER_CURSOR;
                                PER_TAIL++;
                                PER_CURSOR += 2;
                            }
                            if (PER_CONTINUE_DATA == 1) {
                                PER_CheckPage();
                                if (PER_STATE == PER_MORE) {
                                    break;
                                }
                            }
                        }
                        if (PER_STORE_DATA == 1) {
                            PER_STORE_DATA = 0;
                            PER_CopyData();
                            PER_COUNT++;
                            PER_CheckCapacity();
                            if (PER_STATE == PER_DONE) {
                                break;
                            }
                            if (PER_SKIP_DATA == 0) {
                                PER_REMAIN--;
                                PER_READ_ID = 1;
                            }
                            PER_CheckPage();
                            if (PER_STATE == PER_MORE) {
                                break;
                            }
                        }
                        if (PER_SKIP_DATA == 1) {
                            PER_SKIP_DATA = 0;
                            if (PER_CURSOR + PER_SKIP_LEFT * 2 > PER_OREG_END) {
                                PER_SKIP_DATA = 1;
                                PER_SKIP_LEFT -= (PER_OREG_END - PER_CURSOR) / 2;
                                PER_CURSOR = PER_OREG_END;
                            } else {
                                PER_CURSOR += PER_SKIP_LEFT * 2;
                                PER_READ_ID = 1;
                                PER_REMAIN--;
                                PER_SKIP_LEFT = 0;
                            }
                            PER_CheckPage();
                            if (PER_STATE == PER_MORE) {
                                break;
                            }
                        }
                    }
                    if (PER_REMAIN <= 0) {
                        PER_PORT++;
                    }
                    if (PER_STATE != PER_STATE_IDLE) {
                        break;
                    }
                }
                break;
            } else {
                PER_STATE = PER_ERROR;
                break;
            }
        }
    }
    switch (PER_STATE) {
    case PER_STATE_IDLE:
    case PER_DONE:
    case PER_ERROR:
    case PER_STOPPED:
        SMPC_IREG(0) = (PER_TOGGLE & 0x80) | 0x40;
        break;
    case PER_MORE:
        PER_TOGGLE = ~PER_TOGGLE;
        SMPC_IREG(0) = PER_TOGGLE & 0x80;
        break;
    }
}

void PER_CheckCapacity(void)
{
    if (PER_COUNT >= PER_CAPACITY) {
        PER_STATE = PER_DONE;
    }
}

void PER_CheckPage(void)
{
    if (PER_CURSOR >= PER_OREG_END && (SMPC_SR & 0x20)) {
        PER_STATE = PER_MORE;
    }
}

/* A device record can straddle two INTBACK pages. Save the first
 * fragment contiguously; otherwise read the odd OREG addresses directly. */
void PER_BufferData(volatile Uint8 *end)
{
    PER_SOURCE = PER_BUFFER;
    PER_TAIL = PER_BUFFER;
    PER_STRIDE = 1;
    while (PER_CURSOR < end) {
        *PER_TAIL = *PER_CURSOR;
        PER_TAIL++;
        PER_CURSOR += 2;
    }
}

void PER_CopyData(void)
{
    Uint32 i;

    for (i = 0; i < PER_COPY_SIZE; i++) {
        (PER_CURRENT + PER_COUNT * PER_RECORD_SIZE)[i + 2] = PER_SOURCE[i * PER_STRIDE];
    }
}

void PER_ResetReader(void)
{
    PER_READ_ID = 1;
    PER_READ_LENGTH = 0;
    PER_READ_DATA = 0;
    PER_CONTINUE_DATA = 0;
    PER_STORE_DATA = 0;
    PER_SKIP_DATA = 0;
    PER_CLOCK_READ = 0;
    PER_COUNT = 0;
    PER_PORT = 0;
    PER_PORT_COUNT = 0;
    PER_REMAIN = 0;
    PER_TOGGLE = 0;
    PER_CLEAR_PORTS(PER_PORTS);
}

Sint32 PER_RequestData(void)
{
    if (PER_STATE == PER_STOPPED) {
        return 1;
    }
    PER_STATE = PER_ERROR;
    if (SMPC_SF & 1) {
        return 1;
    }
    SMPC_SF = 1;
    SMPC_IREG(0) = PER_COMMAND[0];
    SMPC_IREG(1) = PER_COMMAND[1];
    SMPC_IREG(2) = PER_COMMAND[2];
    SMPC_COMREG = SMPC_CMD_INTBACK;
    PER_STATE = PER_MORE;
    return 0;
}

void PER_FillMissing(void)
{
    while (PER_REMAIN > 0 && PER_COUNT < PER_CAPACITY) {
        PER_SetId(0xF0);
        PER_SetLength(0x0F);
        PER_REMAIN--;
        PER_COUNT++;
    }
}

void PER_SetId(Uint8 id)
{
    PER_CURRENT[PER_COUNT * PER_RECORD_SIZE] = id;
}

void PER_SetLength(Uint8 length)
{
    PER_CURRENT[PER_COUNT * PER_RECORD_SIZE + 1] = length;
}

void PER_RestoreData(void)
{
    PerRecovery work;

    work.dst = PER_CURRENT;
    work.src = PER_PREVIOUS;
    work.port = PER_PORTS;
    work.previous = PER_OLD_PORTS;
    work.complete = PER_COUNT;
    work.headers = PER_PORT_COUNT;
    if (!PER_RestorePort(&work)) {
        return;
    }
    if (!PER_RestorePort(&work)) {
        return;
    }
}

Uint8 PER_RestorePort(PerRecovery *work)
{
    Sint32 missing, copy, skip, dst, src, i;

    if (work->headers <= 0) {
        work->port->status = work->previous->status;
        work->port->count = work->previous->count;
    } else {
        work->headers--;
    }
    if (work->port->count <= work->complete) {
        copy = 0;
        missing = 0;
        skip = work->previous->count;
        dst = work->port->count;
        src = work->previous->count;
        work->complete -= work->port->count;
    } else {
        dst = work->complete;
        if (work->port->count <= work->previous->count) {
            copy = work->port->count - work->complete;
            missing = 0;
            src = work->complete;
            skip = work->previous->count - work->port->count;
        } else {
            skip = 0;
            if (work->previous->count <= work->complete) {
                copy = 0;
                missing = work->port->count - work->complete;
                src = work->previous->count;
            } else {
                copy = work->previous->count - work->complete;
                missing = work->port->count - work->previous->count;
                src = work->complete;
            }
        }
        work->complete = 0;
    }
    while (copy > 0) {
        work->dst[dst * PER_RECORD_SIZE] = work->src[src * PER_RECORD_SIZE];
        work->dst[dst * PER_RECORD_SIZE + 1] = work->src[src * PER_RECORD_SIZE + 1];
        for (i = 0; i < PER_PAYLOAD; i++) {
            work->dst[dst * PER_RECORD_SIZE + i + 2] = work->src[src * PER_RECORD_SIZE + i + 2];
        }
        PER_COUNT++;
        if (PER_COUNT >= PER_CAPACITY) {
            return 0;
        }
        src++;
        dst++;
        copy--;
    }
    while (missing > 0) {
        work->dst[dst * PER_RECORD_SIZE] = 0xF0;
        work->dst[dst * PER_RECORD_SIZE + 1] = 0x0F;
        PER_COUNT++;
        if (PER_COUNT >= PER_CAPACITY) {
            return 0;
        }
        src++;
        dst++;
        missing--;
    }
    if (skip > 0) {
        src += skip * PER_RECORD_SIZE;
    }
    work->dst += PER_RECORD_SIZE * work->port->count;
    work->src += PER_RECORD_SIZE * work->previous->count;
    work->port++;
    work->previous++;
    return 1;
}

Uint32 PER_GetMask(void)
{
    Uint32 mask = (PER_ReadSR() & 0xF0) >> 4;

    return mask;
}

void PER_SetMask(register Uint32 mask)
{
    Uint32 sr = PER_ReadSR();

    sr &= ~0xF0UL;
    sr |= mask << 4;
    PER_WriteSR(sr);
}

void PER_WriteSR(register Uint32 sr)
{
    SH2_SET_SR_BARRIER(sr);
}

Uint32 PER_ReadSR(void)
{
    Uint32 sr;

    SH2_GET_SR(sr);
    return sr;
}

__asm__(".balignw 4, 0");
