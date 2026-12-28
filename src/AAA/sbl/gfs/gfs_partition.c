#include "saturn/gfs_cd.h"
#include "gfs_ops.h"

Sint32 GFS_ClearSource(GfsCdSource *source);
Sint32 GFS_CurrentSector(const GfsCdSource *source);

Bool GFS_InitSource(GfsReader *reader)
{
    GfsCdSource *source = &reader->source;
    CdcFilter key;
    Sint32 partition, filter;

    source->kind = 0;
    source->filter_mode = 1;
    key.file = reader->info.id;
    key.channel = 0;
    key.submode_mask = 0;
    key.submode = 0;
    key.coding_mask = 0;
    key.coding = 0;
    source->key = key;
    source->channel = -1;
    source->first_sector = source->position = 0;
    source->play_start = source->play_end = 0;
    if (GFS_AllocPartition(&partition)) {
        return FALSE;
    }
    source->partition = partition;
    if (GFS_AllocFilter(&filter)) {
        GFS_FreePartition(partition);
        return FALSE;
    }
    source->filter = filter;
    if (GFS_QueueFilter(filter, source->filter_mode, &key, 0, 0)) {
        return FALSE;
    }
    if (GFS_QueueConnection(filter, partition, 0xFF)) {
        return FALSE;
    }
    if (GFS_WaitCdCommand()) {
        return FALSE;
    }
    if (GFS_ClearSource(source)) {
        return FALSE;
    }
    return TRUE;
}

void GFS_FreeSource(GfsCdSource *source)
{
    GFS_FreePartition(source->partition);
    GFS_FreeFilter(source->filter);
}

Sint32 GFS_QueryCd(GfsReader *reader, Sint32 limit, Sint32 *bytes)
{
    GfsCdSource *source = &reader->source;
    Sint32 count, size, sectors, tail;

    if (GFS_QueryPartition(source->partition, source->position, limit, &count, bytes)) {
        return 0;
    }
    if (GFS_WaitCdCommand()) {
        return 0;
    }
    if (bytes) {
        GFS_ReaderInfo(reader, NULL, NULL, &size, &sectors, &tail, NULL, NULL);
        if (GFS_CurrentSector(source) + count >= sectors && tail && count > 0) {
            *bytes -= size - tail;
        }
    }
    return count;
}

Sint32 GFS_CdSourceNoop(void)
{
    return 0;
}

Sint32 GFS_SetSourceFilter(GfsCdSource *source, Sint32 mode, const CdcFilter *key)
{
    Sint32 result;

    source->filter_mode = mode;
    source->key = *key;
    result = GFS_QueueFilter(source->filter, mode, key, 0, 0);
    if (!result) {
        result = GFS_WaitCdCommand();
    }
    return result;
}

Sint32 GFS_ClearSource(GfsCdSource *source)
{
    GFS_QueueDelete(source->partition, 0, -1);
    return GFS_WaitCdCommand();
}

Sint32 GFS_CurrentSector(const GfsCdSource *source)
{
    return source->first_sector + source->position;
}

Sint32 GFS_PartitionSectors(GfsCdSource *source)
{
    Sint32 count;

    if (GFS_QueryPartition(source->partition, 0, 0xFFFF, &count, NULL)) {
        return -1;
    }
    if (GFS_WaitCdCommand()) {
        return -1;
    }
    if (count < 0) {
        count = 0;
    }
    return count;
}

/* Sequential readers discard consumed sectors. Buffered readers keep a
 * window and flush the partition only on a seek outside that window. */
Sint32 GFS_PositionCd(GfsReader *reader, Sint32 position, Bool relative)
{
    GfsCdSource *source = &reader->source;
    Sint32 count;

    if (position < 0) {
        position = 0;
    }
    count = position;
    if (relative == TRUE) {
        position += GFS_CurrentSector(source);
    } else {
        if (GFS_CurrentSector(source) == position) {
            return position;
        }
        count = GFS_PartitionSectors(source);
        if (count < 0) {
            return -1;
        }
    }
    if (reader->mode == GFS_READ_MODE_DISC) {
        if (source->first_sector <= position && position < GFS_CurrentSector(source)) {
            count = position - source->first_sector;
        }
        if (count > 0) {
            GFS_QueueDelete(source->partition, 0, count);
            if (GFS_WaitCdCommand()) {
                return -1;
            }
        }
        source->first_sector = position;
        source->position = 0;
    } else if (reader->mode == GFS_READ_MODE_STREAM) {
        if (relative == TRUE) {
            count = GFS_PartitionSectors(source);
            if (count < 0) {
                return -1;
            }
        }
        if (position < source->first_sector || position > source->first_sector + count) {
            if (GFS_ClearSource(source)) {
                return -1;
            }
            source->first_sector = position;
        }
        source->position = position - source->first_sector;
    }
    return GFS_CurrentSector(source);
}

GfsBlock *GFS_AcquireCd(GfsReader *reader, Sint32 limit)
{
    GfsBlock *block = &g_gfs_work->source;
    GfsCdSource *source = &reader->source;
    Sint32 count, bytes, size, sectors, tail;

    if (block->in_use) {
        return NULL;
    }
    if (GFS_QueryPartition(source->partition, source->position, limit, &count, &bytes)) {
        return NULL;
    }
    if (GFS_WaitCdCommand() || bytes <= 0) {
        return NULL;
    }
    GFS_ReaderInfo(reader, NULL, NULL, &size, &sectors, &tail, NULL, NULL);
    if (GFS_CurrentSector(source) + count >= sectors && tail && count > 0) {
        bytes -= size - tail;
    }
    block->data = (Uint8 *)CDC_GetDataPort();
    block->step = 0;
    block->bytes = bytes;
    block->sectors = count;
    block->in_use = TRUE;
    return block;
}

Bool GFS_BeginCdBlock(GfsBlock *block, GfsCdSource *source)
{
    if (GFS_ReadSectors(source->partition, source->position, block->sectors)) {
        return FALSE;
    }
    if (GFS_WaitCdCommand()) {
        return FALSE;
    }
    return TRUE;
}

Sint32 GFS_CdBlockNoop(void)
{
    return 0;
}

void GFS_ReleaseCd(GfsReader *reader, GfsBlock *block, Sint32 sectors)
{
    Sint32 words;

    GFS_EndRead(&words);
    if (sectors == -1) {
        sectors = block->sectors;
    }
    GFS_PositionCd(reader, sectors, TRUE);
    block->in_use = FALSE;
}

Sint32 GFS_SeekSource(GfsCdSource *source, const CdcPosition *pos)
{
    return GFS_SeekCd(pos, source->channel);
}

Bool GFS_SetFilterChannel(GfsCdSource *source)
{
    if (GFS_ConnectDevice(source->filter, source->channel)) {
        return FALSE;
    }
    if (GFS_WaitCdCommand()) {
        return FALSE;
    }
    return TRUE;
}

Bool GFS_LockSource(GfsCdSource *source)
{
    Sint32 channel = GFS_LockDrive();

    if (channel < 0) {
        return FALSE;
    }
    source->channel = channel;
    return TRUE;
}

Bool GFS_IsSourceLocked(const GfsCdSource *source)
{
    return GFS_OwnsDrive(source->channel);
}

void GFS_UnlockSource(GfsCdSource *source)
{
    GFS_UnlockDrive(source->channel);
}
