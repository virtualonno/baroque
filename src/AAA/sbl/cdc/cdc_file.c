#include "saturn/cdc.h"

Sint32 CDC_ChangeDirectory(Sint32 filter, Sint32 id)
{
    Sint32 result;
    CdcPacket request, *command = &request;

    CDC_CLEAR_PACKET(command);
    command->byte[0] = 0x70;
    command->data[1] = id;
    command->byte[4] = filter;
    result = CDC_Control(CDC_HIRQ_EFLS, command);
    return result;
}

Sint32 CDC_ReadDirectory(Sint32 filter, Sint32 id)
{
    Sint32 result;
    CdcPacket request, *command = &request;

    CDC_CLEAR_PACKET(command);
    command->byte[0] = 0x71;
    command->data[1] = id;
    command->byte[4] = filter;
    result = CDC_Control(CDC_HIRQ_EFLS, command);
    return result;
}

Sint32 CDC_GetFileScope(Sint32 *first, Sint32 *count, Sint32 *attributes)
{
    Sint32 result;
    CdcPacket request, *command = &request;
    CdcPacket reply, *response;

    CDC_CLEAR_PACKET(command);
    response = &reply;
    command->byte[0] = 0x72;
    result = CDC_Request(0, command, response);
    *count = response->word[1];
    *attributes = response->byte[4];
    *first = response->data[1] & CDC_VALUE_MASK;
    return result;
}

Sint32 CDC_GetFileInfo(Sint32 id, void *buffer)
{
    Sint32 result, words;
    CdcPacket request, *command = &request;
    CdcPacket reply, *response;

    CDC_CLEAR_PACKET(command);
    response = &reply;
    command->byte[0] = 0x73;
    command->data[1] = id;
    command->byte[4] = 0;
    result = CDC_Request(0, command, response);
    if (result) {
        return result;
    }
    words = response->data[0] & CDC_VALUE_MASK;
    result = CDC_ReadWords(words, buffer);
    return result;
}

Sint32 CDC_ReadFile(Sint32 filter, Sint32 id, Sint32 offset)
{
    Sint32 result;
    CdcPacket request, *command = &request;

    CDC_CLEAR_PACKET(command);
    command->data[0] = offset;
    command->byte[0] = 0x74;
    command->data[1] = id;
    command->byte[4] = filter;
    result = CDC_Control(CDC_HIRQ_EFLS, command);
    return result;
}

Sint32 CDC_AbortFile(void)
{
    Sint32 result;
    CdcPacket request, *command = &request;

    CDC_CLEAR_PACKET(command);
    command->byte[0] = 0x75;
    CDC_LatchHirq(CDC_HIRQ_EFLS);
    result = CDC_Control(CDC_HIRQ_EFLS, command);
    return result;
}
