#include "saturn/cdc.h"
#include "saturn/sh2.h"

CdcStatus g_cdc_drive_status __attribute__((section(".cbss"))) = { 0 };

extern CdcStatus g_cdc_drive_status;
extern void CDC_StatusWriteSR(Uint32 sr);
Sint32 CDC_Dispatch(Uint32 required, CdcPacket *command, CdcPacket *response,
                    Bool full_status);
void CDC_DecodeStatus(CdcPacket *response, CdcStatus *status);
Sint32 CDC_GetStatusMask(void);
void CDC_SetStatusMask(register Sint32 level);
Uint32 CDC_GetStatusSr(void);

Sint32 CDC_Request(Uint32 required, CdcPacket *command, CdcPacket *response)
{
    return CDC_Dispatch(required, command, response, FALSE);
}

Sint32 CDC_Control(Uint32 required, CdcPacket *command)
{
    CdcPacket response;

    return CDC_Dispatch(required, command, &response, TRUE);
}

/* A query can reuse CR2-4 for its own data. Only refresh the position
 * when the command returns a complete drive report. */
Sint32 CDC_Dispatch(Uint32 required, CdcPacket *command, CdcPacket *response,
                    Bool full_status)
{
    Sint32 result, level;
    CdcStatus *status;

    result = CDC_ExecCommand(required, command, response);
    if (result) {
        return result;
    }
    level = CDC_GetStatusMask();
    CDC_SetStatusMask(15);
    status = &g_cdc_drive_status;
    if (full_status) {
        CDC_DecodeStatus(response, status);
    } else {
        status->status = response->byte[0];
    }
    CDC_SetStatusMask(level);
    return result;
}

Sint32 CDC_CopyStatus(CdcStatus *status)
{
    Sint32 level;

    level = CDC_GetStatusMask();
    CDC_SetStatusMask(15);
    *status = g_cdc_drive_status;
    CDC_SetStatusMask(level);
    return 0;
}

void CDC_DecodeStatus(CdcPacket *response, CdcStatus *status)
{
    status->status = response->byte[0];
    status->repeat = response->byte[1];
    status->control_address = response->byte[2];
    status->track = response->byte[3];
    status->index = response->byte[4];
    status->fad = response->data[1] & CDC_VALUE_MASK;
    return;
}

void CDC_Delay(Sint32 count)
{
    volatile Sint32 i[1];

    for (i[0] = count; i[0] > 0; i[0]--) {
    }
    return;
}

Sint32 CDC_GetStatusMask(void)
{
    Sint32 level;

    level = (CDC_GetStatusSr() & 0xF0) >> 4;
    return level;
}

void CDC_SetStatusMask(register Sint32 level)
{
    Uint32 sr;

    sr = CDC_GetStatusSr();
    sr &= ~0xF0;
    sr |= level << 4;
    CDC_StatusWriteSR(sr);
}

void CDC_StatusWriteSR(register Uint32 sr)
{
    SH2_SET_SR_BARRIER(sr);
}

Uint32 CDC_GetStatusSr(void)
{
    Uint32 sr;
    SH2_GET_SR(sr);
    return sr;
}

__asm__(".balignw 4, 0");
