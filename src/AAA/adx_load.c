#include "baroque/adx.h"
#include "saturn/cdc.h"
#include "saturn/gfs.h"

Sint32 adx_file_load_by_id(Sint32 id, Sint32 offset, Uint8 *buf, Sint32 size)
{
    AdxCdHandle *file;
    Uint8 *dst = buf;
    Sint32 sectors, count, bytes;

    file = GFS_Open(id);
    if (file == NULL) {
        return 0;
    }
    sectors = GFS_GetFileSectors(file);
    if (offset > 0) {
        adx_file_seek_relative(file, offset, 0);
    }
    sectors -= offset;
    bytes = 0;
    while (sectors > 0) {
        count = sectors;
        if (dst == NULL) {
            bytes += GFS_Fread(file, count, NULL, size - bytes);
        } else {
            bytes += GFS_Fread(file, count, dst + bytes, size - bytes);
        }
        sectors -= count;
    }
    GFS_Close(file);
    return bytes;
}

Sint32 adx_file_load_by_name(const char *name, Sint32 offset, Uint8 *buf, Sint32 size)
{
    Sint32 result;

    if (name != NULL) {
        result = adx_file_load_by_id(GFS_NameToId(name), offset, buf, size);
    } else {
        result = 0;
    }
    return result;
}

Sint32 adx_file_recover_drive(void)
{
    CdcPlay play;
    Sint32 result = 0;
    Sint32 mask = adx_cd_lock();

    if (adx_cd_get_stat(NULL) == 9) {
        play.start.type = CDC_POSITION_END;
        play.end.type = CDC_POSITION_END;
        play.mode = CDC_PLAY_MODE_REPEAT;
        CDC_Play(&play);
        result = 1;
    }
    adx_cd_unlock(mask);
    return result;
}

Sint32 adx_file_drive_status(Sint32 *fad)
{
    return adx_cd_get_stat(fad);
}
