#include "saturn/cdc.h"
#include "saturn/sh2.h"

Uint16 g_cdc_hirq_flags __attribute__((section(".cbss"))) = 0;

/* Pending completion bits survive intervening commands. */

extern Uint16 g_cdc_hirq_flags;
extern void CDC_HostWriteSR(Uint32 sr);
void CDC_WriteHirq(Uint32 flags);
Sint32 CDC_ExecHost(Uint32 required, CdcPacket *command, CdcPacket *response);
Sint32 CDC_WaitHirq(Uint32 mask, Uint32 *pending);
void CDC_WriteCommand(CdcPacket *command);
void CDC_ReadResponse(CdcPacket *response);
Sint32 CDC_GetHostMask(void);
void CDC_SetHostMask(register Sint32 level);
Uint32 CDC_GetHostSr(void);

CdcDataPort *CDC_GetDataPort(void)
{
    return CDC_DATA_PORT;
}

Uint32 CDC_GetHirq(void)
{
    return CDC_HIRQ;
}

void CDC_ClearHirq(Uint32 keep)
{
    g_cdc_hirq_flags |= CDC_HIRQ;
    keep |= CDC_HIRQ_CMOK;
    CDC_WriteHirq(keep);
    return;
}

void CDC_WriteHirq(Uint32 flags)
{
    CDC_HIRQ = flags;
    return;
}

void CDC_ResetHirq(void)
{
    CDC_WriteHirq(0x0BE1);
    g_cdc_hirq_flags = 0x0BE1;
    return;
}

void CDC_LatchHirq(Uint32 flags)
{
    g_cdc_hirq_flags |= flags;
    return;
}

Uint32 CDC_GetHirqMask(void)
{
    return CDC_HIRQMASK;
}

void CDC_SetHirqMask(Uint32 mask)
{
    CDC_HIRQMASK = mask;
    return;
}

volatile Uint16 *CDC_GetSubcodePort(void)
{
    return CDC_SUBCODE_PORT;
}

Sint32 CDC_ReadWords(Sint32 count, void *buffer)
{
    Sint32 result, i, words;
    Uint16 *dest;

    result = CDC_WaitDataReady(FALSE);
    if (result) {
        return result;
    }
    dest = buffer;
    for (i = 0; i < count; i++) {
        *dest = CDC_DATA;
        dest++;
    }
    result = CDC_EndTransfer(&words);
    if (!result && count != words) {
        result = -7;
    }
    return result;
}

Sint32 CDC_ExecCommand(Uint32 required, CdcPacket *command, CdcPacket *response)
{
    Sint32 result, level;

    level = CDC_GetHostMask();
    CDC_SetHostMask(15);
    result = CDC_ExecHost(required, command, response);
    CDC_SetHostMask(level);
    return result;
}

Sint32 CDC_ExecHost(Uint32 required, CdcPacket *command, CdcPacket *response)
{
    Sint32 result;
    Uint32 pending, status;

    g_cdc_hirq_flags |= CDC_HIRQ;
    if ((g_cdc_hirq_flags & required) != required) {
        return -1;
    }
    if (!(g_cdc_hirq_flags & CDC_HIRQ_CMOK)) {
        return -2;
    }
    CDC_WriteHirq(~(required | CDC_HIRQ_CMOK));
    g_cdc_hirq_flags &= ~CDC_HIRQ_CMOK;
    CDC_WriteCommand(command);
    result = CDC_WaitHirq(CDC_HIRQ_CMOK, &pending);
    if (result) {
        return result;
    }
    CDC_ReadResponse(response);
    status = response->byte[0];
    if (status == 0xFF) {
        result = -5;
    } else if (status & 0x80) {
        result = -6;
    }
    if (!result) {
        g_cdc_hirq_flags &= ~required;
    }
    return result;
}

Sint32 CDC_WaitHirq(Uint32 mask, Uint32 *pending)
{
    Sint32 i, result;
    Uint32 flags;

    result = CDC_TIMEOUT;
    for (i = 0; i < 0x240000; i++) {
        flags = CDC_HIRQ;
        if (flags & mask) {
            result = 0;
            *pending = flags;
            break;
        }
    }
    return result;
}

void CDC_WriteCommand(CdcPacket *command)
{
    CDC_CR1 = command->word[0];
    CDC_CR2 = command->word[1];
    CDC_CR3 = command->word[2];
    CDC_CR4 = command->word[3];
    return;
}

void CDC_ReadResponse(CdcPacket *response)
{
    response->word[0] = CDC_CR1;
    response->word[1] = CDC_CR2;
    response->word[2] = CDC_CR3;
    response->word[3] = CDC_CR4;
    return;
}

Sint32 CDC_GetHostMask(void)
{
    Sint32 level;

    level = (CDC_GetHostSr() & 0xF0) >> 4;
    return level;
}

void CDC_SetHostMask(register Sint32 level)
{
    Uint32 sr;

    sr = CDC_GetHostSr();
    sr &= ~0xF0;
    sr |= level << 4;
    CDC_HostWriteSR(sr);
}

void CDC_HostWriteSR(register Uint32 sr)
{
    SH2_SET_SR_BARRIER(sr);
}

Uint32 CDC_GetHostSr(void)
{
    Uint32 sr;
    SH2_GET_SR(sr);
    return sr;
}

__asm__(".balignw 4, 0");
