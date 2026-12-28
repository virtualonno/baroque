#include "gfs_ops.h"

/* Three source-kind slots: CD-backed operations, followed by two explicit
 * zero records reserved for the other GFS reader kinds. */
const GfsReaderOps g_gfs_reader_ops[3] = {
    { GFS_QueryCd, GFS_AcquireCd, GFS_BeginCdBlock, GFS_ReleaseCd },
    { 0 },
    { 0 }
};

Sint32 GFS_QueryReader(GfsFile *file, Sint32 sectors, Sint32 *available)
{
    GfsReader *reader = &file->reader;

    return g_gfs_reader_ops[file->reader.source.kind].query(reader, sectors, available);
}

Sint32 GFS_QueryAll(GfsFile *file)
{
    GfsReader *reader = &file->reader;

    return g_gfs_reader_ops[file->reader.source.kind].query(reader, 0xFFFF, NULL);
}

GfsBlock *GFS_AcquireBlock(GfsFile *file, Sint32 sectors)
{
    GfsReader *reader = &file->reader;

    return g_gfs_reader_ops[file->reader.source.kind].acquire(reader, sectors);
}

Bool GFS_BeginBlock(GfsBlock *block, GfsReader *reader)
{
    GfsCdSource *source = &reader->source;

    return g_gfs_reader_ops[source->kind].begin(block, source);
}

void GFS_ReleaseBlock(GfsFile *file, GfsBlock *block, Sint32 sectors)
{
    GfsReader *reader = &file->reader;

    g_gfs_reader_ops[file->reader.source.kind].release(reader, block, sectors);
}

Sint32 GFS_ReaderReady(void)
{
    return 1;
}

__asm__(".balignw 4, 0");
