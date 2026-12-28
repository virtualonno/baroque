#include "saturn/cdc.h"

Sint32 CDC_GetBufferSize(Sint32 *capacity, Sint32 *partitions,
                         Sint32 *free_sectors)
{
    Sint32 result;
    CdcPacket request, *command = &request;
    CdcPacket reply, *response;

    CDC_CLEAR_PACKET(command);
    response = &reply;
    command->byte[0] = 0x50;
    result = CDC_Request(0, command, response);
    *free_sectors = response->word[1];
    *partitions = response->byte[4];
    *capacity = response->word[3];
    return result;
}

Sint32 CDC_GetSectorCount(Sint32 partition, Sint32 *count)
{
    Sint32 result;
    CdcPacket request, *command = &request;
    CdcPacket reply, *response;

    CDC_CLEAR_PACKET(command);
    response = &reply;
    command->byte[0] = 0x51;
    command->byte[4] = partition;
    result = CDC_Request(0, command, response);
    *count = response->word[3];
    return result;
}

Sint32 CDC_CalcActualSize(Sint32 partition, Sint32 offset, Sint32 count)
{
    Sint32 result;
    CdcPacket request, *command = &request;

    CDC_CLEAR_PACKET(command);
    command->byte[0] = 0x52;
    command->word[1] = offset;
    command->byte[4] = partition;
    command->word[3] = count;
    result = CDC_Control(CDC_HIRQ_ESEL, command);
    return result;
}

Sint32 CDC_GetActualSize(Sint32 *words)
{
    Sint32 result;
    CdcPacket request, *command = &request;
    CdcPacket reply, *response;

    CDC_CLEAR_PACKET(command);
    response = &reply;
    command->byte[0] = 0x53;
    result = CDC_SelectorResult(command, response);
    *words = response->data[0] & CDC_VALUE_MASK;
    return result;
}

Sint32 CDC_SelectorResult(CdcPacket *command, CdcPacket *response)
{
    Sint32 result;
    Uint32 flags;

    flags = CDC_GetHirq();
    if (!(flags & CDC_HIRQ_ESEL)) {
        return -1;
    }
    result = CDC_Request(0, command, response);
    return result;
}

Sint32 CDC_GetSectorInfo(Sint32 partition, Sint32 offset, CdcSectorInfo *info)
{
    Sint32 result;
    CdcPacket request, *command = &request;
    CdcPacket reply, *response;

    CDC_CLEAR_PACKET(command);
    response = &reply;
    command->byte[0] = 0x54;
    command->word[1] = offset;
    command->byte[4] = partition;
    result = CDC_Request(0, command, response);
    info->fad = response->data[0] & CDC_VALUE_MASK;
    info->file = response->byte[4];
    info->channel = response->byte[5];
    info->submode = response->byte[6];
    info->coding = response->byte[7];
    return result;
}

Sint32 CDC_SearchFad(Sint32 partition, Sint32 offset, Sint32 fad)
{
    Sint32 result;
    CdcPacket request, *command = &request;

    CDC_CLEAR_PACKET(command);
    command->byte[0] = 0x55;
    command->word[1] = offset;
    command->data[1] = fad;
    command->byte[4] = partition;
    result = CDC_Control(CDC_HIRQ_ESEL, command);
    return result;
}

Sint32 CDC_GetSearchResult(Sint32 *partition, Sint32 *offset, Sint32 *fad)
{
    Sint32 result;
    CdcPacket request, *command = &request;
    CdcPacket reply, *response;

    CDC_CLEAR_PACKET(command);
    response = &reply;
    command->byte[0] = 0x56;
    result = CDC_SelectorResult(command, response);
    *offset = response->word[1];
    *partition = response->byte[4];
    *fad = response->data[1] & CDC_VALUE_MASK;
    return result;
}

Sint32 CDC_SetSectorLength(Sint32 read_mode, Sint32 write_mode)
{
    Sint32 result;
    CdcPacket request, *command = &request;

    CDC_CLEAR_PACKET(command);
    command->byte[0] = 0x60;
    command->byte[1] = read_mode;
    command->byte[2] = write_mode;
    result = CDC_Control(CDC_HIRQ_ESEL, command);
    return result;
}

Sint32 CDC_GetSectorData(Sint32 partition, Sint32 offset, Sint32 count)
{
    Sint32 result;
    CdcPacket request, *command = &request;

    CDC_CLEAR_PACKET(command);
    command->byte[0] = 0x61;
    command->word[1] = offset;
    command->byte[4] = partition;
    command->word[3] = count;
    result = CDC_Control(CDC_HIRQ_EHST, command);
    return result;
}

Sint32 CDC_DeleteSectorData(Sint32 partition, Sint32 offset, Sint32 count)
{
    Sint32 result;
    CdcPacket request, *command = &request;

    CDC_CLEAR_PACKET(command);
    command->byte[0] = 0x62;
    command->word[1] = offset;
    command->byte[4] = partition;
    command->word[3] = count;
    result = CDC_Control(CDC_HIRQ_EHST, command);
    return result;
}

Sint32 CDC_GetDeleteSectorData(Sint32 partition, Sint32 offset, Sint32 count)
{
    Sint32 result;
    CdcPacket request, *command = &request;

    CDC_CLEAR_PACKET(command);
    command->byte[0] = 0x63;
    command->word[1] = offset;
    command->byte[4] = partition;
    command->word[3] = count;
    result = CDC_Control(CDC_HIRQ_EHST, command);
    return result;
}

Sint32 CDC_PutSectorData(Sint32 filter, Sint32 count)
{
    Sint32 result;
    CdcPacket request, *command = &request;

    CDC_CLEAR_PACKET(command);
    command->byte[0] = 0x64;
    command->byte[4] = filter;
    command->word[3] = count;
    result = CDC_Control(CDC_HIRQ_EHST, command);
    return result;
}

Sint32 CDC_CopySectorData(Sint32 partition, Sint32 offset, Sint32 count,
                          Sint32 filter)
{
    Sint32 result;
    CdcPacket request, *command = &request;

    CDC_CLEAR_PACKET(command);
    command->byte[0] = 0x65;
    command->byte[1] = filter;
    command->word[1] = offset;
    command->byte[4] = partition;
    command->word[3] = count;
    result = CDC_Control(CDC_HIRQ_ECPY, command);
    return result;
}

Sint32 CDC_MoveSectorData(Sint32 partition, Sint32 offset, Sint32 count,
                          Sint32 filter)
{
    Sint32 result;
    CdcPacket request, *command = &request;

    CDC_CLEAR_PACKET(command);
    command->byte[0] = 0x66;
    command->byte[1] = filter;
    command->word[1] = offset;
    command->byte[4] = partition;
    command->word[3] = count;
    result = CDC_Control(CDC_HIRQ_ECPY, command);
    return result;
}

Sint32 CDC_GetCopyError(Sint32 *error)
{
    Sint32 result;
    CdcPacket request, *command = &request;
    CdcPacket reply, *response;

    CDC_CLEAR_PACKET(command);
    response = &reply;
    command->byte[0] = 0x67;
    result = CDC_Request(0, command, response);
    *error = response->byte[1];
    return result;
}
