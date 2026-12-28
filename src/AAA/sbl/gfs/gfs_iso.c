#include "saturn/gfs_iso.h"
#include "cygnus/reent.h"

#define ISO_BLOCK_SIZE 2048

void GFS_InitIsoStream(IsoStream *stream, GfsFile *file);

/* A directory starts with self and parent records. Both formats mark the
 * last slot actually visited, not the last slot of the supplied array. */
Sint32 GFS_ReadShortEntries(GfsFile *file, GfsFileInfo *first, Sint32 capacity)
{
    GfsFileInfo *entry;
    IsoStream stream;
    IsoRecord record;
    Sint32 count, result;

    entry = first;
    GFS_InitIsoStream(&stream, file);
    for (count = 0; capacity > 0; entry++, capacity--, count++) {
        result = GFS_ReadIsoRecord(&stream, &record);
        if (result) {
            return result;
        }
        if (!record.length) {
            break;
        }
        GFS_CopyRecordInfo(entry, &record);
    }
    (--entry)->flags |= 1;
    return count;
}

Sint32 GFS_ReadNamedEntries(GfsFile *file, GfsNamedEntry *first, Sint32 capacity)
{
    GfsNamedEntry *entry;
    IsoStream stream;
    IsoRecord record;
    Sint32 count, result;

    entry = first;
    GFS_InitIsoStream(&stream, file);
    for (count = 0; capacity > 0; entry++, capacity--, count++) {
        result = GFS_ReadIsoRecord(&stream, &record);
        if (result) {
            return result;
        }
        if (!record.length) {
            break;
        }
        if (count > 2 && !strncmp(entry[-1].name, record.name, 12)) {
            continue;
        }
        GFS_CopyRecordInfo(&entry->info, &record);
        strncpy(entry->name, record.name, 12);
    }
    (--entry)->info.flags |= 1;
    return count;
}

/* The TOC and directory sector buffer share the drive scratch area. */
void GFS_InitIsoStream(IsoStream *stream, GfsFile *file)
{
    stream->file = file;
    stream->buffer = g_gfs_work->scratch.sector;
    stream->offset = -1;
    stream->sectors = file->reader.sectors;
    stream->sector = 0;
}

Sint32 GFS_ReadIso(IsoStream *stream, Uint8 *out, Sint32 bytes)
{
    Sint32 result;
    Uint32 count;

    if (!stream->file) {
        memset(out, 0, bytes);
        return 0;
    }
    if (stream->offset == -1 || stream->offset >= ISO_BLOCK_SIZE) {
        result = GFS_ReadFile(stream->file, 1, stream->buffer, ISO_BLOCK_SIZE);
        if (result != ISO_BLOCK_SIZE) {
            if (result < 0) {
                return result;
            }
            return -1;
        }
        stream->offset = 0;
    }
    count = ISO_BLOCK_SIZE - stream->offset;
    count = (Sint32)count < bytes ? count : bytes;
    memcpy(out, stream->buffer + stream->offset, count);
    stream->offset += count;
    if ((Sint32)count < bytes) {
        bytes -= count;
        result = GFS_ReadFile(stream->file, 1, stream->buffer, ISO_BLOCK_SIZE);
        if (result != ISO_BLOCK_SIZE) {
            if (result < 0) {
                return result;
            }
            return -1;
        }
        memcpy(out + count, stream->buffer, bytes);
        stream->offset = bytes;
    }
    return 0;
}

Uint8 GFS_IsoByte(IsoStream *stream, Sint32 *error)
{
    Uint8 value;

    *error = GFS_ReadIso(stream, &value, 1);
    return value;
}

Uint16 GFS_IsoWord(IsoStream *stream, Sint32 *error)
{
    Uint16 value;

    *error = GFS_ReadIso(stream, (Uint8 *)&value, 2);
    return value;
}

/* ISO 9660 stores both byte orders. The SH-2 reads the second copy. */
Uint16 GFS_IsoBothWord(IsoStream *stream, Sint32 *error)
{
    Uint16 little, big;

    *error = GFS_ReadIso(stream, (Uint8 *)&little, 2);
    if (*error) {
        return 0;
    }
    *error = GFS_ReadIso(stream, (Uint8 *)&big, 2);
    if (*error) {
        return 0;
    }
    return big;
}

Uint32 GFS_IsoBothLong(IsoStream *stream, Sint32 *error)
{
    Uint32 little, big;

    *error = GFS_ReadIso(stream, (Uint8 *)&little, 4);
    if (*error) {
        return 0;
    }
    *error = GFS_ReadIso(stream, (Uint8 *)&big, 4);
    if (*error) {
        return 0;
    }
    return big;
}

Uint32 GFS_IsoLong(IsoStream *stream, Sint32 *error)
{
    Uint32 value;

    *error = GFS_ReadIso(stream, (Uint8 *)&value, 4);
    return value;
}

/* A zero-length record marks the unused tail of a directory sector. */
Uint8 GFS_IsoRecordLength(IsoStream *stream, Sint32 *error)
{
    Uint8 length = GFS_IsoByte(stream, error);
    Sint32 result;

    if (*error) {
        return 0;
    }
    if (length) {
        return length;
    }
    if (++stream->sector >= stream->sectors) {
        return 0;
    }
    result = GFS_ReadFile(stream->file, 1, stream->buffer, ISO_BLOCK_SIZE);
    if (result != ISO_BLOCK_SIZE) {
        if (result > 0) {
            *error = -1;
        } else {
            *error = result;
        }
        return 0;
    }
    stream->offset = 0;
    length = GFS_IsoByte(stream, error);
    if (*error) {
        return 0;
    }
    return length;
}
