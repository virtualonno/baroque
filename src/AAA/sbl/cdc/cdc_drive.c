#include "saturn/cdc.h"
#include "saturn/sh2.h"

extern void CDC_DriveWriteSR(Uint32 sr);
Sint32 CDC_ReadPeriodic(CdcPacket *response);
Sint32 CDC_EndTransfer(Sint32 *words);
Sint32 CDC_GetDriveMask(void);
void CDC_SetDriveMask(register Sint32 level);
Uint32 CDC_GetDriveSr(void);

Sint32 CDC_GetStatus(CdcStatus *status)
{
    Sint32 result;
    CdcPacket request, *command = &request;
    CdcPacket reply, *response;

    CDC_CLEAR_PACKET(command);
    response = &reply;
    command->byte[0] = 0x00;
    result = CDC_Dispatch(0, command, response, TRUE);
    CDC_DecodeStatus(response, status);
    return result;
}

Sint32 CDC_GetLastStatus(CdcStatus *status)
{
    return CDC_CopyStatus(status);
}

Sint32 CDC_GetPeriodicStatus(CdcStatus *status)
{
    Sint32 result;
    CdcPacket reply, *response = &reply;

    result = CDC_ReadPeriodic(response);
    if (result) {
        return result;
    }
    CDC_DecodeStatus(response, status);
    if (status->status == 0xFF || !(status->status & 0x20)) {
        result = -8;
    }
    return result;
}

/* The CD block can replace its periodic report between word reads. */
Sint32 CDC_ReadPeriodic(CdcPacket *response)
{
    Sint32 result, level, retry;
    CdcPacket copy, *check = &copy;

    result = CDC_TIMEOUT;
    for (retry = 0; retry < 100; retry++) {
        level = CDC_GetDriveMask();
        CDC_SetDriveMask(15);
        CDC_ReadResponse(response);
        CDC_ReadResponse(check);
        CDC_SetDriveMask(level);
        if (response->data[0] == check->data[0] &&
            response->data[1] == check->data[1]) {
            result = 0;
            break;
        }
    }
    return result;
}

Sint32 CDC_GetHardwareInfo(CdcHardware *info)
{
    Sint32 result;
    CdcPacket request, *command = &request;
    CdcPacket reply, *response;

    CDC_CLEAR_PACKET(command);
    response = &reply;
    command->byte[0] = 0x01;
    result = CDC_Request(0, command, response);
    info->hardware = response->byte[2];
    info->revision = response->byte[3];
    info->mpeg = response->byte[5];
    info->mpeg_version = response->byte[6];
    info->reserved = response->byte[7];
    return result;
}

Sint32 CDC_GetToc(Uint32 *toc)
{
    Sint32 result;
    CdcPacket request, *command = &request;
    CdcPacket reply, *response;
    Sint32 words;

    CDC_CLEAR_PACKET(command);
    response = &reply;
    command->byte[0] = 0x02;
    result = CDC_Request(0, command, response);
    if (result) {
        return result;
    }
    words = response->data[0] & CDC_VALUE_MASK;
    result = CDC_ReadWords(words, toc);
    return result;
}

Sint32 CDC_GetSession(Sint32 session, Uint32 *info)
{
    Sint32 result;
    CdcPacket request, *command = &request;
    CdcPacket reply, *response;

    CDC_CLEAR_PACKET(command);
    response = &reply;
    command->byte[0] = 0x03;
    command->byte[1] = session;
    result = CDC_Request(0, command, response);
    *info = response->data[1];
    return result;
}

Sint32 CDC_Init(Sint32 mode, Sint32 standby, Sint32 ecc, Sint32 retry)
{
    Sint32 result;
    CdcPacket request, *command = &request;

    CDC_CLEAR_PACKET(command);
    command->byte[0] = 0x04;
    command->byte[1] = mode;
    command->word[1] = standby;
    command->byte[6] = ecc;
    command->byte[7] = retry;
    if ((mode & 0x81) == 1) {
        CDC_Delay(10500);
        CDC_LatchHirq(CDC_HIRQ_CMOK | CDC_HIRQ_ESEL);
        result = CDC_Control(CDC_HIRQ_ESEL, command);
        if (!result) {
            CDC_ResetHirq();
        }
    } else {
        result = CDC_Control(0, command);
    }
    return result;
}

Sint32 CDC_OpenTray(void)
{
    Sint32 result;
    CdcPacket request, *command = &request;

    CDC_CLEAR_PACKET(command);
    command->byte[0] = 0x05;
    result = CDC_Control(0, command);
    return result;
}

Sint32 CDC_WaitDataReady(Bool check_end)
{
    Sint32 result, words;
    Uint32 mask, pending;

    mask = CDC_HIRQ_DRDY;
    if (check_end == TRUE) {
        mask |= CDC_HIRQ_EHST;
    }
    result = CDC_WaitHirq(mask, &pending);
    if (check_end == TRUE && !result && (pending & CDC_HIRQ_EHST)) {
        result = -4;
    }
    if (result) {
        CDC_EndTransfer(&words);
    }
    CDC_WriteHirq(~CDC_HIRQ_DRDY);
    return result;
}

Sint32 CDC_EndTransfer(Sint32 *words)
{
    Sint32 result;
    CdcPacket request, *command = &request;
    CdcPacket reply, *response;

    CDC_CLEAR_PACKET(command);
    response = &reply;
    command->byte[0] = 0x06;
    result = CDC_Request(0, command, response);
    *words = response->data[0] & CDC_VALUE_MASK;
    CDC_WriteHirq(~CDC_HIRQ_DRDY);
    return result;
}

Sint32 CDC_GetDriveMask(void)
{
    Sint32 level;

    level = (CDC_GetDriveSr() & 0xF0) >> 4;
    return level;
}

void CDC_SetDriveMask(register Sint32 level)
{
    Uint32 sr;

    sr = CDC_GetDriveSr();
    sr &= ~0xF0;
    sr |= level << 4;
    CDC_DriveWriteSR(sr);
}

void CDC_DriveWriteSR(register Uint32 sr)
{
    SH2_SET_SR_BARRIER(sr);
}

Uint32 CDC_GetDriveSr(void)
{
    Uint32 sr;
    SH2_GET_SR(sr);
    return sr;
}

__asm__(".balignw 4, 0");
