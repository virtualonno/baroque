#include "saturn/cdc.h"

Sint32 CDC_Play(const CdcPlay *play)
{
    Sint32 result;
    CdcPacket request, *command = &request;

    CDC_CLEAR_PACKET(command);
    command->byte[0] = 0x10;
    CDC_EncodePosition(&play->start, &command->byte[1]);
    command->byte[4] = play->mode;
    CDC_EncodePosition(&play->end, &command->byte[5]);
    result = CDC_Control(0, command);
    return result;
}

/* Encode either a track/index pair or a 23-bit frame address. */
void CDC_EncodePosition(const CdcPosition *pos, Uint8 *dest)
{
    switch (pos->type) {
    case CDC_POSITION_TRACK_INDEX:
        dest[0] = 0;
        dest[1] = pos->address.track_index.track;
        dest[2] = pos->address.track_index.index;
        break;
    case CDC_POSITION_FAD:
        dest[0] = ((const Uint8 *)&pos->address.fad)[1] | 0x80;
        dest[1] = ((const Uint8 *)&pos->address.fad)[2];
        dest[2] = ((const Uint8 *)&pos->address.fad)[3];
        break;
    case CDC_POSITION_END:
        dest[0] = 0xFF;
        dest[1] = 0xFF;
        dest[2] = 0xFF;
        break;
    case CDC_POSITION_NONE:
    default:
        dest[0] = 0;
        dest[1] = 0;
        dest[2] = 0;
        break;
    }
    return;
}

Sint32 CDC_Seek(const CdcPosition *pos)
{
    Sint32 result;
    CdcPacket request, *command = &request;

    CDC_CLEAR_PACKET(command);
    command->byte[0] = 0x11;
    CDC_EncodePosition(pos, &command->byte[1]);
    result = CDC_Control(0, command);
    return result;
}

Sint32 CDC_Scan(Sint32 direction)
{
    Sint32 result;
    CdcPacket request, *command = &request;

    CDC_CLEAR_PACKET(command);
    command->byte[0] = 0x12;
    command->byte[1] = direction;
    result = CDC_Control(0, command);
    return result;
}
