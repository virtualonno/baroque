#include "saturn/gfs_cd.h"
#include "cygnus/reent.h"

const Uint8 g_gfs_iso_signature[6] = "\001CD001";

__asm__(".align 2");


Sint32 GFS_ReadVolume(Uint8 *buffer)
{
    GfsFileInfo info;
    GfsError error;
    GfsFile *file;
    Sint32 result;

    /* The primary volume descriptor occupies logical block 16. */
    info.fad = GFS_GetSessionStart() + 150 + 16;
    info.size = GFS_SECTOR_SIZE_STANDARD;
    info.id = 0;
    info.flags = 0;
    info.unit = 0;
    info.gap = 0;
    file = GFS_AllocHandle();
    file = GFS_InitFileReader(file, &info, 0);
    if (!file) {
        return -1;
    }
    result = GFS_ReadFile(file, 1, buffer, GFS_SECTOR_SIZE_STANDARD);
    if (result != GFS_SECTOR_SIZE_STANDARD) {
        return -1;
    }
    GFS_GetError(&error);
    result = error.code;
    if (!result && memcmp(buffer, g_gfs_iso_signature, 6)) {
        result = GFS_ERROR_NO_MEMORY;
    }
    GFS_CloseFile(file);
    return result;
}

Sint32 GFS_GetRootInfo(GfsFileInfo *info)
{
    Uint8 *record;
    Sint32 size, result;

    if (!(g_gfs_work->flags & 1)) {
        return -2;
    }
    result = GFS_ReadVolume(g_gfs_work->scratch.sector);
    if (result) {
        return result;
    }
    /* Both extent and byte count have unaligned big-endian copies. */
    record = g_gfs_work->scratch.sector + 156;
    memcpy(&info->fad, record + 6, 4);
    info->fad += 150;
    if ((Sint32)info->fad <= 165) {
        return -3;
    }
    memcpy(&size, record + 14, 4);
    if (size <= 0) {
        return -3;
    }
    info->size = (size + 2047) / 2048 * 2048;
    info->id = 0;
    info->flags = 0x80;
    info->unit = 0;
    info->gap = 0;
    return 0;
}

Sint32 GFS_ReadRoot(const GfsDirectory *dir)
{
    GfsFileInfo info;
    GfsFile *file;
    Sint32 result;

    result = GFS_GetRootInfo(&info);
    file = NULL;
    if (!result) {
        file = GFS_AllocHandle();
        file = GFS_InitFileReader(file, &info, 0);
    }
    if ((g_gfs_work->flags & 1) && !file) {
        return result;
    }
    result = GFS_ReadDirectory(file, dir, info.size);
    if (file) {
        GFS_CloseFile(file);
    }
    return result;
}
