#include "saturn/cdc.h"

Sint32 CDC_SetFilterRange(Sint32 filter, Sint32 first, Sint32 count)
{
    Sint32 result;
    CdcPacket request, *command = &request;

    CDC_CLEAR_PACKET(command);
    command->data[0] = first;
    command->byte[0] = 0x40;
    command->data[1] = count;
    command->byte[4] = filter;
    result = CDC_Control(CDC_HIRQ_ESEL, command);
    return result;
}

Sint32 CDC_GetFilterRange(Sint32 filter, Sint32 *first, Sint32 *count)
{
    Sint32 result;
    CdcPacket request, *command = &request;
    CdcPacket reply, *response;

    CDC_CLEAR_PACKET(command);
    response = &reply;
    command->byte[0] = 0x41;
    command->byte[4] = filter;
    result = CDC_Request(0, command, response);
    *first = response->data[0] & CDC_VALUE_MASK;
    *count = response->data[1] & CDC_VALUE_MASK;
    return result;
}

Sint32 CDC_SetFilterSubheader(Sint32 filter, const CdcFilter *key)
{
    Sint32 result;
    CdcPacket request, *command = &request;

    CDC_CLEAR_PACKET(command);
    command->byte[0] = 0x42;
    command->byte[1] = key->channel;
    command->byte[2] = key->submode_mask;
    command->byte[3] = key->coding_mask;
    command->byte[4] = filter;
    command->byte[5] = key->file;
    command->byte[6] = key->submode;
    command->byte[7] = key->coding;
    result = CDC_Control(CDC_HIRQ_ESEL, command);
    return result;
}

Sint32 CDC_GetFilterSubheader(Sint32 filter, CdcFilter *key)
{
    Sint32 result;
    CdcPacket request, *command = &request;
    CdcPacket reply, *response;

    CDC_CLEAR_PACKET(command);
    response = &reply;
    command->byte[0] = 0x43;
    command->byte[4] = filter;
    result = CDC_Request(0, command, response);
    key->channel = response->byte[1];
    key->submode_mask = response->byte[2];
    key->coding_mask = response->byte[3];
    key->file = response->byte[5];
    key->submode = response->byte[6];
    key->coding = response->byte[7];
    return result;
}

Sint32 CDC_SetFilterMode(Sint32 filter, Sint32 mode)
{
    Sint32 result;
    CdcPacket request, *command = &request;

    CDC_CLEAR_PACKET(command);
    command->byte[0] = 0x44;
    command->byte[1] = mode;
    command->byte[4] = filter;
    result = CDC_Control(CDC_HIRQ_ESEL, command);
    return result;
}

Sint32 CDC_GetFilterMode(Sint32 filter, Sint32 *mode)
{
    Sint32 result;
    CdcPacket request, *command = &request;
    CdcPacket reply, *response;

    CDC_CLEAR_PACKET(command);
    response = &reply;
    command->byte[0] = 0x45;
    command->byte[4] = filter;
    result = CDC_Request(0, command, response);
    *mode = response->byte[1];
    return result;
}

Sint32 CDC_SetFilterConnection(Sint32 filter, Sint32 flags, Sint32 match,
                               Sint32 miss)
{
    Sint32 result;
    CdcPacket request, *command = &request;

    CDC_CLEAR_PACKET(command);
    command->byte[0] = 0x46;
    command->byte[1] = flags;
    command->byte[2] = match;
    command->byte[3] = miss;
    command->byte[4] = filter;
    result = CDC_Control(CDC_HIRQ_ESEL, command);
    return result;
}

Sint32 CDC_GetFilterConnection(Sint32 filter, Sint32 *match, Sint32 *miss)
{
    Sint32 result;
    CdcPacket request, *command = &request;
    CdcPacket reply, *response;

    CDC_CLEAR_PACKET(command);
    response = &reply;
    command->byte[0] = 0x47;
    command->byte[4] = filter;
    result = CDC_Request(0, command, response);
    *match = response->byte[2];
    *miss = response->byte[3];
    return result;
}

Sint32 CDC_ResetSelector(Sint32 flags, Sint32 selector)
{
    Sint32 result;
    CdcPacket request, *command = &request;

    CDC_CLEAR_PACKET(command);
    command->byte[0] = 0x48;
    command->byte[1] = flags;
    command->byte[4] = selector;
    result = CDC_Control(CDC_HIRQ_ESEL, command);
    return result;
}

Sint32 CDC_SetDeviceConnection(Sint32 filter)
{
    Sint32 result;
    CdcPacket request, *command = &request;

    CDC_CLEAR_PACKET(command);
    command->byte[0] = 0x30;
    command->byte[4] = filter;
    result = CDC_Control(CDC_HIRQ_ESEL, command);
    return result;
}

Sint32 CDC_GetDeviceConnection(Sint32 *filter)
{
    Sint32 result;
    CdcPacket request, *command = &request;
    CdcPacket reply, *response;

    CDC_CLEAR_PACKET(command);
    response = &reply;
    command->byte[0] = 0x31;
    result = CDC_Request(0, command, response);
    *filter = response->byte[4];
    return result;
}

Sint32 CDC_GetLastDestination(Sint32 *partition)
{
    Sint32 result;
    CdcPacket request, *command = &request;
    CdcPacket reply, *response;

    CDC_CLEAR_PACKET(command);
    response = &reply;
    command->byte[0] = 0x32;
    result = CDC_Request(0, command, response);
    *partition = response->byte[4];
    return result;
}
