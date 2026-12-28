#if !defined(SATURN_GFS_ISO_H)
#define SATURN_GFS_ISO_H

#include "saturn/gfs_cd.h"

typedef struct IsoStream {
    GfsFile *file;
    Uint8 *buffer;
    Sint32 offset;
    Sint32 sector;
    Sint32 sectors;
} IsoStream;

typedef struct IsoRecord {
    Uint32 fad;
    Uint32 size;
    Uint8 length;
    Uint8 flags;
    Uint8 unit;
    Uint8 gap;
    char name[12];
    Uint8 reserved;
    Uint8 id;
} IsoRecord;

Sint32 GFS_ReadShortEntries(GfsFile *file, GfsFileInfo *first, Sint32 capacity);
Sint32 GFS_ReadNamedEntries(GfsFile *file, GfsNamedEntry *first, Sint32 capacity);
extern Sint32 GFS_ReadIsoRecord(IsoStream *stream, IsoRecord *record);
Uint8 GFS_IsoByte(IsoStream *stream, Sint32 *error);
Uint16 GFS_IsoWord(IsoStream *stream, Sint32 *error);
Uint16 GFS_IsoBothWord(IsoStream *stream, Sint32 *error);
Uint32 GFS_IsoBothLong(IsoStream *stream, Sint32 *error);
Uint32 GFS_IsoLong(IsoStream *stream, Sint32 *error);
Uint8 GFS_IsoRecordLength(IsoStream *stream, Sint32 *error);
void GFS_CopyRecordInfo(GfsFileInfo *info, const IsoRecord *record);

#endif
