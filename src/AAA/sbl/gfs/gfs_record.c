#include "saturn/gfs_iso.h"

/* The ISO directory reader copies these names a halfword at a time. */
const char gfs_current_dir[] = ".";
const char gfs_parent_dir[] = "..";


Sint32 GFS_ReadIsoRecord(IsoStream *stream, IsoRecord *record)
{
    Sint32 error, i, used, flags;
    Uint8 length;
    char *dst, *extension;
    char c = 0;

    /* Fixed ISO 9660 fields, including the seven-byte recording time. */
    if (!stream->file) {
        record->length = 0;
        return 0;
    }
    record->length = GFS_IsoRecordLength(stream, &error);
    if (error)
        return error;
    if (!record->length) return 0;
    GFS_IsoByte(stream, &error);
    if (error)
        return error;
    record->fad = GFS_IsoBothLong(stream, &error) + 150;
    if (error)
        return error;
    record->size = GFS_IsoBothLong(stream, &error);
    if (error)
        return error;
    for (i = 0; i < 7; i++) {
        GFS_IsoByte(stream, &error);
        if (error)
            return error;
    }
    flags = GFS_IsoByte(stream, &error);
    if (error)
        return error;
    record->unit = GFS_IsoByte(stream, &error);
    if (error)
        return error;
    record->gap = GFS_IsoByte(stream, &error);
    if (error)
        return error;
    GFS_IsoBothWord(stream, &error);
    if (error)
        return error;
    length = GFS_IsoByte(stream, &error);
    if (error)
        return error;

    /* Keep an 8.3 name, but consume the complete identifier and version. */
    used = 33 + length;
    dst = record->name;
    extension = dst;
    i = 0;
    while (i < (length > 8 ? 8 : length)) {
        c = GFS_IsoByte(stream, &error);
        i++;
        if (error)
            return error;
        if (c == ';')
            break;
        *dst++ = c;
        if (c == '.') {
            extension = dst;
            break;
        }
    }
    if (c == ';') {
        while (i < length) {
            GFS_IsoByte(stream, &error);
            i++;
            if (error)
                return error;
        }
    } else if (c != '.') {
        while (i < length) {
            c = GFS_IsoByte(stream, &error);
            i++;
            if (error)
                return error;
            if (c == '.') {
                *dst++ = c;
                extension = dst;
                break;
            }
        }
    }
    while (i < length) {
        c = GFS_IsoByte(stream, &error);
        i++;
        if (error)
            return error;
        if (c == ';') {
            while (i < length) {
                GFS_IsoByte(stream, &error);
                i++;
                if (error)
                    return error;
            }
            break;
        }
        if (dst - extension < 4 && dst - record->name < 12)
            *dst++ = c;
    }
    if (dst - record->name < 12)
        *dst = 0;
    if ((length + 1) & 1) {
        GFS_IsoByte(stream, &error);
        if (error)
            return error;
        used++;
    }

    /* ISO identifiers 0 and 1 map to the resident "." and ".." strings. */
    if (record->name[0] == 0) {
        *(SaturnUint16Alias *)record->name = *(const SaturnUint16Alias *)gfs_current_dir;
    } else if (record->name[0] == 1) {
        const Uint16 *parent = (const Uint16 *)gfs_parent_dir;
        *(SaturnUint16Alias *)record->name = *parent++;
        record->name[2] = *(const char *)parent;
    }

    /* Sega system-use data supplies file attributes and the file ID. */
    if (used < record->length) {
        GFS_IsoLong(stream, &error);
        if (error)
            return error;
        record->flags = GFS_IsoByte(stream, &error) & 0xF8;
        if (error)
            return error;
        GFS_IsoByte(stream, &error);
        if (error)
            return error;
        GFS_IsoWord(stream, &error);
        if (error)
            return error;
        record->id = GFS_IsoByte(stream, &error);
        if (error)
            return error;
        for (i = used + 9; i < record->length; i++) {
            GFS_IsoByte(stream, &error);
            if (error)
                return error;
        }
    } else {
        record->flags = (flags & 2) ? 128 : 0;
        record->id = 0;
    }
    return 0;
}

void GFS_CopyRecordInfo(GfsFileInfo *info, const IsoRecord *record)
{
    info->fad = record->fad;
    info->size = record->size;
    info->id = record->id;
    info->flags = record->flags;
    info->unit = record->unit;
    info->gap = record->gap;
}
